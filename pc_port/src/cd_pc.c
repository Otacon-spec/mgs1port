/*
 * cd_pc.c - CD-ROM drive emulation for the game's libcd usage.
 *
 * MGS drives the drive at the libcd level (libfs/cdbios.c): CdlReadN streams
 * sectors and the "data ready" interrupt callback pulls each one with
 * CdGetSector. PsyCross' libcd models CdRead/CdReadSync instead, so the game's
 * libcd calls are routed here (see pc_prelude.h) and sectors are delivered
 * from the vsync pump, a few per tick, straight from the disc image.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "mgs_log.h"
#include "mgs_pc.h"

#define SECTOR_RAW 2352
#define CdlNop      0x01
#define CdlSetloc   0x02
#define CdlPlay     0x03
#define CdlStop     0x08
#define CdlPause    0x09
#define CdlSetmode  0x0E
#define CdlSeekL    0x15
#define CdlSeekP    0x16
#define CdlReadN    0x06
#define CdlReadS    0x1B
#define CdlDataReady 1
#define CdlComplete  2
#define CdlModeSize1 0x20

typedef void (*CdlCB)(unsigned char, unsigned char *);

static FILE    *s_disc;
static FILE    *s_other;      /* the other disc of the set, if its image is there */
static int      s_mode;
static int      s_pos;        /* LBA of the next sector (image relative) */
static int      s_reading;
static CdlCB    s_ready_cb;
static CdlCB    s_sync_cb;
static uint8_t  s_sector[SECTOR_RAW];
static int      s_get_off;    /* read cursor inside s_sector for CdGetSector */
static uint8_t  s_result[8];

/* Sectors handed to the game per vsync tick (real drive at 2x: ~2.5). */
#define SECTORS_PER_TICK 8

static int bcd(int v) { return (v >> 4) * 10 + (v & 15); }

int mgs_cd_open(const char *path)
{
    s_disc = fopen(path, "rb");
    if (!s_disc)
    {
        MGS_WARN("cannot open disc image %s", path);
        return 0;
    }
    return 1;
}

/* The second disc image is optional. */
void mgs_cd_open_other(const char *path)
{
    s_other = fopen(path, "rb");
    if (s_other)
    {
        MGS_LOG("other disc image: %s", path);
    }
}

/*
 * Disc change. The screens that ask for the other disc poll the drive status
 * (CdlNop, used nowhere else) waiting for the lid to open and close again.
 * After a second of that, play it out with the other image: lid open for a
 * moment, discs exchanged, lid closed. The game then checks the disc itself
 * and, if it is still not the one it wants, starts polling again.
 */
static int s_nop_polls;

static int disc_change_poll(void)
{
    FILE *t;

    if (!s_other)
    {
        return 0;
    }
    s_nop_polls++;
    if (s_nop_polls == 60)
    {
        t = s_disc;
        s_disc = s_other;
        s_other = t;
        printf("[MGS] disc changed\n");
    }
    if (s_nop_polls > 120)
    {
        s_nop_polls = 121; /* closed until the game goes off to check the disc */
    }
    return s_nop_polls >= 60 && s_nop_polls <= 120; /* lid open */
}

int mgs_CdInit(void)
{
    s_reading = 0;
    s_ready_cb = s_sync_cb = NULL;
    return s_disc != NULL;
}

int mgs_CdReset(int mode)
{
    (void)mode;
    s_reading = 0;
    return 1;
}

void mgs_CdFlush(void)
{
}

CdlCB mgs_CdReadyCallback(CdlCB func)
{
    CdlCB old = s_ready_cb;
    s_ready_cb = func;
    return old;
}

CdlCB mgs_CdSyncCallback(CdlCB func)
{
    CdlCB old = s_sync_cb;
    s_sync_cb = func;
    return old;
}

static void set_loc(const unsigned char *p)
{
    int frames = (bcd(p[0]) * 60 + bcd(p[1])) * 75 + bcd(p[2]);
    s_pos = frames - 150;
}

int mgs_CdControl(unsigned char com, unsigned char *param, unsigned char *result)
{
    switch (com)
    {
    case CdlSetloc:
    case CdlSeekL:
    case CdlSeekP:
        if (param) set_loc(param);
        break;
    case CdlReadN:
    case CdlReadS:
        if (param) set_loc(param);
        s_reading = 1;
        break;
    case CdlPause:
    case CdlStop:
        s_reading = 0;
        break;
    case CdlSetmode:
        if (param) s_mode = param[0];
        break;
    default:
        break;
    }
    if (result)
    {
        memset(result, 0, 8);
        result[0] = 0x02; /* status: motor on */
    }
    if (com == CdlNop)
    {
        if (disc_change_poll() && result)
        {
            result[0] |= 0x10; /* CdlStatShellOpen */
        }
    }
    else if (com == CdlReadN || com == CdlReadS)
    {
        s_nop_polls = 0;
    }
    return 1;
}

int mgs_CdControlB(unsigned char com, unsigned char *param, unsigned char *result)
{
    return mgs_CdControl(com, param, result);
}

/* Copy `words` 32-bit words of the current sector to madr. */
int mgs_CdGetSector(void *madr, int words)
{
    int bytes = words * 4;
    if (s_get_off + bytes > SECTOR_RAW)
    {
        bytes = SECTOR_RAW - s_get_off;
    }
    if (bytes > 0)
    {
        memcpy(madr, s_sector + s_get_off, bytes);
        s_get_off += bytes;
    }
    return 1;
}

/* For src/fmv_pc.c: where the drive head is, and a raw 2352-byte sector. */
int mgs_cd_pos(void)
{
    return s_pos;
}

int mgs_cd_read_raw(int lba, unsigned char *buf)
{
    return s_disc && fseek(s_disc, (long)lba * SECTOR_RAW, SEEK_SET) == 0 &&
           fread(buf, 1, SECTOR_RAW, s_disc) == SECTOR_RAW;
}

/* Called once per emulated vblank (mts_pc.c). */
void mgs_cd_on_vblank(void)
{
    int n;
    for (n = 0; n < SECTORS_PER_TICK && s_reading && s_ready_cb; n++)
    {
        if (!s_disc || fseek(s_disc, (long)s_pos * SECTOR_RAW, SEEK_SET) != 0 ||
            fread(s_sector, 1, SECTOR_RAW, s_disc) != SECTOR_RAW)
        {
            memset(s_sector, 0, sizeof(s_sector));
        }
        s_pos++;
        /* Size1 mode delivers from the header (offset 12), else the data. */
        s_get_off = (s_mode & CdlModeSize1) ? 12 : 24;
        memset(s_result, 0, sizeof(s_result));
        s_result[0] = 0x22; /* reading + motor on */
        s_ready_cb(CdlDataReady, s_result);
    }
}
