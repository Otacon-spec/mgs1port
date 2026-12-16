/*
 * fmv_pc.c - FMV playback: CD streaming (libcd St*) and the MDEC decoder
 * (libpress DecDCT*), as game/movie.c and the other movie players use them.
 *
 * Streaming. CdRead2(stream mode) starts delivering the STR sectors that
 * follow the last CdlSetloc. StGetNext hands out one complete chunk at a time
 * (a video frame, or the subtitle/font chunk MGS interleaves), no faster than
 * the 2x drive would: 150 sectors per second, which is what paces the movie
 * at its 15 frames per second. The XA ADPCM audio sectors interleaved with it
 * are decoded and queued on the SPU's CD input as they go by.
 *
 * Decoding. DecDCTvlc2 only copies the bitstream; DecDCTin decodes the whole
 * frame (bitstream version 2: 10-bit DC, MPEG-1 AC codes) to 15-bit pixels;
 * DecDCTout hands them back as 16-pixel-wide columns and calls the game's
 * callback after each one, as the MDEC DMA completion interrupt did.
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mgs_log.h"
#include "mgs_pc.h"

extern int mgs_cd_pos(void);
extern int mgs_cd_read_raw(int lba, unsigned char *buf);

/* ------------------------------------------------------------------ stream */

#define STR_ID          0x0160
#define STR_PAYLOAD     2016
#define STR_MAX_SECTORS 48
#define SECTORS_PER_VBLANK_NUM 5 /* 150 sectors/s at 60 vblanks/s = 2.5 */
#define SECTORS_PER_VBLANK_DEN 2

typedef struct
{
    uint16_t id;
    uint16_t type;
    uint16_t sec_count;
    uint16_t n_sectors;
    uint32_t frame_count;
    uint32_t frame_size;
    uint16_t width;
    uint16_t height;
    uint32_t dummy1;
    uint32_t dummy2;
    uint32_t loc;
} StrHeader;

static int       s_str_on;
static int       s_str_start_lba;
static int       s_str_lba;       /* next sector to look at */
static int       s_str_start_vbl;
static int       s_chunk_ready;   /* s_chunk holds a complete, undelivered chunk */
static int       s_chunk_end_lba; /* sector after its last one */
static StrHeader s_chunk_hdr;
/*
 * The big buffers live on the heap: static data has to end below 16 MB
 * (24-bit ordering table links), and there is little room left.
 */
static uint8_t  *s_chunk; /* STR_MAX_SECTORS * STR_PAYLOAD */
static void      fmv_alloc(void);
static int       s_shown_w, s_shown_h;

extern int  PsyX_SPUAL_PushXaFrames(const short *samples, unsigned int frames, int sourceRate, int channels);
extern void PsyX_SPUAL_ResetXa(void);

static int s_xa_hist[2][2]; /* per channel: previous two samples */

int CdRead2(int mode)
{
    fmv_alloc();
    (void)mode;
    s_str_on = 1;
    s_shown_w = 0;
    memset(s_xa_hist, 0, sizeof(s_xa_hist));
    s_str_start_lba = s_str_lba = mgs_cd_pos();
    s_str_start_vbl = mts_pc_vblank_count();
    s_chunk_ready = 0;
    return 1;
}

void StSetRing(void *ring, unsigned int size) { (void)ring; (void)size; }
void StSetStream(unsigned int mode, unsigned int start, unsigned int end, void (*f1)(void), void (*f2)(void))
{
    (void)mode; (void)start; (void)end; (void)f1; (void)f2;
}

void StUnSetRing(void)
{
    s_str_on = 0;
    s_chunk_ready = 0;
    s_shown_w = 0;
    PsyX_SPUAL_ResetXa();
}

unsigned int StFreeRing(void *base)
{
    (void)base;
    return 0;
}

/* --------------------------------------------------------------- XA audio */

/* One raw sector whose subheader says "audio": 18 sound groups of 8 sound
   units, 28 four-bit samples each (the 8-bit coding is not used here). */
static void xa_sector(const uint8_t *raw)
{
    static const int k0[4] = { 0, 60, 115, 98 };
    static const int k1[4] = { 0, 0, -52, -55 };
    short            pcm[18 * 8 * 28];
    const int        coding = raw[19];
    const int        stereo = coding & 1;
    const int        rate = (coding & 4) ? 18900 : 37800;
    int              g, u, n;

    if (coding & 0x10)
    {
        return;
    }
    for (g = 0; g < 18; g++)
    {
        const uint8_t *grp = raw + 24 + g * 128;

        for (u = 0; u < 8; u++)
        {
            const int param = grp[4 + u];
            const int shift = param & 15;
            const int filter = (param >> 4) & 3;
            const int ch = stereo ? (u & 1) : 0;
            int      *hist = s_xa_hist[ch];

            for (n = 0; n < 28; n++)
            {
                int nib = (grp[16 + n * 4 + u / 2] >> ((u & 1) * 4)) & 15;
                int v = (short)(nib << 12) >> (shift > 12 ? 9 : shift);
                int at;

                v += (k0[filter] * hist[0] + k1[filter] * hist[1] + 32) >> 6;
                v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
                hist[1] = hist[0];
                hist[0] = v;
                if (stereo)
                {
                    at = (g * 4 + u / 2) * 56 + n * 2 + ch;
                }
                else
                {
                    at = (g * 8 + u) * 28 + n;
                }
                pcm[at] = (short)v;
            }
        }
    }
    PsyX_SPUAL_PushXaFrames(pcm, stereo ? 18 * 4 * 28 : 18 * 8 * 28, rate, stereo ? 2 : 1);
}

/* Read ahead to the end of the next chunk. Returns 0 when the stream has run
   out (no STR sector within a reasonable distance). */
static int str_assemble(void)
{
    uint8_t raw[2352];
    int     looked;
    int     have = 0;

    for (looked = 0; looked < 400; looked++)
    {
        const uint8_t *data;
        StrHeader      h;

        if (!mgs_cd_read_raw(s_str_lba, raw))
        {
            return 0;
        }
        s_str_lba++;
        if (raw[18] & 0x04) /* submode: audio */
        {
            xa_sector(raw);
            continue;
        }
        data = raw + 24;
        memcpy(&h, data, sizeof(h));
        if (h.id != STR_ID || h.n_sectors == 0 || h.n_sectors > STR_MAX_SECTORS || h.sec_count >= h.n_sectors)
        {
            continue; /* filler */
        }
        if (h.sec_count == 0)
        {
            s_chunk_hdr = h;
            have = 1;
        }
        else if (!have || h.frame_count != s_chunk_hdr.frame_count || h.type != s_chunk_hdr.type)
        {
            have = 0; /* joined mid-chunk: wait for the next one */
            continue;
        }
        memcpy(s_chunk + h.sec_count * STR_PAYLOAD, data + 32, STR_PAYLOAD);
        if (h.sec_count == h.n_sectors - 1)
        {
            s_chunk_end_lba = s_str_lba;
            s_chunk_ready = 1;
            return 1;
        }
    }
    return 0;
}

/* 0: *addr / *header point at the next chunk; 1: nothing ready yet. */
unsigned int StGetNext(void **addr, void **header)
{
    int read_so_far;

    if (!s_str_on)
    {
        return 1;
    }
    if (!s_chunk_ready && !str_assemble())
    {
        return 1;
    }
    read_so_far = (mts_pc_vblank_count() - s_str_start_vbl) * SECTORS_PER_VBLANK_NUM / SECTORS_PER_VBLANK_DEN;
    if (s_chunk_end_lba - s_str_start_lba > read_so_far)
    {
        return 1; /* the drive has not got that far yet */
    }
    s_chunk_ready = 0;
    *addr = s_chunk;
    *header = &s_chunk_hdr;
    return 0;
}

/* -------------------------------------------------------------------- MDEC */

#define MDEC_MAX_W 640
#define MDEC_MAX_H 480

typedef struct
{
    uint32_t magic;
    uint16_t width;
    uint16_t height;
    uint32_t size;
} VlcHeader; /* what DecDCTvlc2 leaves in front of the copied bitstream */

#define VLC_MAGIC 0x4D474D56u

static void   (*s_out_cb)(void);
static uint16_t *s_pix; /* MDEC_MAX_W * MDEC_MAX_H, decoded frame, row-major */
static int      s_pix_w, s_pix_h;               /* rounded up to macroblocks */
static int      s_have_frame;
static int      s_out_x;
static void    *s_out_buf;
static int      s_out_words;
static int      s_out_pending;
static int      s_stp;

static const uint8_t k_zigzag[64] = {
     0,  1,  8, 16,  9,  2,  3, 10, 17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63
};

/* The MDEC's default quantisation matrix (natural order). */
static const uint8_t k_quant[64] = {
     2, 16, 19, 22, 26, 27, 29, 34,
    16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38,
    22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48,
    26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69,
    27, 29, 35, 38, 46, 56, 69, 83
};

/* MPEG-1 AC coefficient codes (table B.14), without the trailing sign bit. */
typedef struct { const char *bits; uint8_t run; uint8_t level; } AcCode;
static const AcCode k_ac[] = {
    {"11", 0, 1}, {"011", 1, 1}, {"0100", 0, 2}, {"0101", 2, 1}, {"00101", 0, 3}, {"00110", 4, 1}, {"00111", 3, 1},
    {"000100", 7, 1}, {"000101", 6, 1}, {"000110", 1, 2}, {"000111", 5, 1},
    {"0000100", 2, 2}, {"0000101", 9, 1}, {"0000110", 0, 4}, {"0000111", 8, 1},
    {"00100000", 13, 1}, {"00100001", 0, 6}, {"00100010", 12, 1}, {"00100011", 11, 1},
    {"00100100", 3, 2}, {"00100101", 1, 3}, {"00100110", 0, 5}, {"00100111", 10, 1},
    {"0000001000", 16, 1}, {"0000001001", 5, 2}, {"0000001010", 0, 7}, {"0000001011", 2, 3},
    {"0000001100", 1, 4}, {"0000001101", 15, 1}, {"0000001110", 14, 1}, {"0000001111", 4, 2},
    {"000000010000", 0, 11}, {"000000010001", 8, 2}, {"000000010010", 4, 3}, {"000000010011", 0, 10},
    {"000000010100", 2, 4}, {"000000010101", 7, 2}, {"000000010110", 21, 1}, {"000000010111", 20, 1},
    {"000000011000", 0, 9}, {"000000011001", 19, 1}, {"000000011010", 18, 1}, {"000000011011", 1, 5},
    {"000000011100", 3, 3}, {"000000011101", 0, 8}, {"000000011110", 6, 2}, {"000000011111", 17, 1},
    {"0000000010000", 10, 2}, {"0000000010001", 9, 2}, {"0000000010010", 5, 3}, {"0000000010011", 3, 4},
    {"0000000010100", 2, 5}, {"0000000010101", 1, 7}, {"0000000010110", 1, 6}, {"0000000010111", 0, 15},
    {"0000000011000", 0, 14}, {"0000000011001", 0, 13}, {"0000000011010", 0, 12}, {"0000000011011", 26, 1},
    {"0000000011100", 25, 1}, {"0000000011101", 24, 1}, {"0000000011110", 23, 1}, {"0000000011111", 22, 1},
    {"00000000010000", 0, 31}, {"00000000010001", 0, 30}, {"00000000010010", 0, 29}, {"00000000010011", 0, 28},
    {"00000000010100", 0, 27}, {"00000000010101", 0, 26}, {"00000000010110", 0, 25}, {"00000000010111", 0, 24},
    {"00000000011000", 0, 23}, {"00000000011001", 0, 22}, {"00000000011010", 0, 21}, {"00000000011011", 0, 20},
    {"00000000011100", 0, 19}, {"00000000011101", 0, 18}, {"00000000011110", 0, 17}, {"00000000011111", 0, 16},
    {"000000000010000", 0, 40}, {"000000000010001", 0, 39}, {"000000000010010", 0, 38}, {"000000000010011", 0, 37},
    {"000000000010100", 0, 36}, {"000000000010101", 0, 35}, {"000000000010110", 0, 34}, {"000000000010111", 0, 33},
    {"000000000011000", 0, 32}, {"000000000011001", 1, 14}, {"000000000011010", 1, 13}, {"000000000011011", 1, 12},
    {"000000000011100", 1, 11}, {"000000000011101", 1, 10}, {"000000000011110", 1, 9}, {"000000000011111", 1, 8},
    {"0000000000010000", 1, 18}, {"0000000000010001", 1, 17}, {"0000000000010010", 1, 16}, {"0000000000010011", 1, 15},
    {"0000000000010100", 6, 3}, {"0000000000010101", 16, 2}, {"0000000000010110", 15, 2}, {"0000000000010111", 14, 2},
    {"0000000000011000", 13, 2}, {"0000000000011001", 12, 2}, {"0000000000011010", 11, 2}, {"0000000000011011", 31, 1},
    {"0000000000011100", 30, 1}, {"0000000000011101", 29, 1}, {"0000000000011110", 28, 1}, {"0000000000011111", 27, 1},
};

/* 16-bit lookup built from k_ac: entry = ((length - 1) << 12) | (run << 6) | level, 0 = invalid. */
static uint16_t *s_ac_lut; /* 1 << 16 entries */
static int      s_ac_lut_ready;
static float    s_cos[8][8];

static void mdec_init_tables(void)
{
    unsigned i;
    int      x, u;

    fmv_alloc();

    for (i = 0; i < sizeof(k_ac) / sizeof(k_ac[0]); i++)
    {
        int      len = (int)strlen(k_ac[i].bits);
        unsigned code = 0, n, fill;
        for (n = 0; n < (unsigned)len; n++)
        {
            code = (code << 1) | (unsigned)(k_ac[i].bits[n] - '0');
        }
        fill = 1u << (16 - len);
        for (n = 0; n < fill; n++)
        {
            s_ac_lut[(code << (16 - len)) | n] = (uint16_t)(((len - 1) << 12) | (k_ac[i].run << 6) | k_ac[i].level);
        }
    }
    for (x = 0; x < 8; x++)
    {
        for (u = 0; u < 8; u++)
        {
            float c = (u == 0) ? 0.35355339f : 0.5f;
            s_cos[x][u] = c * cosf((2 * x + 1) * u * 3.14159265f / 16.0f);
        }
    }
    s_ac_lut_ready = 1;
}

typedef struct
{
    const uint8_t *p;
    const uint8_t *end;
    uint32_t       acc;
    int            n;
} Bits;

static unsigned bits_peek16(Bits *b)
{
    while (b->n < 16)
    {
        unsigned w = 0;
        if (b->p + 1 < b->end)
        {
            w = (unsigned)b->p[0] | ((unsigned)b->p[1] << 8); /* 16-bit LE words, MSB first */
            b->p += 2;
        }
        b->acc = (b->acc << 16) | w;
        b->n += 16;
    }
    return (b->acc >> (b->n - 16)) & 0xFFFF;
}

static unsigned bits_get(Bits *b, int count)
{
    unsigned v = bits_peek16(b) >> (16 - count);
    b->n -= count;
    return v;
}

/* One 8x8 block into out[64] (IDCT output, not yet level shifted). 0 = end of data. */
static int mdec_block(Bits *b, int qscale, float *out)
{
    float coef[64];
    float tmp[64];
    int   k, x, y, u;
    int   dc = (int)bits_get(b, 10);

    if (dc == 0x1FF)
    {
        return 0;
    }
    if (dc & 0x200)
    {
        dc -= 0x400;
    }
    memset(coef, 0, sizeof(coef));
    coef[0] = (float)(dc * k_quant[0]);
    k = 0;
    for (;;)
    {
        unsigned peek = bits_peek16(b);
        int      run, level;

        if ((peek >> 14) == 2) /* "10": end of block */
        {
            b->n -= 2;
            break;
        }
        if ((peek >> 10) == 1) /* "000001": escape, 6-bit run, 10-bit level */
        {
            b->n -= 6;
            run = (int)bits_get(b, 6);
            level = (int)bits_get(b, 10);
            if (level & 0x200)
            {
                level -= 0x400;
            }
        }
        else
        {
            unsigned e = s_ac_lut[peek];
            if (!e)
            {
                return 0; /* corrupt stream */
            }
            b->n -= (int)(e >> 12) + 1;
            run = (int)((e >> 6) & 63);
            level = (int)(e & 63);
            if (bits_get(b, 1))
            {
                level = -level;
            }
        }
        k += run + 1;
        if (k > 63)
        {
            return 0;
        }
        coef[k_zigzag[k]] = (float)((level * k_quant[k_zigzag[k]] * qscale + 4) / 8);
    }
    for (y = 0; y < 8; y++) /* rows */
    {
        for (x = 0; x < 8; x++)
        {
            float s = 0;
            for (u = 0; u < 8; u++)
            {
                s += s_cos[x][u] * coef[y * 8 + u];
            }
            tmp[y * 8 + x] = s;
        }
    }
    for (x = 0; x < 8; x++) /* columns */
    {
        for (y = 0; y < 8; y++)
        {
            float s = 0;
            for (u = 0; u < 8; u++)
            {
                s += s_cos[y][u] * tmp[u * 8 + x];
            }
            out[y * 8 + x] = s;
        }
    }
    return 1;
}

static int clamp5(float v)
{
    int i = (int)(v + 0.5f);
    if (i < 0) i = 0;
    if (i > 255) i = 255;
    return i >> 3;
}

static void mdec_decode(const uint8_t *bs, unsigned size, int width, int height)
{
    Bits  b;
    int   qscale, version, mbx, mby, i, x, y;
    float cr[64], cb[64], yb[4][64];

    if (!s_ac_lut_ready)
    {
        mdec_init_tables();
    }
    s_pix_w = (width + 15) & ~15;
    s_pix_h = (height + 15) & ~15;
    if (s_pix_w > MDEC_MAX_W || s_pix_h > MDEC_MAX_H || s_pix_w <= 0 || s_pix_h <= 0)
    {
        s_pix_w = s_pix_h = 0;
        return;
    }
    qscale = bs[4] | (bs[5] << 8);
    version = bs[6] | (bs[7] << 8);
    if (version != 1 && version != 2)
    {
        static int warned;
        if (!warned)
        {
            warned = 1;
            MGS_WARN("MDEC bitstream version %d not supported", version);
        }
        memset(s_pix, 0, MDEC_MAX_W * MDEC_MAX_H * sizeof(uint16_t));
        return;
    }
    b.p = bs + 8;
    b.end = bs + size;
    b.acc = 0;
    b.n = 0;
    for (mbx = 0; mbx < s_pix_w; mbx += 16) /* macroblocks run down the columns */
    {
        for (mby = 0; mby < s_pix_h; mby += 16)
        {
            if (!mdec_block(&b, qscale, cr) || !mdec_block(&b, qscale, cb))
            {
                return;
            }
            for (i = 0; i < 4; i++)
            {
                if (!mdec_block(&b, qscale, yb[i]))
                {
                    return;
                }
            }
            for (y = 0; y < 16; y++)
            {
                for (x = 0; x < 16; x++)
                {
                    float lum = yb[(y >> 3) * 2 + (x >> 3)][(y & 7) * 8 + (x & 7)] + 128.0f;
                    float r_c = cr[(y >> 1) * 8 + (x >> 1)];
                    float b_c = cb[(y >> 1) * 8 + (x >> 1)];
                    int   r = clamp5(lum + 1.402f * r_c);
                    int   g = clamp5(lum - 0.3437f * b_c - 0.7143f * r_c);
                    int   bl = clamp5(lum + 1.772f * b_c);
                    s_pix[(mby + y) * s_pix_w + mbx + x] = (uint16_t)(r | (g << 5) | (bl << 10) | (s_stp ? 0x8000 : 0));
                }
            }
        }
    }
}

/*
 * PsyCross renders into its own framebuffer and clears it for every scene, so
 * the columns the game loads into the display area of VRAM are never seen.
 * Keep the last finished frame and draw it as a 15-bit texture at the start of
 * each scene (mgs_pc_present calls this right after ending the previous one),
 * underneath the subtitles and the fade the game draws itself.
 */
static uint16_t *s_shown; /* copy of the last complete frame */

/* game/movie.c fades the picture in and out by subtracting this much. */
static int s_fade;

static void fmv_keep_frame(void)
{
    s_fade = 0; /* the game asks again for every frame it wants dimmed */
    s_shown_w = s_pix_w;
    s_shown_h = s_pix_h;
    memcpy(s_shown, s_pix, (size_t)s_pix_w * s_pix_h * sizeof(uint16_t));
}

void mgs_pc_fmv_set_fade(int fade)
{
    s_fade = fade;
}

void mgs_pc_fmv_draw(void)
{
    /* static: ordering table links are 24 bits wide, static data sits low */
    static u_long   ot[1];
    static DR_TPAGE tpage[2];
    static SPRT     sprt[2];
    RECT            rect;
    int             i, x, w, level;

    if (!s_str_on || s_shown_w <= 0)
    {
        return;
    }

    /* every scene: PsyCross may reuse the display area of VRAM in between */
    rect.x = 0;
    rect.y = 24;
    rect.w = s_shown_w;
    rect.h = s_shown_h;
    LoadImage(&rect, (u_long *)s_shown);

    level = 128 * (255 - s_fade) / 255;
    ClearOTagR(ot, 1);
    for (i = 0, x = 0; i < 2 && x < s_shown_w; i++, x += 256)
    {
        w = s_shown_w - x;
        if (w > 256)
        {
            w = 256;
        }

        setSprt(&sprt[i]); /* PsyCross drops raw-texture (code | 1) sprites */
        setRGB0(&sprt[i], level, level, level);
        setXY0(&sprt[i], x, 24);
        setUV0(&sprt[i], 0, 24);
        setWH(&sprt[i], w, s_shown_h);
        sprt[i].clut = 0;
        addPrim(ot, &sprt[i]);

        setDrawTPage(&tpage[i], 1, 0, getTPage(2, 0, x, 0));
        addPrim(ot, &tpage[i]);
    }
    DrawOTag(ot);
}

/* Hand the pending DecDCTout request its column, then tell the game. */
static void mdec_serve(void)
{
    while (s_out_pending && s_have_frame)
    {
        uint16_t *dst = (uint16_t *)s_out_buf;
        int       rows = s_out_words * 2 / 16;
        int       y;

        for (y = 0; y < rows; y++)
        {
            if (y < s_pix_h && s_out_x < s_pix_w)
            {
                memcpy(dst + y * 16, s_pix + y * s_pix_w + s_out_x, 16 * sizeof(uint16_t));
            }
            else
            {
                memset(dst + y * 16, 0, 16 * sizeof(uint16_t));
            }
        }
        s_out_x += 16;
        if (s_out_x >= s_pix_w)
        {
            s_have_frame = 0;
            fmv_keep_frame();
        }
        s_out_pending = 0;
        if (s_out_cb)
        {
            s_out_cb(); /* usually asks for the next column */
        }
    }
}

void DecDCTReset(int mode)
{
    fmv_alloc();
    (void)mode;
    s_have_frame = 0;
    s_out_pending = 0;
}

void DecDCTvlcBuild(void *table) { (void)table; }

int DecDCTvlc2(void *bs, void *buf, void *table)
{
    VlcHeader h;
    (void)table;

    h.magic = VLC_MAGIC;
    h.width = s_chunk_hdr.width;
    h.height = s_chunk_hdr.height;
    h.size = (unsigned)s_chunk_hdr.n_sectors * STR_PAYLOAD;
    if (h.size > 0x17000)
    {
        h.size = 0x17000; /* the game's dctin buffers are 0x17800 bytes */
    }
    memcpy(buf, &h, sizeof(h));
    memcpy((uint8_t *)buf + sizeof(h), bs, h.size);
    return 0;
}

void DecDCTin(void *buf, int mode)
{
    VlcHeader h;

    memcpy(&h, buf, sizeof(h));
    if (h.magic != VLC_MAGIC)
    {
        return;
    }
    s_stp = (mode & 2) != 0;
    mdec_decode((const uint8_t *)buf + sizeof(h), h.size, h.width, h.height);
    s_out_x = 0;
    s_have_frame = (s_pix_w > 0);
    mdec_serve();
}

void DecDCTout(void *buf, int size)
{
    s_out_buf = buf;
    s_out_words = size;
    s_out_pending = 1;
    mdec_serve();
}

int DecDCToutSync(int mode)
{
    (void)mode;
    return 0;
}

void *DecDCToutCallback(void (*func)(void))
{
    void *old = (void *)s_out_cb;
    s_out_cb = func;
    return old;
}

static void fmv_alloc(void)
{
    if (s_chunk != NULL)
    {
        return;
    }
    s_chunk = malloc(STR_MAX_SECTORS * STR_PAYLOAD);
    s_pix = calloc(MDEC_MAX_W * MDEC_MAX_H, sizeof(uint16_t));
    s_shown = calloc(MDEC_MAX_W * MDEC_MAX_H, sizeof(uint16_t));
    s_ac_lut = calloc(1 << 16, sizeof(uint16_t));
}
