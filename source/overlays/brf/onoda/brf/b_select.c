#include "game/game.h"
#include "libgcl/libgcl.h"
#include "libfs/libfs.h"
#include "mts/mts.h"

#include <stdio.h>

typedef struct _Work
{
    GV_ACT  actor;            /* 0x000, size 0x20 */
    DG_PRIM *field_20;        /* 0x020 */
    DG_PRIM *field_24;        /* 0x024 */
    GV_PAD *pad;       /* 0x028 */
    char   field_2C[44];      /* 0x02C: one flag per field_780 poly */
    char   field_58[12];
    int    field_64;
    int    field_68;
    int    field_6C;      /* 0x058 */
    int    field_70;          /* 0x070 */
    int    field_74;          /* 0x074 */
    int    field_78;       /* 0x078 */
    int    field_7C;          /* 0x07C */
    int    field_80[17];      /* 0x080 */
    char   pad_C4[8];       /* 0x0C0 */
    int    field_CC;          /* 0x0CC */
    int    field_D0;          /* 0x0D0 */
    int    field_D4;          /* 0x0D4 */
    void  *field_D8;          /* 0x0D8 */
    void  *field_DC;          /* 0x0DC */
    int    field_E0;          /* 0x0E0 */
    void  *field_E4;          /* 0x0E4 */
    char   field_E8[0x40];    /* 0x0E8 */
    DG_TEX field_128[64];     /* 0x128 */
    int    field_428[64];     /* 0x428 */
    int    field_528;         /* 0x528 */
    int    field_52C[64];     /* 0x52C */
    int    field_62C[64];     /* 0x62C */
    int    field_72C;         /* 0x72C */
    int      field_730[20];   /* 0x730 */
    POLY_FT4 field_780[44];   /* 0x780 */
    POLY_FT4 field_E60[9];    /* 0xE60 */
    int field_FC8;
    int field_FCC;
    int field_FD0;    /* 0xFC8 */
    int    field_FD4;         /* 0xFD4 */
    int    field_FD8;         /* 0xFD8 */
    int    field_FDC;         /* 0xFDC */
    int    field_FE0;         /* 0xFE0 */
    int    field_FE4;      /* 0xFE4 */
} Work;

typedef struct
{
    u_char field_0, field_1, field_2, field_3;
    short  field_4, field_6;
} BrfGraphCfg;

extern int brf_dword_800C3470;
extern int brf_dword_800C33E4;

void *NewBriefingGraph();
void *NewBriefingCount();

void brf_800C5230(Work *work)
{
    BrfGraphCfg cfg;
    int         idx;
    int         b0, b1, b2, b3;
    int         x, y;

    idx = work->field_CC;
    cfg = ((BrfGraphCfg *)&brf_dword_800C3470)[idx];
    b0 = cfg.field_0;
    b1 = cfg.field_1;
    b2 = cfg.field_2;
    b3 = cfg.field_3;
    x = cfg.field_4;
    y = cfg.field_6;
    work->field_730[19] = ((int *)&brf_dword_800C33E4)[idx];

    work->field_D8 = NewBriefingGraph(work->field_E0, work->field_528, work->field_428,
                                      work->field_128, idx, work->field_730[19],
                                      work->field_72C, work->field_62C, work->field_52C);
    work->field_DC = NewBriefingCount(work->field_E0, b0, b1, b2,
                                      work->field_730[19] - 100, b3, x, y);
}

typedef struct
{
    char *name;
    int   offset;
    int   size;
} BrfResource;

extern int brf_dword_800C321C;
extern const char brf_dword_800E1088[];

void brf_800C5350(Work *work, int idx)
{
    BrfResource *table = (BrfResource *)&brf_dword_800C321C;
    BrfResource *e = &table[idx];

    printf((char *)brf_dword_800E1088, e->name);
    work->field_E4 = PACK_ADDR0;
    FS_LoadFileRequest(FS_FILEID_BRF, e->offset, e->size, PACK_ADDR0);
    while (FS_LoadFileSync() > 0)
    {
        mts_wait_vbl(1);
    }
}
extern int brf_dword_800C3300;

void brf_800C53E4(Work *work, int idx)
{
    BrfResource *table = (BrfResource *)&brf_dword_800C3300;
    BrfResource *e = &table[idx];

    printf((char *)brf_dword_800E1088, e->name);
    work->field_E4 = PACK_ADDR0;
    FS_LoadFileRequest(FS_FILEID_BRF, e->offset, e->size, PACK_ADDR0);
    while (FS_LoadFileSync() > 0)
    {
        mts_wait_vbl(1);
    }
}
void brf_800C5478(Work *work, int id, int tp, int abr, RECT *img, RECT *pal, int col)
{
    DG_TEX *tex;
    int     x, y, w, h;
    int     cx, cy;
    int     tpage;
    int     temp;

    work->field_428[work->field_528] = id;
    temp = work->field_528;
    work->field_528 = temp + 1;
    tex = &work->field_128[temp];

    tex->id = id;
    tex->col = col;

    x = img->x;
    y = img->y;

    cx = pal->x;
    cy = pal->y;

    temp = x;
    tpage = ((x / 64) + ((y / 256) << 4)) | ((tp << 7) | (abr << 5));

    tex->tpage = tpage;
    tex->clut = cy << 6 | cx >> 4;

    x %= 64;

    w = img->w;
    h = img->h;

    if (tp == 0)
    {
        x *= 4;
        w *= 4;
    }
    else
    {
        x *= 2;
        w *= 2;
    }

    tex->off_x = x;
    tex->off_y = y % 256;

    tex->w = w - 1;
    temp = h;
    tex->h = temp - 1;
}
void brf_800C5584(Work *work, int id, int tp, int abr, RECT *img, RECT *pal, int col, int data)
{
    DG_TEX *tex;
    int     x, y, w, h;
    int     cx, cy;
    int     tpage;
    int     temp;

    work->field_62C[work->field_72C] = id;
    work->field_52C[work->field_72C] = data;
    work->field_72C++;

    work->field_428[work->field_528] = id;
    temp = work->field_528;
    work->field_528 = temp + 1;
    tex = &work->field_128[temp];

    tex->id = id;
    tex->col = col;

    x = img->x;
    y = img->y;

    cx = pal->x;
    cy = pal->y;

    temp = x;
    tpage = ((x / 64) + ((y / 256) << 4)) | ((tp << 7) | (abr << 5));

    tex->tpage = tpage;
    tex->clut = cy << 6 | cx >> 4;

    x %= 64;

    w = img->w;
    h = img->h;

    if (tp == 0)
    {
        x *= 4;
        w *= 4;
    }
    else
    {
        x *= 2;
        w *= 2;
    }

    tex->off_x = x;
    tex->off_y = y % 256;

    tex->w = w - 1;
    temp = h;
    tex->h = temp - 1;
}
typedef struct _BrfTim
{
    unsigned char  field_0;
    unsigned char  field_1;
    unsigned short field_2;
    unsigned short field_4;
    unsigned short field_6;
    unsigned short field_8;
    unsigned short field_A;
    unsigned short field_C;
    unsigned short field_E;
    unsigned short field_10;
    unsigned short field_12;
    unsigned short field_14[1];
} BrfTim;
extern int brf_dword_800C3218;
int brf_800C56C0(Work *work, BrfTim *tim, int id)
{
  int width;
  unsigned int height;
  unsigned int flags;
  int size;
  unsigned char *buffer;
  RECT *palette;
  RECT *image;
  unsigned short *src;
  unsigned short *dst;
  unsigned char *pixels;
  unsigned short run_bits;
  unsigned short color_bits;
  unsigned short count;
  unsigned short run_words;
  unsigned int quotient;
  unsigned int runs_per_word;
  unsigned int colors_per_word;
  int allocation_size;
  unsigned int *runs;
  unsigned int *colors;
  unsigned int run_word;
  unsigned int color_word;
  unsigned int run_mask;
  unsigned int color_mask;
  unsigned int length;
  unsigned int color;
  int run_index;
  int color_index;
  int half;
  unsigned char packed;
  int i;
  unsigned int j;
  flags = tim->field_8;
  width = tim->field_4;
  height = tim->field_6;
  if (!(flags & 1))
  {
    width /= 2;
  }
  size = (width * height) + 0x210;
  size = ((size / 4) + 1) * 4;
  if (((unsigned int) (brf_dword_800C3218 + size)) > 0x801DFFFFU)
  {
    brf_dword_800C3218 = 0x801CD000;
  }
  buffer = (unsigned char *) brf_dword_800C3218;
  /* Reserve the arena span before writing its palette and image headers. */
  allocation_size = size;
  brf_dword_800C3218 += allocation_size;
  src = tim->field_14;
  palette = (RECT *) buffer;
  palette->x = tim->field_E;
  palette->y = tim->field_10;
  palette->w = tim->field_2;
  palette->h = 1;
  image = (RECT *) (buffer + 0x208);
  image->x = tim->field_A;
  image->y = tim->field_C;
  image->w = width / 2;
  image->h = height;
  dst = (unsigned short *) (palette + 1);
  for (i = 0; i < palette->w; i++)
  {
    *(dst++) = *(src++);
  }

  if (tim->field_2 & 1)
  {
    src++;
  }
  run_bits = tim->field_1 & 15;
  color_bits = tim->field_1 >> 4;
  runs_per_word = 32 / ((unsigned char) run_bits);
  count = tim->field_12;
  quotient = count / runs_per_word;
  if ((count % runs_per_word) == 0)
  {
    run_words = quotient;
  }
  else
  {
    run_words = quotient + 1;
  }
  colors_per_word = 32 / color_bits;
  runs = (unsigned int *) src;
  colors = runs + ((unsigned short) run_words);
  run_index = runs_per_word;
  color_index = colors_per_word;
  pixels = (unsigned char *) (image + 1);
  half = 0;
  packed = 0;
  run_word = 0;
  color_word = 0;
  for (i = 0; i < count; i++)
  {
    run_mask = 0xFFFFFFFFU >> (32 - run_bits);
    color_mask = 0xFFFFFFFFU >> (32 - color_bits);
    if (run_index == runs_per_word)
    {
      run_word = *(runs++);
      run_index = 0;
    }
    length = (run_word >> (run_bits * run_index)) & run_mask;
    run_index++;
    if (color_index == colors_per_word)
    {
      color_word = *(colors++);
      color_index = 0;
    }
    color = (color_word >> (color_bits * color_index)) & color_mask;
    color_index++;
    if (tim->field_0)
    {
      for (j = 0; j < (length + 1); j++)
      {
        *(pixels++) = color;
      }

    }
    else
    {
      for (j = 0; j < (length + 1); j++)
      {
        if (half == 0)
        {
          packed = color;
          half = 1;
        }
        else
        {
          packed += color << 4;
          *(pixels++) = packed;
          half = 0;
        }
      }

    }
  }

  LoadImage(palette, (unsigned long *) (palette + 1));
  LoadImage(image, (unsigned long *) (image + 1));
  if (id)
  {
    brf_800C5478(work, (unsigned short) id, flags & 1, (flags & 0x30) >> 4, image, palette, palette->w);
  }
  return 1;
}



extern const char brf_dword_800E10A8[];

int brf_800C5A68(Work *work, BrfTim *tim, int id)
{
    unsigned int width;
    unsigned int height;
    unsigned int flags;
    /* Allocation size, then the packed run-length word. */
    unsigned int size;
    unsigned char *buffer;
    RECT *palette;
    RECT *image;
    unsigned short *src;
    unsigned short *dst;
    unsigned char *pixels;
    unsigned short run_bits;
    unsigned short color_bits;
    unsigned short count;
    unsigned short run_words;
    unsigned int quotient;
    unsigned int runs_per_word;
    unsigned int colors_per_word;
    unsigned int *runs;
    unsigned int *colors;
    unsigned int color_word;
    unsigned int run_mask;
    unsigned int color_mask;
    unsigned int length;
    unsigned int color;
    int run_index;
    int color_index;
    int half;
    unsigned char packed;
    int i;
    unsigned int j;
    flags = tim->field_8;
    width = tim->field_4;
    height = tim->field_6;
    if (!(flags & 1))
    {
        width /= 2;
    }
    size = (width * height) + 0x210;
    buffer = GV_Malloc(size);
    if (!buffer)
    {
        printf((char *) brf_dword_800E10A8, size);
        return 0;
    }
    src = tim->field_14;
    palette = (RECT *) buffer;
    palette->x = tim->field_E;
    palette->y = tim->field_10;
    palette->w = tim->field_2;
    palette->h = 1;
    image = (RECT *) (buffer + 0x208);
    image->x = tim->field_A;
    image->y = tim->field_C;
    image->w = width / 2;
    image->h = height;
    dst = (unsigned short *) (palette + 1);
    for (i = 0; i < palette->w; i++)
    {
        *(dst++) = *(src++);
    }

    if (tim->field_2 & 1)
    {
        src++;
    }
    run_bits = tim->field_1 & 15;
    color_bits = tim->field_1 >> 4;
    runs_per_word = 32 / ((unsigned char) run_bits);
    count = tim->field_12;
    quotient = count / runs_per_word;
    if (count % runs_per_word) run_words = quotient + 1; else run_words = quotient;
    colors_per_word = 32 / color_bits;
    runs = (unsigned int *) src;
    colors = runs + ((unsigned short) run_words);
    run_index = runs_per_word;
    color_index = colors_per_word;
    pixels = (unsigned char *) (image + 1);
    half = 0;
    packed = 0;
    size = 0;
    color_word = 0;
    for (i = 0; i < count; i++)
    {
        run_mask = 0xFFFFFFFFU >> (32 - run_bits);
        color_mask = 0xFFFFFFFFU >> (32 - color_bits);
        if (run_index == runs_per_word)
        {
            size = *(runs++);
            run_index = 0;
        }
        length = (size >> (run_bits * run_index)) & run_mask;
        run_index++;
        if (color_index == colors_per_word)
        {
            color_word = *(colors++);
            color_index = 0;
        }
        color = (color_word >> (color_bits * color_index)) & color_mask;
        color_index++;
        if (tim->field_0)
        {
            for (j = 0; j < (length + 1); j++)
            {
                *(pixels++) = color;
            }

        }
        else
        {
            for (j = 0; j < (length + 1); j++)
            {
                if (half == 0)
                {
                    packed = color;
                    half = 1;
                }
                else
                {
                    packed += color << 4;
                    *(pixels++) = packed;
                    half = 0;
                }
            }

        }
    }

    if (id)
    {
        brf_800C5584(work, (unsigned short) id, flags & 1, (flags & 0x30) >> 4, image, palette, palette->w, (int) buffer);
    }
    return 1;
}

int brf_800C56C0(Work *work, BrfTim *data, int cache_id);
extern const char brf_dword_800E10D4[];

void brf_800C5DE4(Work *work)
{
    char *p = (char *)work->field_E4;
    int count = *(int *)p;
    char *dst;
    char c;
    int n;

    p += 4;
    do
    {
        c = *p++;
        work->field_E8[0] = c;
        dst = &work->field_E8[1];
        if (c != 0)
        {
            do
            {
                c = *p++;
                *dst++ = c;
            } while (c != 0);
        }
        p += (4 - ((int)p & 3)) & 3;
        n = *(int *)p;
        p += 4;
        brf_800C56C0(work, p, GV_CacheID3(work->field_E8));
        count--;
        n++;
        p += n;
    } while (count > 0);
    printf((char *)brf_dword_800E10D4);
}
int brf_800C5A68(Work *work, BrfTim *tim, int id);
extern const char brf_dword_800E10F8[];

void brf_800C5EAC(Work *work)
{
    char *p = (char *)work->field_E4;
    int count = *(int *)p;
    char *dst;
    char c;
    int n;

    p += 4;
    do
    {
        c = *p++;
        work->field_E8[0] = c;
        dst = &work->field_E8[1];
        if (c != 0)
        {
            do
            {
                c = *p++;
                *dst++ = c;
            } while (c != 0);
        }
        p += (4 - ((int)p & 3)) & 3;
        n = *(int *)p;
        p += 4;
        brf_800C5A68(work, (BrfTim *)p, GV_CacheID3(work->field_E8));
        count--;
        n++;
        p += n;
    } while (count > 0);
    printf((char *)brf_dword_800E10F8);
}
void brf_800C5F74(Work *work)
{
    int i;

    work->field_528 = 0;
    for (i = 0x3F; i >= 0; i--)
    {
        work->field_428[i] = 0;
    }

    work->field_72C = 0;
    for (i = 0x3F; i >= 0; i--)
    {
        work->field_62C[i] = 0;
    }
}
void brf_800C5350(Work *work, int idx);
void brf_800C5DE4(Work *work);

void brf_800C5FB4(Work *work, int arg)
{
    brf_800C5350(work, arg);
    brf_800C5DE4(work);
}

void brf_800C53E4(Work *work, int idx);
void brf_800C5EAC(Work *work);

void brf_800C5FE0(Work *work, int arg)
{
    brf_800C53E4(work, arg);
    brf_800C5EAC(work);
}
typedef struct
{
    short sel;
    short arg;
} BrfDispatch;

extern int brf_dword_800C3430;

void brf_800C600C(Work *work)
{
    int idx = work->field_70 - 9;
    BrfDispatch e = ((BrfDispatch *)&brf_dword_800C3430)[idx];
    int arg = e.arg;

    if (e.sel == 0)
    {
        brf_800C5FB4(work, arg);
    }
    else if (e.sel == 1)
    {
        brf_800C5FB4(work, arg);
        brf_800C5FE0(work, arg);
    }
}
void brf_800C609C(Work *work, int sel, int arg)
{
    if (sel == 0)
    {
        brf_800C5FB4(work, arg);
    }
    else if (sel == 1)
    {
        brf_800C5FB4(work, arg);
        brf_800C5FE0(work, arg);
    }
}
void brf_800C60FC(Work *work)
{
    int i;
    int found;

    GV_PauseLevel |= GV_PAUSE_STOP;
    DG_FreeObjectQueue();
    GV_ResetPacketMemory();
    brf_800C5F74(work);

    switch (work->field_70)
    {
    case 0:
    case 4:
        brf_800C609C(work, 1, 0x10);
        break;
    case 8:
        if (work->field_D4 == 0)
        {
            brf_800C609C(work, 1, 0x11);
        }
        else
        {
            found = 0;
            for (i = 0; i < 16; i++)
            {
                if (work->field_80[i] == 0)
                {
                    found = 1;
                }
            }
            if (!found)
            {
                brf_800C609C(work, 0, 0x12);
            }
        }
        break;
    default:
        brf_800C600C(work);
        break;
    }

    GV_ResetPacketMemory();
    GV_PauseLevel &= ~GV_PAUSE_STOP;
    DG_RestartMainChanlSystem();
}

void brf_800C6228(Work *work, int a1, int a2)
{
    GM_SeSet2(0, 0x3F, 0xB7);
    brf_800C60FC(work);
    GM_VoxStream(work->field_730[a1], 0x40000000);
    work->field_74 = work->field_70;
    work->field_70 = a2;
    work->field_D0 = 0;
    work->field_CC = a1;
    GM_SetSound(0x01FFFF0B, 0);
}
void brf_800C62B0(Work *work, int x, int y, int w, int h, int color, int mode)
{
    POLY_FT4 *polys;
    int       i;

    polys = work->field_E60;
    for (i = 0; i < 9; i++)
    {
        work->field_58[i] = 2;
        setRGB0(&polys[i], color, color, color);
    }

    if (mode == 0)
    {
        setXY4(&polys[0], x - 8, y - 8, x, y - 8, x - 8, y, x, y);
        setXY4(&polys[1], x + w, y - 8, x + w + 8, y - 8, x + w, y, x + w + 8, y);
        setXY4(&polys[2], x - 8, y + h, x, y + h, x - 8, y + h + 8, x, y + h + 8);
        setXY4(&polys[3], x + w, y + h, x + w + 8, y + h, x + w, y + h + 8, x + w + 8, y + h + 8);
        setXY4(&polys[4], x, y - 8, x + w, y - 8, x, y, x + w, y);
        setXY4(&polys[5], x, y + h, x + w, y + h, x, y + h + 8, x + w, y + h + 8);
        setXY4(&polys[6], x - 8, y, x, y, x - 8, y + h, x, y + h);
        setXY4(&polys[7], x + w, y, x + w + 8, y, x + w, y + h, x + w + 8, y + h);
        setXY4(&polys[8], x, y, x + w, y, x, y + h, x + w, y + h);
        return;
    }

    if (mode == 1)
    {
        setXY4(&polys[0], x - 6, y - 6, x + 2, y - 6, x - 6, y + 2, x + 2, y + 2);
        setXY4(&polys[1], x + w - 2, y - 6, x + w + 6, y - 6, x + w - 2, y + 2, x + w + 6, y + 2);
        setXY4(&polys[2], x - 6, y + h - 2, x + 2, y + h - 2, x - 6, y + h + 6, x + 2, y + h + 6);
        setXY4(&polys[3], x + w - 2, y + h - 2, x + w + 6, y + h - 2, x + w - 2, y + h + 6, x + w + 6, y + h + 6);
        setXY4(&polys[4], x + 2, y - 6, x + w - 2, y - 6, x + 2, y + 2, x + w - 2, y + 2);
        setXY4(&polys[5], x + 2, y + h - 2, x + w - 2, y + h - 2, x + 2, y + h + 6, x + w - 2, y + h + 6);
        setXY4(&polys[6], x - 6, y + 2, x + 2, y + 2, x - 6, y + h - 2, x + 2, y + h - 2);
        setXY4(&polys[7], x + w - 2, y + 2, x + w + 6, y + 2, x + w - 2, y + h - 2, x + w + 6, y + h - 2);
        setXY4(&polys[8], x + 2, y + 2, x + w - 2, y + 2, x + 2, y + h - 2, x + w - 2, y + h - 2);
    }
    else if (mode == 2)
    {
        setXY4(&polys[0], x - 4, y - 4, x + 4, y - 4, x - 4, y + 4, x + 4, y + 4);
        setXY4(&polys[1], x + w - 4, y - 4, x + w + 4, y - 4, x + w - 4, y + 4, x + w + 4, y + 4);
        setXY4(&polys[2], x - 4, y + h - 4, x + 4, y + h - 4, x - 4, y + h + 4, x + 4, y + h + 4);
        setXY4(&polys[3], x + w - 4, y + h - 4, x + w + 4, y + h - 4, x + w - 4, y + h + 4, x + w + 4, y + h + 4);
        setXY4(&polys[4], x + 4, y - 4, x + w - 4, y - 4, x + 4, y + 4, x + w - 4, y + 4);
        setXY4(&polys[5], x + 4, y + h - 4, x + w - 4, y + h - 4, x + 4, y + h + 4, x + w - 4, y + h + 4);
        setXY4(&polys[6], x - 4, y + 4, x + 4, y + 4, x - 4, y + h - 4, x + 4, y + h - 4);
        setXY4(&polys[7], x + w - 4, y + 4, x + w + 4, y + 4, x + w - 4, y + h - 4, x + w + 4, y + h - 4);
        setXY4(&polys[8], x + 4, y + 4, x + w - 4, y + 4, x + 4, y + h - 4, x + w - 4, y + h - 4);
    }
}
void brf_800C65C8(Work *work)
{
    int i = 8;
    char *p = (char *)work + i;

    for (; i >= 0; i--, p--)
    {
        p[0x58] = 0;
    }
}
void brf_800C65E8(Work *work)
{
    int i = 0x2B;
    char *p = (char *)work + i;

    for (; i >= 0; i--, p--)
    {
        p[0x2C] = 0;
    }
    brf_800C65C8(work);
}
void brf_800C6620(Work *work)
{
    work->field_FD4 = 0;
    work->field_FD8 = 0;
    work->field_FDC = 0;
    work->field_FE0 = 0;
}
void brf_800C6634(Work *work)
{
    POLY_FT4 *poly = work->field_780;
    int i;

    for (i = 0; i < 16; i++)
    {
        if (work->field_80[i] == 1)
        {
            poly[i + 9].r0 = 0x46;
            poly[i + 9].g0 = 0x50;
            poly[i + 9].b0 = 0x4B;
        }
    }

    if (work->field_80[1] == 1)
    {
        poly[27].r0 = 0x46; poly[27].g0 = 0x50; poly[27].b0 = 0x4B;
        poly[28].r0 = 0x46; poly[28].g0 = 0x50; poly[28].b0 = 0x4B;
    }
    if (work->field_80[3] == 1)
    {
        poly[29].r0 = 0x46; poly[29].g0 = 0x50; poly[29].b0 = 0x4B;
        poly[30].r0 = 0x46; poly[30].g0 = 0x50; poly[30].b0 = 0x4B;
    }
    if (work->field_80[5] == 1)
    {
        poly[31].r0 = 0x46; poly[31].g0 = 0x50; poly[31].b0 = 0x4B;
        poly[32].r0 = 0x46; poly[32].g0 = 0x50; poly[32].b0 = 0x4B;
    }
    if (work->field_80[10] == 1)
    {
        poly[33].r0 = 0x46; poly[33].g0 = 0x50; poly[33].b0 = 0x4B;
        poly[34].r0 = 0x46; poly[34].g0 = 0x50; poly[34].b0 = 0x4B;
    }
    if (work->field_80[13] == 1)
    {
        poly[35].r0 = 0x46; poly[35].g0 = 0x50; poly[35].b0 = 0x4B;
        poly[36].r0 = 0x46; poly[36].g0 = 0x50; poly[36].b0 = 0x4B;
    }
    if (work->field_80[15] == 1)
    {
        poly[37].r0 = 0x46; poly[37].g0 = 0x50; poly[37].b0 = 0x4B;
        poly[38].r0 = 0x46; poly[38].g0 = 0x50; poly[38].b0 = 0x4B;
    }
    if (work->field_80[0] == 1 && work->field_80[1] == 1)
    {
        poly[5].r0 = 0x46;
        poly[5].g0 = 0x50;
        poly[5].b0 = 0x4B;
    }
    if (work->field_80[2] == 1 && work->field_80[3] == 1 && work->field_80[4] == 1 &&
        work->field_80[5] == 1 && work->field_80[6] == 1)
    {
        poly[6].r0 = 0x46;
        poly[6].g0 = 0x50;
        poly[6].b0 = 0x4B;
    }
    if (work->field_80[7] == 1 && work->field_80[8] == 1 && work->field_80[9] == 1 &&
        work->field_80[10] == 1 && work->field_80[11] == 1 && work->field_80[12] == 1 &&
        work->field_80[13] == 1 && work->field_80[14] == 1 && work->field_80[15] == 1)
    {
        poly[7].r0 = 0x46;
        poly[7].g0 = 0x50;
        poly[7].b0 = 0x4B;
    }
}
void brf_800C68EC(Work *work, int a1, int a2, int a3)
{
    work->field_FD8 = work->field_70;
    work->field_FD4 = a1;
    work->field_FDC = a2;
    work->field_70 = a2;
    work->field_D0 = 0;
    work->field_FE0 = a3;
    GM_SeSet2(0, 0x3F, 0x1F);
}
void brf_800C6930(Work *work, int idx1, int idx2, int base_y)
{
    POLY_FT4 *p = work->field_780;
    int x0, x3;

    x0 = p[idx1].x0;
    x3 = p[idx1].x3;
    p[idx1].y0 = base_y + 0xA;
    p[idx1].y1 = base_y + 0xA;
    p[idx1].y2 = base_y + 0xB;
    p[idx1].y3 = base_y + 0xB;
    p[idx1].x0 = x0;
    p[idx1].x1 = x3;
    p[idx1].x2 = x0;
    p[idx1].x3 = x3;

    x0 = p[idx2].x0;
    x3 = p[idx2].x3;
    p[idx2].y0 = base_y - 4;
    p[idx2].y1 = base_y - 4;
    p[idx2].y2 = base_y + 0xA;
    p[idx2].y3 = base_y + 0xA;
    p[idx2].x0 = x0;
    p[idx2].x1 = x3;
    p[idx2].x2 = x0;
    p[idx2].x3 = x3;
}
int brf_800C69B4(Work *work, int idx, int y, int h)
{
    POLY_FT4 *p = work->field_780;
    int x0 = p[idx].x0;
    int x3 = p[idx].x3;

    p[idx].y0 = y;
    p[idx].y1 = y;
    p[idx].y2 = y + 0xD;
    p[idx].y3 = y + 0xD;
    p[idx].x0 = x0;
    p[idx].x1 = x3;
    p[idx].x2 = x0;
    p[idx].x3 = x3;
    return y + h;
}
void brf_800C69FC(Work *work, int lo, int hi)
{
    POLY_FT4 *p = work->field_780;
    int d = work->field_D0;
    int color;

    if (d < lo) return;
    if (hi < d) return;

    work->field_2C[0] = 3;
    work->field_2C[1] = 3;
    work->field_2C[43] = 3;

    color = (d - lo) * 8;

    p[0].x0 = -0xA0; p[0].y0 = -0x70;
    p[0].x1 = 0;     p[0].y1 = -0x70;
    p[0].x2 = -0xA0; p[0].y2 = 0x70;
    p[0].x3 = 0;     p[0].y3 = 0x70;
    p[0].r0 = color; p[0].g0 = color; p[0].b0 = color;

    p[1].x0 = 0;     p[1].y0 = -0x70;
    p[1].x1 = 0xA0;  p[1].y1 = -0x70;
    p[1].x2 = 0;     p[1].y2 = 0;
    p[1].x3 = 0xA0;  p[1].y3 = 0;
    p[1].r0 = color; p[1].g0 = color; p[1].b0 = color;

    p[43].x0 = 0;    p[43].y0 = 0;
    p[43].x1 = 0xA0; p[43].y1 = 0;
    p[43].x2 = 0;    p[43].y2 = 0x70;
    p[43].x3 = 0xA0; p[43].y3 = 0x70;
    p[43].r0 = color; p[43].g0 = color; p[43].b0 = color;
}
void brf_800C6AD0(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->field_780;
    int d = work->field_D0;
    int sxl;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    sxl = -70 - (d - a1) * 24;
    p[2].x0 = sxl;
    p[2].y0 = -12;
    p[2].x1 = sxl + 140;
    p[2].y1 = -12;
    p[2].x2 = sxl;
    p[2].y2 = 0;
    p[2].x3 = sxl + 140;
    p[2].y3 = 0;
    p[3].x0 = sxl;
    p[3].y0 = -12;
    p[3].x1 = sxl + 140;
    p[3].y1 = -12;
    p[3].x2 = sxl;
    p[3].y2 = 0;
    p[3].x3 = sxl + 140;
    p[3].y3 = 0;
}
void brf_800C6B54(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->field_780;
    int d = work->field_D0;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    q = -12 - (d - a1) * 83 / 3;
    p[2].x0 = -142;
    p[2].y0 = q;
    p[2].x1 = -2;
    p[2].y1 = q;
    p[2].x2 = -142;
    p[2].y2 = q + 12;
    p[2].x3 = -2;
    p[2].y3 = q + 12;
    p[3].x0 = -142;
    p[3].y0 = q;
    p[3].x1 = -2;
    p[3].y1 = q;
    p[3].x2 = -142;
    p[3].y2 = q + 12;
    p[3].x3 = -2;
    p[3].y3 = q + 12;
}
void brf_800C6C00(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->field_780;
    int d = work->field_D0;
    int diff;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->field_2C[4] = 1;
    diff = d - a1;
    p[4].x0 = -142;
    p[4].y0 = diff * 13 - 95;
    p[4].x1 = -22;
    p[4].y1 = diff * 13 - 95;
    p[4].x2 = -142;
    p[4].y2 = diff * 13 - 78;
    p[4].x3 = -22;
    p[4].y3 = diff * 13 - 78;
}
void brf_800C6C74(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->field_780;
    int d = work->field_D0;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->field_2C[5] = 1;
    q = (d - a1) * 46 / 3;
    p[5].x0 = -142;
    p[5].y0 = q - 95;
    p[5].x1 = -46;
    p[5].y1 = q - 95;
    p[5].x2 = -142;
    p[5].y2 = q - 78;
    p[5].x3 = -46;
    p[5].y3 = q - 78;
}
void brf_800C6D04(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->field_780;
    int d = work->field_D0;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->field_2C[6] = 1;
    q = (d - a1) * 66 / 4;
    p[6].x0 = -142;
    p[6].y0 = q - 95;
    p[6].x1 = -22;
    p[6].y1 = q - 95;
    p[6].x2 = -142;
    p[6].y2 = q - 78;
    p[6].x3 = -22;
    p[6].y3 = q - 78;
}
void brf_800C6D7C(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->field_780;
    int d = work->field_D0;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->field_2C[7] = 1;
    q = (d - a1) * 86 / 5;
    p[7].x0 = -142;
    p[7].y0 = q - 95;
    p[7].x1 = -46;
    p[7].y1 = q - 95;
    p[7].x2 = -142;
    p[7].y2 = q - 78;
    p[7].x3 = -46;
    p[7].y3 = q - 78;
}
void brf_800C6E14(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->field_780;
    int d = work->field_D0;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->field_2C[8] = 1;
    q = (d - a1) * 23;
    p[8].x0 = -142;
    p[8].y0 = q - 95;
    p[8].x1 = -86;
    p[8].y1 = q - 95;
    p[8].x2 = -142;
    p[8].y2 = q - 83;
    p[8].x3 = -86;
    p[8].y3 = q - 83;
}
void brf_800C6E88(Work *work, int tick)
{
    POLY_FT4 *p = work->field_780;
    int n;
    int y;
    int column_right;
    short last_right;

    if (work->field_D0 != tick) return;

    n = 1;
    if (work->field_80[0] == 1) n++;
    n = n * 20 - 7;
    column_right = 20;
    y = -41 - n / 2;
    setXY4(&p[25], -46, -41, column_right, -41, -46, -40, column_right, -40);
    setXY4(&p[26], 19, y - 2, 23, y - 2, 19, -41 + n / 2 + 3, 23, -41 + n / 2 + 3);
    y = brf_800C69B4(work, 9, y, 20);
    last_right = 20;
    if (work->field_80[0] == 1)
    {
        brf_800C6930(work, 27, 28, y);
        brf_800C69B4(work, 10, y, 20);
    }

    n = 3;
    if (work->field_80[2] == 1) n++;
    if (work->field_80[4] == 1) n++;
    n = n * 20 - 7;
    y = -21 - n / 2;
    setXY4(&p[39], -24, -21, column_right, -21, -24, -20, column_right, -20);
    setXY4(&p[40], 19, y - 2, 23, y - 2, 19, -21 + n / 2 + 3, 23, -21 + n / 2 + 3);
    y = brf_800C69B4(work, 11, y, 20);
    if (work->field_80[2] == 1)
    {
        brf_800C6930(work, 29, 30, y);
        y = brf_800C69B4(work, 12, y, 20);
    }
    y = brf_800C69B4(work, 13, y, 20);
    if (work->field_80[4] == 1)
    {
        brf_800C6930(work, 31, 32, y);
        y = brf_800C69B4(work, 14, y, 20);
    }
    brf_800C69B4(work, 15, y, 20);

    n = 6;
    if (work->field_80[9] == 1) n++;
    if (work->field_80[12] == 1) n++;
    if (work->field_80[14] == 1) n++;
    n = n * 17 - 4;
    y = -1 - n / 2;
    setXY4(&p[41], -46, -1, last_right, -1, -46, 0, last_right, 0);
    setXY4(&p[42], 19, y - 2, 23, y - 2, 19, -1 + n / 2 + 3, 23, -1 + n / 2 + 3);
    y = brf_800C69B4(work, 16, y, 17);
    y = brf_800C69B4(work, 17, y, 17);
    y = brf_800C69B4(work, 20, y, 17);
    y = brf_800C69B4(work, 18, y, 17);
    if (work->field_80[9] == 1)
    {
        brf_800C6930(work, 33, 34, y);
        y = brf_800C69B4(work, 19, y, 17);
    }
    y = brf_800C69B4(work, 21, y, 17);
    if (work->field_80[12] == 1)
    {
        brf_800C6930(work, 35, 36, y);
        y = brf_800C69B4(work, 22, y, 17);
    }
    y = brf_800C69B4(work, 23, y, 17);
    if (work->field_80[14] == 1)
    {
        brf_800C6930(work, 37, 38, y);
        brf_800C69B4(work, 24, y, 17);
    }
    if (work->field_74 == 4 || work->field_74 == 8) work->field_D0 = 63;
}
void brf_800C731C(Work *work, int first, int last)
{
    POLY_FT4 *p = work->field_780;
    int tick = work->field_D0;
    int width;
    int y0, y3;
    if (tick < first || last < tick) return;
    switch (work->field_74)
    {
    case 5: case 9: case 10:
        work->field_2C[25] = 1;
        width = (tick - first) * 11;
        y0 = p[25].y0;
        y3 = p[25].y3;
        setXY4(&p[25], -46, y0, width - 46, y0,
               -46, y3, width - 46, y3);
        break;
    case 11: case 12: case 13: case 14: case 15:
        work->field_2C[39] = 1;
        width = (tick - first) * 44 / 6;
        y0 = p[39].y0;
        y3 = p[39].y3;
        setXY4(&p[39], -24, y0, width - 24, y0,
               -24, y3, width - 24, y3);
        break;
    default:
        work->field_2C[41] = 1;
        width = (tick - first) * 11;
        y0 = p[41].y0;
        y3 = p[41].y3;
        setXY4(&p[41], -46, y0, width - 46, y0,
               -46, y3, width - 46, y3);
        break;
    }
}
const char brf_dword_800E1150[] = {0x0, 0x0, 0x0, 0x0};

void brf_800C7488(Work *work, int first, int last)
{
    POLY_FT4 *p = work->field_780;
    int tick = work->field_D0;
    unsigned short x;
    int y0, y3;
    if (tick < first || last < tick) return;
    switch (work->field_74)
    {
    case 5: case 9: case 10:
        work->field_2C[26] = 1;
        x = (tick - first) * 11;
        y0 = p[26].y0;
        y3 = p[26].y3;
        setXY4(&p[26], x - 47, y0, x - 43, y0,
               x - 47, y3, x - 43, y3);
        break;
    case 11: case 12: case 13: case 14: case 15:
        work->field_2C[40] = 1;
        x = (tick - first) * 44 / 6;
        y0 = p[40].y0;
        y3 = p[40].y3;
        setXY4(&p[40], x - 25, y0, x - 21, y0,
               x - 25, y3, x - 21, y3);
        break;
    default:
        work->field_2C[42] = 1;
        x = (tick - first) * 11;
        y0 = p[42].y0;
        y3 = p[42].y3;
        setXY4(&p[42], x - 47, y0, x - 43, y0,
               x - 47, y3, x - 43, y3);
        break;
    }
}
const char brf_dword_800E1180[] = {0x0, 0x0, 0x0, 0x0};

void brf_800C75F0(Work *work, int first, int last)
{
    POLY_FT4 *p = work->field_780;
    int tick = work->field_D0;
    int saved;
    int y0, y3;
    if (tick < first || last < tick) return;
    switch (work->field_74)
    {
    case 5: case 9: case 10:
    {
        int d;
        work->field_2C[9] = 1;
        d = tick - first;
        tick = d * 52 / 6;
        y0 = p[9].y0;
        y3 = p[9].y3;
        setXY4(&p[9], 26, y0, tick + 26, y0,
               26, y3, tick + 26, y3);
        if (work->field_80[0] == 1)
        {
            tick = d;
            tick = tick * 14;
            work->field_2C[10] = 1;
            work->field_2C[27] = 1;
            work->field_2C[28] = 1;
            y0 = p[10].y0;
            y3 = p[10].y3;
            setXY4(&p[10], 46, y0, tick + 46, y0,
                   46, y3, tick + 46, y3);
        }
        break;
    }
    case 11: case 12: case 13: case 14: case 15:
    {
        int d = tick - first;
        work->field_2C[11] = 1;
        tick = d;
        tick = tick * 10;
        y0 = p[11].y0;
        y3 = p[11].y3;
        setXY4(&p[11], 26, y0, tick + 26, y0,
               26, y3, tick + 26, y3);
        saved = tick;
        tick = d * 88 / 6;
        work->field_2C[13] = 1;
        y0 = p[13].y0;
        y3 = p[13].y3;
        setXY4(&p[13], 26, y0, tick + 26, y0,
               26, y3, tick + 26, y3);
        work->field_2C[15] = 1;
        y0 = p[15].y0;
        y3 = p[15].y3;
        setXY4(&p[15], 26, y0, saved + 26, y0,
               26, y3, saved + 26, y3);
        if (work->field_80[2] == 1)
        {
            work->field_2C[12] = 1;
            work->field_2C[29] = 1;
            work->field_2C[30] = 1;
            tick = d * 12;
            y0 = p[12].y0;
            y3 = p[12].y3;
            setXY4(&p[12], 46, y0, tick + 46, y0,
                   46, y3, tick + 46, y3);
        }
        if (work->field_80[4] == 1)
        {
            work->field_2C[14] = 1;
            work->field_2C[31] = 1;
            work->field_2C[32] = 1;
            tick = d * 6;
            y0 = p[14].y0;
            y3 = p[14].y3;
            setXY4(&p[14], 46, y0, tick + 46, y0,
                   46, y3, tick + 46, y3);
        }
        break;
    }
    default:
    {
        int d;
        work->field_2C[16] = 1;
        d = tick - first;
        tick = d * 28 / 6;
        y0 = p[16].y0;
        y3 = p[16].y3;
        setXY4(&p[16], 26, y0, tick + 26, y0,
               26, y3, tick + 26, y3);
        work->field_2C[17] = 1;
        tick = d * 6;
        y0 = p[17].y0;
        y3 = p[17].y3;
        setXY4(&p[17], 26, y0, tick + 26, y0,
               26, y3, tick + 26, y3);
        work->field_2C[18] = 1;
        tick = d;
        tick = tick * 16;
        y0 = p[18].y0;
        y3 = p[18].y3;
        setXY4(&p[18], 26, y0, tick + 26, y0,
               26, y3, tick + 26, y3);
        saved = tick;
        if (work->field_80[9] == 1)
        {
            work->field_2C[19] = 1;
            work->field_2C[33] = 1;
            work->field_2C[34] = 1;
            tick = d * 64 / 6;
            y0 = p[19].y0;
            y3 = p[19].y3;
            setXY4(&p[19], 46, y0, tick + 46, y0,
                   46, y3, tick + 46, y3);
        }
        work->field_2C[20] = 1;
        y0 = p[20].y0;
        y3 = p[20].y3;
        setXY4(&p[20], 26, y0, saved + 26, y0,
               26, y3, saved + 26, y3);
        work->field_2C[21] = 1;
        tick = d * 88 / 6;
        y0 = p[21].y0;
        y3 = p[21].y3;
        setXY4(&p[21], 26, y0, tick + 26, y0,
               26, y3, tick + 26, y3);
        if (work->field_80[12] == 1)
        {
            work->field_2C[22] = 1;
            work->field_2C[35] = 1;
            work->field_2C[36] = 1;
            y0 = p[22].y0;
            y3 = p[22].y3;
            setXY4(&p[22], 46, y0, tick + 46, y0,
                   46, y3, tick + 46, y3);
        }
        work->field_2C[23] = 1;
        tick = d * 104 / 6;
        y0 = p[23].y0;
        y3 = p[23].y3;
        setXY4(&p[23], 26, y0, tick + 26, y0,
               26, y3, tick + 26, y3);
        if (work->field_80[14] == 1)
        {
            work->field_2C[24] = 1;
            work->field_2C[37] = 1;
            work->field_2C[38] = 1;
            tick = d * 100 / 6;
            y0 = p[24].y0;
            y3 = p[24].y3;
            setXY4(&p[24], 46, y0, tick + 46, y0,
                   46, y3, tick + 46, y3);
        }
        break;
    }
    }
}
const char brf_dword_800E11B0[] = {0x0, 0x0, 0x0, 0x0};
void brf_800C62B0(Work *work, int x, int y, int w, int h, int a5, int a6);

void brf_800C7B28(Work *work, int arg)
{
    POLY_FT4 *p = work->field_780;
    int idx = work->field_74;
    int x0, x3, y0, y3;

    if (work->field_D0 < arg)
    {
        return;
    }
    x0 = p[idx].x0;
    x3 = p[idx].x3;
    y0 = p[idx].y0;
    y3 = p[idx].y3;
    brf_800C62B0(work, x0, y0, x3 - x0, y3 - y0, 0x80, 1);
}
void brf_800C7B94(Work *work)
{
    POLY_FT4 *from, *to;
    int x0, y0, w0, h0;
    int x1, y1, w1, h1;
    int dx, dy, dw, dh;
    int x, y, w, h;

    from = &work->field_780[work->field_FD8];
    to = &work->field_780[work->field_FDC];
    x0 = from->x0;
    x1 = to->x0;
    dx = (x1 - x0) * work->field_D0 / work->field_FE0;
    y0 = from->y0;
    y1 = to->y0;
    dy = (y1 - y0) * work->field_D0 / work->field_FE0;
    w0 = from->x3 - x0;
    w1 = to->x3 - x1;
    dw = (w1 - w0) * work->field_D0 / work->field_FE0;
    h0 = from->y3 - y0;
    h1 = to->y3 - y1;
    dh = (h1 - h0) * work->field_D0 / work->field_FE0;
    x = x0 + dx;
    y = y0 + dy;
    w = w0 + dw;
    h = h0 + dh;

    switch (work->field_FD4)
    {
    case 1:
        brf_800C62B0(work, x, y, w, h, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    case 2:
        brf_800C62B0(work, x, y0, w, h0, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 3;
            work->field_D0 = 0;
            work->field_FE0 = 3;
        }
        break;
    case 3:
        brf_800C62B0(work, x1, y, w1, h, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    case 4:
        brf_800C62B0(work, x0, y, w0, h, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 5;
            work->field_D0 = 0;
            work->field_FE0 = 3;
        }
        break;
    case 5:
        brf_800C62B0(work, x, y1, w, h1, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    case 6:
        brf_800C62B0(work, x0, y, w0, h, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 7;
            work->field_D0 = 0;
            work->field_FE0 = 1;
        }
        break;
    case 7:
        brf_800C62B0(work, x, y1, w, h1, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    case 8:
        brf_800C62B0(work, x, y0, w, h0, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 9;
            work->field_D0 = 0;
            work->field_FE0 = 2;
        }
        break;
    case 9:
        brf_800C62B0(work, x1, y, w1, h, 0x80, 1);
        if (work->field_D0 >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    }
}
const char brf_dword_800E11D8[] = {0x0, 0x0, 0x0, 0x0};


void brf_800C7F20(Work *work)
{
    work->field_2C[9] = 0;
    work->field_2C[10] = 0;
    work->field_2C[25] = 0;
    work->field_2C[26] = 0;
    work->field_2C[27] = 0;
    work->field_2C[28] = 0;
}
void brf_800C7F3C(Work *work)
{
    work->field_2C[9] = 1;
    if (work->field_80[0] == 1)
    {
        work->field_2C[10] = 1;
        work->field_2C[27] = 1;
        work->field_2C[28] = 1;
    }
    work->field_2C[25] = 1;
    work->field_2C[26] = 1;
}
void brf_800C7F6C(Work *work)
{
    work->field_2C[11] = 0;
    work->field_2C[12] = 0;
    work->field_2C[13] = 0;
    work->field_2C[14] = 0;
    work->field_2C[15] = 0;
    work->field_2C[29] = 0;
    work->field_2C[30] = 0;
    work->field_2C[31] = 0;
    work->field_2C[32] = 0;
    work->field_2C[39] = 0;
    work->field_2C[40] = 0;
}
void brf_800C7F9C(Work *work)
{
    work->field_2C[11] = 1;
    work->field_2C[13] = 1;
    work->field_2C[15] = 1;
    if (work->field_80[2] == 1)
    {
        work->field_2C[12] = 1;
        work->field_2C[29] = 1;
        work->field_2C[30] = 1;
    }
    if (work->field_80[4] == 1)
    {
        work->field_2C[14] = 1;
        work->field_2C[31] = 1;
        work->field_2C[32] = 1;
    }
    work->field_2C[39] = 1;
    work->field_2C[40] = 1;
}
void brf_800C7FF0(Work *work)
{
    work->field_2C[16] = 0;
    work->field_2C[17] = 0;
    work->field_2C[18] = 0;
    work->field_2C[19] = 0;
    work->field_2C[20] = 0;
    work->field_2C[21] = 0;
    work->field_2C[22] = 0;
    work->field_2C[23] = 0;
    work->field_2C[24] = 0;
    work->field_2C[33] = 0;
    work->field_2C[34] = 0;
    work->field_2C[35] = 0;
    work->field_2C[36] = 0;
    work->field_2C[37] = 0;
    work->field_2C[38] = 0;
    work->field_2C[41] = 0;
    work->field_2C[42] = 0;
}
void brf_800C8038(Work *work)
{
    work->field_2C[16] = 1;
    work->field_2C[17] = 1;
    work->field_2C[18] = 1;
    if (work->field_80[9] == 1)
    {
        work->field_2C[19] = 1;
        work->field_2C[33] = 1;
        work->field_2C[34] = 1;
    }
    work->field_2C[20] = 1;
    work->field_2C[21] = 1;
    if (work->field_80[12] == 1)
    {
        work->field_2C[22] = 1;
        work->field_2C[35] = 1;
        work->field_2C[36] = 1;
    }
    work->field_2C[23] = 1;
    if (work->field_80[14] == 1)
    {
        work->field_2C[24] = 1;
        work->field_2C[37] = 1;
        work->field_2C[38] = 1;
    }
    work->field_2C[41] = 1;
    work->field_2C[42] = 1;
}
void brf_800C80A8(Work *work)
{
    brf_800C7F20(work);
}
void brf_800C80C8(Work *work)
{
    brf_800C7F3C(work);
}
void brf_800C80E8(Work *work)
{
    brf_800C7FF0(work);
}
void brf_800C8108(Work *work)
{
    brf_800C8038(work);
}
void brf_800C8128(Work *work)
{
    brf_800C7F20(work);
    brf_800C7F9C(work);
}
void brf_800C8154(Work *work)
{
    brf_800C7F6C(work);
    brf_800C7F3C(work);
}
void brf_800C8180(Work *work)
{
    brf_800C7F6C(work);
    brf_800C8038(work);
}
void brf_800C81AC(Work *work)
{
    brf_800C7FF0(work);
    brf_800C7F9C(work);
}
void brf_800C81D8(Work *work)
{
    int i;
    int found;

    work->field_70 = 8;

    if (work->field_D4 == 0)
    {
        brf_800C6228(work, 0x11, 0x1F);
        return;
    }

    if (work->field_7C == 0)
    {
        found = 0;
        for (i = 0; i < 16; i++)
        {
            if (work->field_80[i] == 0)
            {
                found = 1;
            }
        }
        if (!found)
        {
            brf_800C6228(work, 0x12, 0x22);
            return;
        }
    }

    work->field_70 = 0x1D;
    GM_SeSet2(0, 0x3F, 0x21);
    brf_800C65C8(work);
    work->field_D0 = 0;
}
void brf_800C829C(Work *work)
{
    GCL_ARGS args0, args1, args2;
    long values0[2], values1[8], values2[8];
    int frame, press, i, x, shade;
    int red, green, blue;
    POLY_FT4 *poly;

    frame = work->field_D0;
    args0.argc = 2;
    args0.argv = values0;
    args1.argc = 8;
    args1.argv = values1;
    args2.argc = 8;
    args2.argv = values2;
    press = work->pad->press;
    poly = work->field_780;
    switch (work->field_70)
    {
    case 0:
        brf_800C6228(work, 16, 1);
        brf_800C65E8(work);
        work->field_74 = 5;
        break;
    case 1:
        if (work->field_D0 >= 30)
        {
            work->field_D0 = 0;
            work->field_70 = 2;
            brf_800C5230(work);
        }
        break;
    case 2:
        if (work->field_D0 < work->field_730[19])
        {
            if ((press & 0x40) && work->field_D0 >= 50)
            {
                work->field_70 = 30;
                work->field_D0 = 0;
                work->field_78 = 1;
                GM_StreamPlayStop();
            }
        }
        else
        {
            work->field_70 = 25;
            work->field_78 = 1;
            work->field_D0 = 0;
            GM_SetSound(0x01000001, 0);
            brf_800C6634(work);
            GM_StreamPlayStop();
            GV_DestroyActor(work->field_D8);
            GV_DestroyActor(work->field_DC);
        }
        break;
    case 3:
        if (work->field_D0 >= 50)
        {
            values0[0] = work->field_78;
            values0[1] = work->field_7C;
            for (i = 0; i < 8; i++) values1[i] = work->field_80[i];
            for (i = 0; i < 8; i++) values2[i] = work->field_80[i + 8];
            GV_DestroyActor(work->field_D8);
            GV_DestroyActor(work->field_DC);
            goto run_scripts;
        }
        break;
    case 25:
        if (!work->field_FE4)
        {
            if (frame < 9)
            {
                i = 170 - frame * 30;
                work->field_2C[2] = 1;
                work->field_2C[3] = 1;
                setXY4(&poly[2], i, -12, i + 140, -12, i, 0, i + 140, 0);
                setRGB0(&poly[2], 70, 80, 75);
                i = frame * 30 - 310;
                setXY4(&poly[3], i, -12, i + 140, -12, i, 0, i + 140, 0);
                setRGB0(&poly[3], 70, 80, 75);
                if (frame == 1) GM_SeSet2(0, 63, 125);
            }
            else if (frame < 13)
            {
                break;
            }
            else if (frame < 17)
            {
                shade = (frame - 12) * 32;
                goto draw_flash;
            }
            else if (frame < 25)
            {
                shade = 128;
                goto draw_flash;
            }
            else if (frame < 29)
            {
                shade = 128 - (frame - 24) * 32;
draw_flash:
                brf_800C62B0(work, -70, -12, 140, 12, shade, 0);
            }
            else if (frame < 64)
            {
                brf_800C69FC(work, 28, 44);
                brf_800C6AD0(work, 28, 31);
                brf_800C6B54(work, 31, 34);
                brf_800C6C00(work, 35, 37);
                brf_800C6C74(work, 36, 39);
                brf_800C6D04(work, 37, 41);
                brf_800C6D7C(work, 38, 43);
                brf_800C6E14(work, 39, 46);
                brf_800C6E88(work, 48);
                brf_800C731C(work, 49, 55);
                brf_800C7488(work, 49, 55);
                brf_800C75F0(work, 56, 62);
                brf_800C7B28(work, 63);
            }
            else
            {
                work->field_FE4 = 1;
                work->field_D0 = 0;
                work->field_70 = work->field_74;
                brf_800C6620(work);
            }
        }
        else if (frame < 17)
        {
            work->field_2C[0] = 3;
            work->field_2C[1] = 3;
            work->field_2C[2] = 1;
            work->field_2C[3] = 1;
            work->field_2C[4] = 1;
            work->field_2C[5] = 1;
            work->field_2C[6] = 1;
            work->field_2C[7] = 1;
            work->field_2C[8] = 1;
            work->field_2C[43] = 3;
            brf_800C6E88(work, 1);
            brf_800C731C(work, 2, 8);
            brf_800C7488(work, 2, 8);
            brf_800C75F0(work, 9, 15);
            brf_800C7B28(work, 16);
        }
        else
        {
            work->field_D0 = 0;
            work->field_70 = work->field_74;
            brf_800C6620(work);
        }
        break;
    case 4:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x4000)
        {
            brf_800C68EC(work, 1, 5, 1);
            brf_800C80C8(work);
        }
        else if (press & 0x20) brf_800C6228(work, 16, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 5:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x2000)
        {
            brf_800C68EC(work, 2, work->field_64, 3);
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 1, 4, 1);
            brf_800C80A8(work);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 1, 6, 1);
            brf_800C8128(work);
        }
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 6:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x2000)
        {
            brf_800C68EC(work, 2, work->field_68, 3);
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 1, 5, 1);
            brf_800C8154(work);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 1, 7, 1);
            brf_800C8180(work);
        }
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 7:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x2000)
        {
            brf_800C68EC(work, 2, work->field_6C, 3);
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 1, 6, 1);
            brf_800C81AC(work);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 1, 8, 3);
            brf_800C80E8(work);
        }
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 8:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x1000)
        {
            brf_800C68EC(work, 1, 7, 3);
            brf_800C8108(work);
        }
        else if (press & 0x20) brf_800C81D8(work);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 9:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 5, 3);
            work->field_64 = 9;
        }
        else if (press & 0x4000)
        {
            if (work->field_80[0] == 1)
            {
                brf_800C68EC(work, 6, 10, 2);
            }
        }
        else if (press & 0x20) brf_800C6228(work, 0, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 10:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 5, 3);
            work->field_64 = 10;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 8, 9, 1);
        }
        else if (press & 0x20) brf_800C6228(work, 1, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 11:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 6, 3);
            work->field_68 = 11;
        }
        else if (press & 0x4000)
        {
            if (work->field_80[2] == 1)
            {
                brf_800C68EC(work, 6, 12, 2);
            }
            else
            {
                brf_800C68EC(work, 1, 13, 2);
            }
        }
        else if (press & 0x20) brf_800C6228(work, 2, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 12:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 6, 3);
            work->field_68 = 12;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 8, 11, 1);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 8, 13, 1);
        }
        else if (press & 0x20) brf_800C6228(work, 3, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 13:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 6, 3);
            work->field_68 = 13;
        }
        else if (press & 0x1000)
        {
            if (work->field_80[2] == 1)
            {
                brf_800C68EC(work, 6, 12, 2);
            }
            else
            {
                brf_800C68EC(work, 1, 11, 2);
            }
        }
        else if (press & 0x4000)
        {
            if (work->field_80[4] == 1)
            {
                brf_800C68EC(work, 6, 14, 2);
            }
            else
            {
                brf_800C68EC(work, 1, 15, 2);
            }
        }
        else if (press & 0x20) brf_800C6228(work, 4, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 14:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 6, 3);
            work->field_68 = 14;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 8, 13, 1);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 8, 15, 1);
        }
        else if (press & 0x20) brf_800C6228(work, 5, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 15:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 6, 3);
            work->field_68 = 15;
        }
        else if (press & 0x1000)
        {
            if (work->field_80[4] == 1)
            {
                brf_800C68EC(work, 6, 14, 1);
            }
            else
            {
                brf_800C68EC(work, 1, 13, 1);
            }
        }
        else if (press & 0x20) brf_800C6228(work, 6, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 16:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 16;
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 1, 17, 1);
        }
        else if (press & 0x20) brf_800C6228(work, 7, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 17:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 17;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 1, 16, 1);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 1, 20, 1);
        }
        else if (press & 0x20) brf_800C6228(work, 8, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 18:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 18;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 1, 20, 2);
        }
        else if (press & 0x4000)
        {
            if (work->field_80[9] == 1)
            {
                brf_800C68EC(work, 6, 19, 2);
            }
            else
            {
                brf_800C68EC(work, 1, 21, 2);
            }
        }
        else if (press & 0x20) brf_800C6228(work, 9, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 19:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 19;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 8, 18, 2);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 8, 21, 2);
        }
        else if (press & 0x20) brf_800C6228(work, 10, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 20:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 20;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 1, 17, 1);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 1, 18, 1);
        }
        else if (press & 0x20) brf_800C6228(work, 11, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 21:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 21;
        }
        else if (press & 0x1000)
        {
            if (work->field_80[9] == 1)
            {
                brf_800C68EC(work, 8, 19, 2);
            }
            else
            {
                brf_800C68EC(work, 1, 18, 2);
            }
        }
        else if (press & 0x4000)
        {
            if (work->field_80[12] == 1)
            {
                brf_800C68EC(work, 6, 22, 2);
            }
            else
            {
                brf_800C68EC(work, 1, 23, 2);
            }
        }
        else if (press & 0x20) brf_800C6228(work, 12, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 22:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 22;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 8, 21, 1);
        }
        else if (press & 0x4000)
        {
            brf_800C68EC(work, 8, 23, 1);
        }
        else if (press & 0x20) brf_800C6228(work, 13, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 23:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 23;
        }
        else if (press & 0x1000)
        {
            if (work->field_80[12] == 1)
            {
                brf_800C68EC(work, 8, 22, 2);
            }
            else
            {
                brf_800C68EC(work, 1, 21, 2);
            }
        }
        else if (press & 0x4000)
        {
            if (work->field_80[14] == 1)
            {
                brf_800C68EC(work, 6, 24, 2);
            }
        }
        else if (press & 0x20) brf_800C6228(work, 14, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
    case 24:
        if (work->field_FD4) goto animate_cursor;
        if (press & 0x8000)
        {
            brf_800C68EC(work, 4, 7, 3);
            work->field_6C = 24;
        }
        else if (press & 0x1000)
        {
            brf_800C68EC(work, 8, 23, 1);
        }
        else if (press & 0x20) brf_800C6228(work, 15, 26);
        else if (press & 0x40) brf_800C81D8(work);
        break;
animate_cursor:
        brf_800C7B94(work);
        break;
    case 26:
        if (work->field_D0 >= 30)
        {
            work->field_D0 = 0;
            brf_800C65E8(work);
            work->field_70 = 27;
            brf_800C5230(work);
        }
        break;
    case 27:
        if (work->field_D0 < work->field_730[19])
        {
            if ((press & 0x40) && work->field_D0 >= 50 &&
                work->field_D0 <= work->field_730[19] - 100)
            {
                work->field_70 = 30;
                work->field_D0 = 0;
                GM_StreamPlayStop();
            }
        }
        else
        {
            work->field_70 = 28;
            work->field_D0 = 0;
            if (work->field_CC != 16) work->field_D4 = 1;
            GM_StreamPlayStop();
            GV_DestroyActor(work->field_D8);
            GV_DestroyActor(work->field_DC);
            work->field_80[work->field_CC] = 1;
            work->field_CC = 0;
        }
        break;
    case 28:
        work->field_D0 = 0;
        work->field_70 = 25;
        GM_SetSound(0x01000001, 0);
        brf_800C6634(work);
        break;
    case 30:
        if (work->field_D0 >= 100)
        {
            work->field_70 = 28;
            GV_DestroyActor(work->field_D8);
            GV_DestroyActor(work->field_DC);
        }
        break;
    case 31:
        if (work->field_D0 >= 30)
        {
            work->field_D0 = 0;
            brf_800C65E8(work);
            work->field_70 = 32;
            brf_800C5230(work);
        }
        break;
    case 32:
        if (work->field_D0 < work->field_730[19])
        {
            if ((press & 0x40) && work->field_D0 >= 50 &&
                work->field_D0 <= work->field_730[19] - 100)
            {
                work->field_70 = 37;
                work->field_D0 = 0;
                GM_StreamPlayStop();
            }
        }
        else
        {
            work->field_70 = 33;
            work->field_D0 = 0;
            work->field_D4 = 1;
            GM_StreamPlayStop();
            GV_DestroyActor(work->field_D8);
            GV_DestroyActor(work->field_DC);
        }
        break;
    case 37:
        if (work->field_D0 >= 100)
        {
            work->field_70 = 33;
            GV_DestroyActor(work->field_D8);
            GV_DestroyActor(work->field_DC);
        }
        break;
    case 34:
        if (work->field_D0 >= 30)
        {
            work->field_D0 = 0;
            brf_800C65E8(work);
            work->field_70 = 35;
            brf_800C5230(work);
        }
        break;
    case 35:
        if (work->field_D0 < work->field_730[19])
        {
            if ((press & 0x40) && work->field_D0 >= 50 &&
                work->field_D0 <= work->field_730[19] - 100)
            {
                work->field_70 = 37;
                work->field_D0 = 0;
                GM_StreamPlayStop();
            }
        }
        else
        {
            work->field_70 = 36;
            work->field_D0 = 0;
            work->field_D4 = 1;
            work->field_7C = 1;
            GM_StreamPlayStop();
            GV_DestroyActor(work->field_D8);
            GV_DestroyActor(work->field_DC);
        }
        break;
    case 33:
    case 36:
        work->field_D0 = 16;
        work->field_70 = 29;
        break;
    case 29:
        if (work->field_D0 < 17)
        {
            for (i = 0; i < 44; i++)
            {
                x = 16 - work->field_D0;
                shade = 17 - work->field_D0;
                red = poly->r0 * x / shade;
                green = poly->g0 * x / shade;
                blue = poly->b0 * x / shade;
                (*(&poly))->r0 = red;
                (*(&poly))->g0 = green;
                (*(&poly))->b0 = blue;
                poly++;
            }
        }
        else
        {
            values0[0] = work->field_78;
            values0[1] = work->field_7C;
            for (i = 0; i < 8; i++) values1[i] = work->field_80[i];
            for (i = 0; i < 8; i++) values2[i] = work->field_80[i + 8];
run_scripts:
            GCL_ExecProc(work->field_FCC, &args1);
            GCL_ExecProc(work->field_FD0, &args2);
            GCL_ExecProc(work->field_FC8, &args0);
            GV_DestroyActor(&work->actor);
        }
        break;
    }
}

const char brf_dword_800E1274[] = {'i', 'n', 'i', 't'};
const char brf_dword_800E1278[] = {0x0, 0x0, 0x0, 0x0};
const char brf_dword_800E127C[] = {'b', 'r', '_', 'b'};
const char brf_dword_800E1280[] = {'a', 'c', 'k', '_'};
const char brf_dword_800E1284[] = {'l', 0x0, 0x0, 0x0};
const char brf_dword_800E1288[] = {'b', 'r', '_', 'b'};
const char brf_dword_800E128C[] = {'a', 'c', 'k', '_'};
const char brf_dword_800E1290[] = {'r', 'u', 0x0, 0x0};
const char brf_dword_800E1294[] = {'b', 'r', '_', 'b'};
const char brf_dword_800E1298[] = {'r', 'f', 0x0, 0x0};
const char brf_dword_800E129C[] = {'b', 'r', '_', 'f'};
const char brf_dword_800E12A0[] = {'0', '0', 0x0, 0x0};
const char brf_dword_800E12A4[] = {'b', 'r', '_', 'f'};
const char brf_dword_800E12A8[] = {'0', '1', 0x0, 0x0};
const char brf_dword_800E12AC[] = {'b', 'r', '_', 'f'};
const char brf_dword_800E12B0[] = {'0', '2', 0x0, 0x0};
const char brf_dword_800E12B4[] = {'b', 'r', '_', 'f'};
const char brf_dword_800E12B8[] = {'0', '3', 0x0, 0x0};
const char brf_dword_800E12BC[] = {'b', 'r', '_', 'e'};
const char brf_dword_800E12C0[] = {'x', 'i', 't', 0x0};
const char brf_dword_800E12C4[] = {'b', 'r', '_', 's'};
const char brf_dword_800E12C8[] = {'0', '0', 0x0, 0x0};
const char brf_dword_800E12CC[] = {'b', 'r', '_', 's'};
const char brf_dword_800E12D0[] = {'0', '1', 0x0, 0x0};
const char brf_dword_800E12D4[] = {'b', 'r', '_', 's'};
const char brf_dword_800E12D8[] = {'0', '2', 0x0, 0x0};
const char brf_dword_800E12DC[] = {'b', 'r', '_', 's'};
const char brf_dword_800E12E0[] = {'0', '3', 0x0, 0x0};
const char brf_dword_800E12E4[] = {'b', 'r', '_', 's'};
const char brf_dword_800E12E8[] = {'0', '4', 0x0, 0x0};
const char brf_dword_800E12EC[] = {'b', 'r', '_', 's'};
const char brf_dword_800E12F0[] = {'0', '5', 0x0, 0x0};
const char brf_dword_800E12F4[] = {'b', 'r', '_', 's'};
const char brf_dword_800E12F8[] = {'0', '6', 0x0, 0x0};
const char brf_dword_800E12FC[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1300[] = {'0', '7', 0x0, 0x0};
const char brf_dword_800E1304[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1308[] = {'0', '8', 0x0, 0x0};
const char brf_dword_800E130C[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1310[] = {'0', '9', 0x0, 0x0};
const char brf_dword_800E1314[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1318[] = {'1', '0', 0x0, 0x0};
const char brf_dword_800E131C[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1320[] = {'1', '1', 0x0, 0x0};
const char brf_dword_800E1324[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1328[] = {'1', '2', 0x0, 0x0};
const char brf_dword_800E132C[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1330[] = {'1', '3', 0x0, 0x0};
const char brf_dword_800E1334[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1338[] = {'1', '4', 0x0, 0x0};
const char brf_dword_800E133C[] = {'b', 'r', '_', 's'};
const char brf_dword_800E1340[] = {'1', '5', 0x0, 0x0};
const char brf_dword_800E1344[] = {'b', 'r', '_', 'l'};
const char brf_dword_800E1348[] = {'i', 'n', 'e', '1'};
const char brf_dword_800E134C[] = {0x0, 0x0, 0x0, 0x0};
const char brf_dword_800E1350[] = {'b', 'r', '_', 'l'};
const char brf_dword_800E1354[] = {'i', 'n', 'e', '2'};
const char brf_dword_800E1358[] = {0x0, 0x0, 0x0, 0x0};
const char brf_dword_800E135C[] = {'b', 'r', '_', 'b'};
const char brf_dword_800E1360[] = {'a', 'c', 'k', '_'};
const char brf_dword_800E1364[] = {'r', 'd', 0x0, 0x0};
const char brf_dword_800E1368[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E136C[] = {'l', 'u', 0x0, 0x0};
const char brf_dword_800E1370[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E1374[] = {'r', 'u', 0x0, 0x0};
const char brf_dword_800E1378[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E137C[] = {'l', 'd', 0x0, 0x0};
const char brf_dword_800E1380[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E1384[] = {'r', 'd', 0x0, 0x0};
const char brf_dword_800E1388[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E138C[] = {'u', 0x0, 0x0, 0x0};
const char brf_dword_800E1390[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E1394[] = {'d', 0x0, 0x0, 0x0};
const char brf_dword_800E1398[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E139C[] = {'l', 0x0, 0x0, 0x0};
const char brf_dword_800E13A0[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E13A4[] = {'r', 0x0, 0x0, 0x0};
const char brf_dword_800E13A8[] = {'c', 'u', 'r', '_'};
const char brf_dword_800E13AC[] = {'c', 0x0, 0x0, 0x0};

void brf_800C95B4(Work *work)
{
    POLY_FT4 *src;
    POLY_FT4 *dst;
    int       i;

    src = work->field_780;
    dst = work->field_20->packs[GV_Clock];
    for (i = 0; i < 44; i++)
    {
        *dst = *src++;
        *(short *)dst = work->field_2C[i] << 8;
        dst++;
    }

    src = work->field_E60;
    dst = work->field_24->packs[GV_Clock];
    for (i = 0; i < 9; i++)
    {
        *dst = *src++;
        *(short *)dst = work->field_58[i] << 8;
        dst++;
    }
}

void brf_800C829C(Work *work);

void brf_800C96DC(Work *work) // Act
{
    if (GV_PauseLevel != GV_PAUSE_READERROR)
    {
        brf_800C829C(work);
        brf_800C95B4(work);
        work->field_D0++;
    }
}

extern const char brf_dword_800E1274[];

void brf_800C972C(Work *work) // Die
{
    GM_FreePrim(work->field_20);
    GM_FreePrim(work->field_24);
    GV_InitResidentMemory();
    GV_InitCacheSystem();
    DG_ClearResidentTexture();
    GM_SetArea(GV_StrCode(brf_dword_800E1274), (char *)brf_dword_800E1274);
    GM_LoadRequest = 1;
}

void brf_800C97CC(int prim, POLY_FT4 *poly, int xl, int yt, int xr, int yb, int abe)
{
    setPolyFT4(poly);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setXY4(poly, xl, yt, xr, yt, xl, yb, xr, yb);
    SetSemiTrans(poly, abe);
}
void brf_800C983C(int prim, int tex_id, POLY_FT4 *poly, int xl, int yt, int xr, int yb, int abe, int orient)
{
    DG_TEX *tex;

    brf_800C97CC(prim, poly, xl, yt, xr, yb, abe);
    tex = DG_GetTexture(tex_id);

    if (orient == 0)
    {
        int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + w + 1;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + h + 1;
        poly->u3 = u + w + 1;
        poly->v3 = v + h + 1;
    }
    else if (orient == 1)
    {
        int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + w + 1;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + h;
        poly->u3 = u + w + 1;
        poly->v3 = v + h;
    }
    else if (orient == 2)
    {
        int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + w;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + h + 1;
        poly->u3 = u + w;
        poly->v3 = v + h + 1;
    }
    else if (orient == 3)
    {
        int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + w;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + h;
        poly->u3 = u + w;
        poly->v3 = v + h;
    }
    else
    {
        return;
    }

    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

int brf_800C99C0(Work *work, int where)
{
    int i;
    POLY_FT4 *poly;

    GM_CurrentMap = where;
    work->pad = &GV_PadData[2];
    work->field_E0 = where;
    if (GCL_GetOption('v'))
    {
        for (i = 0; i < 19; i++)
        {
            work->field_730[i] = GCL_StrToInt(GCL_NextStr());
        }
    }
    if (GCL_GetOption('l'))
    {
        work->field_78 = GCL_StrToInt(GCL_NextStr());
        work->field_D4 = work->field_78;
    }
    if (GCL_GetOption('z'))
    {
        work->field_7C = GCL_StrToInt(GCL_NextStr());
    }
    if (GCL_GetOption('f'))
    {
        for (i = 0; i < 16; i++)
        {
            work->field_80[i] = GCL_StrToInt(GCL_NextStr());
        }
    }
    if (GCL_GetOption('g'))
    {
        work->field_FCC = GCL_StrToInt(GCL_NextStr());
    }
    if (GCL_GetOption('h'))
    {
        work->field_FD0 = GCL_StrToInt(GCL_NextStr());
    }
    if (GCL_GetOption('e'))
    {
        work->field_FC8 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->field_FC8 = -1;
    }
    work->field_20 = GM_MakePrim(0x812, 44, 0, 0);
    work->field_24 = GM_MakePrim(0x812, 9, 0, 0);
    poly = work->field_780;
    i = 0;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E127C), poly, 0, 0, 0, 0, 0, 0);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1288), poly, 0, 0, 0, 0, 0, 0);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1294), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 70, 80, 75);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1294), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 70, 80, 75);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E129C), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 70, 80, 75);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12A4), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12AC), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12B4), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12BC), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12C4), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12CC), poly, 46, 0, 130, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12D4), poly, 26, -47, 86, -34, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12DC), poly, 46, 0, 118, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12E4), poly, 26, -27, 114, -14, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12EC), poly, 46, 0, 82, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12F4), poly, 26, -7, 86, 6, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E12FC), poly, 26, -67, 54, -54, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1304), poly, 26, -47, 62, -34, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E130C), poly, 26, -7, 122, 6, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1314), poly, 46, 0, 110, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E131C), poly, 26, -27, 122, -14, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1324), poly, 26, 13, 114, 26, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E132C), poly, 46, 0, 134, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1334), poly, 26, 33, 130, 46, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E133C), poly, 46, 0, 146, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 0, 0, 0, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 0, 0, 0, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 0, 0, 0, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 0, 0, 0, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1344), poly, 0, 0, 0, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1350), poly, 0, 0, 0, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->field_2C[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E135C), poly, 0, 0, 0, 0, 0, 0);
    poly++;
    work->field_2C[i] = 0;
    i++;
    poly = work->field_E60;
    i = 0;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1368), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->field_58[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1370), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->field_58[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1378), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->field_58[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1380), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->field_58[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1388), poly, 0, 0, 0, 0, 1, 2);
    poly++;
    work->field_58[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1390), poly, 0, 0, 0, 0, 1, 2);
    poly++;
    work->field_58[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E1398), poly, 0, 0, 0, 0, 1, 1);
    poly++;
    work->field_58[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E13A0), poly, 0, 0, 0, 0, 1, 1);
    poly++;
    work->field_58[i] = 0;
    i++;
    brf_800C983C((int)work, GV_StrCode(brf_dword_800E13A8), poly, 0, 0, 0, 0, 1, 3);
    poly++;
    work->field_58[i] = 0;
    i++;
    work->field_64 = i;
    work->field_68 = 11;
    work->field_6C = 16;
    work->field_CC = 0;
    if (work->field_78)
    {
        work->field_70 = 25;
        brf_800C6634(work);
    }
    else
    {
        work->field_70 = 0;
    }
    work->field_74 = 5;
    work->field_D0 = 0;
    work->field_FE4 = 0;
    brf_800C6620(work);
    brf_800C5F74(work);
    GM_SetSound(0xFF000007, 0);
    return 0;
}
int brf_800C99C0(Work *work, int where); // GetResources

void *NewBriefingSelect(int name, int where)
{
    Work *work;

    GM_GameStatus |= (STATE_MENU_OFF | STATE_LIFEBAR_OFF | STATE_PAUSE_OFF | STATE_RADIO_OFF);

    work = GV_NewActor(GV_ACTOR_MANAGER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, brf_800C96DC, brf_800C972C, "b_select.c");
        if (brf_800C99C0(work, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}
