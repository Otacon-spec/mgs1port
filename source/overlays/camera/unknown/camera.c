// Note that there are two "camera.c" actors,
// this is probably not the enemy/camera.c actor.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>

#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "libfs/libfs.h"
#include "menu/menuman.h"
#include "menu/radio.h"
#include "memcard/memcard.h"
#include "game/game.h"
#include "linkvar.h"
#include "mts/mts.h"
#include "mts/taskid.h"
#include "sound/g_sound.h"

typedef struct _Work
{
    GV_ACT   actor;
    int      f20;
    GV_PAD  *pad;
    int      f28;
    int      f2C;
    DG_PRIM *prim1, *prim2, *prim3;
    POLY_FT4 polys_lr[4];
    POLY_FT4 polys[9];
    POLY_FT4 polys2[26];
    int      field_654[4];
    GV_ACT  *field_664[9];
    GV_ACT  *field_688[26];
    char     padding3[0x10];
    union {
        MenuWork field_700;
        struct
        {
            char  scratch_pad[0x20];
            void *f720;
            char  padding4[0x1FC];
        } scratch;
    } u700;
    void    *field_920;
    u_long  *field_924_mOrderingTable;
    int      field_928;
    void    *field_92C[2];
    char     padding5[0x4000];
    int      field_4934;
    int      field_4938;
    int      field_493C;
    int      field_4940;
    int      field_4944;
    int      field_4948;
    char     field_494C[20];
    int      field_4960;
    int      field_4964;
    int      field_4968;
    int      field_496C;
    int      field_4970;
    int      field_4974;
    int      field_4978;
    int      field_497C;
    int      field_4980;
    int      field_4984;
    int      field_4988;
    int      field_498C;
    int      field_4990;
    char     field_4994[20];
    int      field_49A8[4];
    int      field_49B8;
    int      field_49BC;
    int      field_49C0;
    int      field_49C4;
    int      field_49C8;
    MEM_CARD *field_49CC;
    int      field_49D0;
    char     field_49D4[12];
    int      f49E0;
    char    *f49E4;
} Work;

#define EXEC_LEVEL GV_ACTOR_MANAGER

extern RadioFileModeStru_800ABB7C *camera_dword_800D075C;
extern RECT                        camera_dword_800C389C;
extern char                       *camera_dword_800D0760;
extern char                       *MGS_MemoryCardName; /* in main.c */
extern DATA_INFO                  *camera_dword_800D072C;
extern int                         camera_dword_800C342C;
extern int                         camera_dword_800C3434;
extern int                         camera_dword_800D0764;
extern DATA_INFO                   camera_dword_800C38E0;
extern SPRT                        camera_sprt_800D0780;
extern int                         camera_dword_800D0728;

extern char camera_dword_800C37F8[];
extern int camera_dword_800D0728;
extern void* camera_dword_800D0730;
extern int camera_dword_800D0738;
extern int camera_dword_800D073C;

extern const char camera_aNomemoryforobj_800CFF80[]; // = "NO MEMORY FOR OBJ\n";
extern const char camera_aCloseinfo_800CFFE0[];
extern const char camera_aNomemoryforinfo_800CFFEC[];
extern const char camera_aAllocinfox_800D0000[];
extern const char camera_dword_800CFFC8[];
extern const char camera_aFiles_800D0010[];
extern const char camera_aThisissinreiphoto_800CFB40[];
extern const char camera_aSinreinod_800CFB58[];
extern const char camera_aResultx_800CFF48[];
extern const char camera_aRequestx_800CFF3C[];
extern const char camera_aNomemoryforstack_800CFF54[];
extern const char camera_a_800D0144[];
extern const char camera_aPhotod_800D0138[];

void camera_800C3ED8(Work *);
void camera_800CDF18(Work *);

void camera_800C3A7C(unsigned long *runlevel, RECT *pRect)
{
    int            x, y, w, h;
    int            x2, y2;
    unsigned long *cell;

    DecDCTReset(0);

    x = pRect->x;
    y = pRect->y;
    w = pRect->w;
    h = pRect->h;

    pRect->w = 16;
    pRect->h = 16;

    x2 = x + w;
    y2 = y + h;

    cell = (unsigned long *)0x80182000; // ori

    DecDCTin(runlevel, 0);

    while (pRect->x < x2)
    {
        pRect->y = y;
        while (pRect->y < y2)
        {
            DecDCTout(cell, 128);
            DecDCToutSync(0);
            LoadImage(pRect, cell);
            pRect->y += 16;
        }
        pRect->x += 16;
    }
    pRect->x = x;
    pRect->y = y;
}

extern int camera_dword_800D0700;
extern int camera_dword_800D0704;
extern char camera_dword_800D0708;
extern char camera_dword_800D0710[];
extern const char camera_aNomemoryforfilebody_800CFCF8[];
extern const char camera_aCardnodfilenames_800CFD14[];
extern const char camera_aOutx_800CFAB4[];

void camera_800C3B9C(int arg0, u_short *out)
{
    short  hdr;
    short  n;
    int    count;
    int    rest;
    int    i;
    u_char b;
    int    c;
    u_char run;
    int    level;

    n = 1;
    i = 4;
    hdr = (((u_char *)camera_dword_800D0700)[0] << 8) | ((u_char *)camera_dword_800D0700)[1];
    *out++ = hdr;
    *out++ = 0x3800;
    count = hdr * 4;
    *out++ = (((u_char *)camera_dword_800D0700)[2] << 8) | ((u_char *)camera_dword_800D0700)[3];

    while (i < count)
    {
        b = ((u_char *)camera_dword_800D0700)[i];
        if (!(b & 0x80))
        {
            if (b == 0xF)
            {
                *out++ = 0xFE00;
                i++;
                c = ((u_char *)camera_dword_800D0700)[i];
                if (c == 0xF)
                {
                    n++;
                    break;
                }
                i++;
                n += 2;
                run = c; /* required for the match */
                *out = (run << 8) | ((u_char *)camera_dword_800D0700)[i];
            }
            else
            {
                *out = (((b & 0xF) - 8) & 0x3FF) | ((b >> 4) << 10);
                n++;
            }
        }
        else
        {
            i++;
            run = (b >> 1) & 0x3F;
            rest = b & 1; /* borrowed as a temp; a fresh local breaks the match */
            level = (((u_char *)camera_dword_800D0700)[i] + (rest << 8)) - 0x100;
            *out = (run << 10) | (level & 0x3FF);
            n++;
        }
        i++;
        out++;
    }

    rest = hdr * 2 - n;
    for (i = 0; i < rest; i++)
    {
        *out++ = 0xFE00;
    }

    printf((char *)camera_aOutx_800CFAB4, out);
}
void camera_800C3D3C(Work *work)
{
    POLY_FT4 *p;
    int len = 9;
    int code = 0x2C;
    int vmax = 0xB0;
    int umax;
    short y_top = -0x5A;
    short y_bot = 0x56;

    p = &work->polys_lr[0];
    umax = 0x90;
    setlen(p, len);
    setcode(p, code);
    p->u0 = 0;    p->v0 = 0;
    p->u1 = umax; p->v1 = 0;
    p->u2 = 0;    p->v2 = vmax;
    p->u3 = umax; p->v3 = vmax;
    p->tpage = GetTPage(2, 0, 0, 0x100);
    p->r0 = work->field_4968;
    p->g0 = work->field_496C;
    p->b0 = work->field_4970;
    p->x0 = -0x90; p->y0 = y_top;
    p->x1 = 0;     p->y1 = y_top;
    p->x2 = -0x90; p->y2 = y_bot;
    p->x3 = 0;     p->y3 = y_bot;
    SetSemiTrans(p, 0);
    work->field_654[0] = 0x800;

    p = &work->polys_lr[1];
    umax = 0xA0;
    setlen(p, len);
    setcode(p, code);
    p->u0 = 0x10; p->v0 = 0;
    p->u1 = umax; p->v1 = 0;
    p->u2 = 0x10; p->v2 = vmax;
    p->u3 = umax; p->v3 = vmax;
    p->tpage = GetTPage(2, 0, 0x80, 0x100);
    p->r0 = work->field_4968;
    p->g0 = work->field_496C;
    p->b0 = work->field_4970;
    p->x0 = 0;    p->y0 = y_top;
    p->x1 = 0x90; p->y1 = y_top;
    p->x2 = 0;    p->y2 = y_bot;
    p->x3 = 0x90; p->y3 = y_bot;
    SetSemiTrans(p, 0);
    work->field_654[1] = 0x800;
}
void camera_800C3ED8(Work *work)
{
    POLY_FT4 *src;
    POLY_FT4 *dst;
    int       i;

    src = work->polys_lr;
    dst = (POLY_FT4 *)work->prim1->packs[GV_Clock];
    for (i = 0; i < 4; i++)
    {
        *dst = *src;
        *(short *)dst = (short)work->field_654[i];
        src++;
        dst++;
    }

    src = work->polys;
    dst = (POLY_FT4 *)work->prim2->packs[GV_Clock];
    for (i = 0; i < 9; i++)
    {
        *dst = *src;
        *(short *)dst = (short)(int)work->field_664[i];
        src++;
        dst++;
    }

    src = work->polys2;
    dst = (POLY_FT4 *)work->prim3->packs[GV_Clock];
    for (i = 0; i < 26; i++)
    {
        *dst = *src;
        *(short *)dst = (short)(int)work->field_688[i];
        src++;
        dst++;
    }
}
extern int camera_dword_800C3218[];
extern const char camera_aChecktextureid_800CFAC0[];
extern const char camera_aThisidisexistsoiclearthisid_800CFAD4[];
extern const char camera_aThisidisnotexist_800CFAFC[];
extern const char camera_aTextureloadimagefinish_800CFB14[];

int camera_800C408C(Work *unused, int idx)
{
    int   *base;
    int   *entry;
    int    id;
    int    sector;
    int    size;
    void  *buf;
    DG_TEX *tex;

    base   = camera_dword_800C3218;
    entry  = base + idx * 3;
    size   = entry[2];
    id     = entry[0];
    sector = entry[1];
    buf    = GV_Malloc(size);
    FS_LoadFileRequest(FS_FILEID_BRF, sector, size, buf);
    while (FS_LoadFileSync() > 0)
    {
        mts_wait_vbl(1);
    }
    printf((char *)camera_aChecktextureid_800CFAC0);
    tex = DG_GetTexture(id);
    if (tex->id != 0)
    {
        tex->id = 0;
        printf((char *)camera_aThisidisexistsoiclearthisid_800CFAD4);
    }
    else
    {
        printf((char *)camera_aThisidisnotexist_800CFAFC);
    }
    DG_LoadInitPcx(buf, id);
    printf((char *)camera_aTextureloadimagefinish_800CFB14);
    GV_Free(buf);
    return id;
}

extern const char camera_aCamexflush_800CFB30[];

void camera_800C4184(Work *work)
{
    POLY_FT4 *p;
    DG_TEX   *tex;

    p = &work->polys_lr[2];
    setPolyFT4(p);
    p->r0 = work->field_4968;
    p->g0 = work->field_496C;
    p->b0 = work->field_4970;
    p->x0 = -0x7F; p->y0 = -0x52;
    p->x1 = 0x7F;  p->y1 = -0x52;
    p->x2 = -0x7F; p->y2 = 0x4E;
    p->x3 = 0x7F;  p->y3 = 0x4E;
    tex = DG_GetTexture(camera_800C408C(work, work->field_4934 - 1));
    {
        int off_x = tex->off_x;
        int w     = tex->w;
        int off_y = tex->off_y;
        int h     = tex->h;
        int u_right  = off_x + w + 1;
        int v_bottom = off_y + h + 1;
        p->u0 = off_x;
        p->v0 = off_y;
        p->u1 = u_right;
        p->v1 = off_y;
        p->u2 = off_x;
        p->v2 = v_bottom;
        p->u3 = u_right;
        p->v3 = v_bottom;
    }
    p->tpage = tex->tpage;
    p->clut  = tex->clut;
    SetSemiTrans(p, 1);
    work->field_654[2] = 0x600;

    p = &work->polys_lr[3];
    setPolyFT4(p);
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->x0 = -0xA0; p->y0 = -0x70;
    p->x1 = 0xA0;  p->y1 = -0x70;
    p->x2 = -0xA0; p->y2 = 0x70;
    p->x3 = 0xA0;  p->y3 = 0x70;
    tex = DG_GetTexture(GV_StrCode(camera_aCamexflush_800CFB30));
    {
        int off_x = tex->off_x;
        int w     = tex->w;
        int off_y = tex->off_y;
        int h     = tex->h;
        int u_right  = off_x + w;
        int v_bottom = off_y + h;
        p->u0 = off_x;
        p->v0 = off_y;
        p->u1 = u_right;
        p->v1 = off_y;
        p->u2 = off_x;
        p->v2 = v_bottom;
        p->u3 = u_right;
        p->v3 = v_bottom;
    }
    p->tpage = tex->tpage;
    p->clut  = tex->clut;
    SetSemiTrans(p, 1);
    work->field_654[3] = 0;
}

void camera_800C4350(Work* work) {

    printf((char *)camera_aThisissinreiphoto_800CFB40);
    printf((char *)camera_aSinreinod_800CFB58, work->field_4934);

    camera_800C4184(work);
}

extern const char camera_aThisphotodataisfirst_800CFB68[];
extern const char camera_aThisphotodataischanged_800CFB84[];
extern const char camera_aPhotonamenod_800CFBA0[];
extern const char camera_aPhotonames_800CFBB4[];
extern const char camera_aPhotonod_800CFBC8[];
extern const char camera_aHeaderx_800CFBD8[];
extern const char camera_aSinreid_800CFBE8[];
extern const char camera_aRdgdbd_800CFBF8[];
extern const char camera_aPrdpgdpbd_800CFC10[];
extern const char camera_aCompresx_800CFC2C[];

void camera_800C4394(Work *work)
{
    RECT rect;
    int i;
    int header;
    int number;
    int c;
    if (((unsigned char *)camera_dword_800D0700)[13] == 0x40)
    {
        printf((char *)camera_aThisphotodataisfirst_800CFB68);
        number = ((unsigned char *)camera_dword_800D0700)[27] - 0x4F;
        work->field_49D4[0] = 'P';
        work->field_49D4[1] = 'H';
        work->field_49D4[2] = 'O';
        work->field_49D4[3] = 'T';
        work->field_49D4[4] = 'O';
        work->field_49D4[5] = ' ';
        work->field_49D4[6] = '0';
        work->field_4990 = number;
        work->field_49D4[7] = (unsigned char)work->field_4990 + '0';
        work->field_4960 = 0;
        work->field_4964 = 0;
        work->field_49D4[8] = 0;
        work->field_49D4[9] = ':';
        work->field_49D4[10] = 0;
    }
    else if (((unsigned char *)camera_dword_800D0700)[7] == 0x66)
    {
        printf((char *)camera_aThisphotodataischanged_800CFB84);
        work->field_4990 = ((unsigned char *)camera_dword_800D0700)[25] - 0x4F;
        for (i = 0; ((unsigned char *)camera_dword_800D0700)[28 + i * 2];)
        {
            c = ((unsigned char *)camera_dword_800D0700)[28 + i * 2];
            if ((unsigned char)c == 0x81)
            {
                switch (((unsigned char *)camera_dword_800D0700)[29 + i * 2])
                {
                case 0x40: work->field_494C[i] = ' '; break;
                case 0x46: work->field_494C[i] = ':'; break;
                case 0x48: work->field_494C[i] = '?'; break;
                case 0x49: work->field_494C[i] = '!'; break;
                case 0x6D: work->field_494C[i] = '['; break;
                case 0x6E: work->field_494C[i] = ']'; break;
                }
            }
            else if ((unsigned char)c == 0x82)
            {
                c = ((unsigned char *)camera_dword_800D0700)[29 + i * 2];
                work->field_494C[i] = (unsigned char)c + 0xE1;
            }
            i++;
            if (i >= 16)
            {
                i = 15;
                break;
            }
        }
        work->field_49D4[0] = 'P';
        work->field_49D4[1] = 'H';
        work->field_49D4[2] = 'O';
        work->field_49D4[3] = 'T';
        work->field_49D4[4] = 'O';
        work->field_49D4[5] = ' ';
        work->field_49D4[6] = '0';
        work->field_4960 = 0;
        work->field_4964 = i;
        c = ((unsigned char *)camera_dword_800D0700)[25];
        c = c + 0xE1;
        work->field_49D4[7] = c;
        work->field_49D4[8] = 0;
        work->field_49D4[9] = ':';
        work->field_49D4[10] = 0;
    }
    printf((char *)camera_aPhotonamenod_800CFBA0, work->field_4964);
    printf((char *)camera_aPhotonames_800CFBB4, work->field_494C);
    printf((char *)camera_aPhotonod_800CFBC8, work->field_4990);
    camera_dword_800D0700 += 256;
    header = *(int *)camera_dword_800D0700;
    camera_dword_800D0700 += 4;
    printf((char *)camera_aHeaderx_800CFBD8, header);
    work->field_4980 = (header & 0xFF00) >> 8;
    work->field_4984 = ((unsigned int)header >> 16) & 0xFF;
    work->field_4988 = (unsigned int)header >> 24;
    work->field_4980 -= 128;
    work->field_4984 -= 128;
    work->field_4988 -= 128;
    work->field_4934 = header & 0xFF;
    work->field_4968 = (work->field_4980 + 100) * 255 / 200;
    work->field_496C = (work->field_4984 + 100) * 255 / 200;
    work->field_4970 = (work->field_4988 + 100) * 255 / 200;
    printf((char *)camera_aSinreid_800CFBE8, work->field_4934);
    printf((char *)camera_aRdgdbd_800CFBF8, work->field_4980, work->field_4984, work->field_4988);
    printf((char *)camera_aPrdpgdpbd_800CFC10, work->field_4968, work->field_496C, work->field_4970);
    printf((char *)camera_aCompresx_800CFC2C, 0x801B1000);
    camera_800C3B9C((int)work, (u_short *)0x801B1000);
    rect.x = 0;
    rect.y = 256;
    rect.w = 288;
    rect.h = 176;
    camera_800C3A7C((unsigned long *)0x801B1000, &rect);
    camera_800C3D3C(work);
    if (work->field_4934)
    {
        camera_800C4350(work);
    }
}

const char camera_aNomemoryforfilebody_800CFCF8[] = "NO MEMORY FOR FILE BODY\n";
const char camera_aCardnodfilenames_800CFD14[] = "card_no = %d file_name = %s\n";
const char camera_dword_800CFD34[] = {0x82, '5', 0xc2, 0x9};
const char camera_dword_800CFD38[] = {0xd0, 0x6, 0x82, '>'};
const char camera_dword_800CFD3C[] = {0xc2, '#', 0x82, '('};
const char camera_dword_800CFD40[] = {0x81, 0x17, 0x81, '&'};
const char camera_dword_800CFD44[] = {0x81, 0x4, 0x81, '>'};
const char camera_dword_800CFD48[] = {0x81, 0x19, 0xd0, 0x3};
const char camera_dword_800CFD4C[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFD50[] = {0x82, 'A', 0x82, 'B'};
const char camera_dword_800CFD54[] = {0x82, 'J', 0xd0, 0x6};
const char camera_dword_800CFD58[] = {0x82, 0xb, 0xd0, 0x6};
const char camera_dword_800CFD5C[] = {0x82, ')', 0x81, 'R'};
const char camera_dword_800CFD60[] = {0x82, '!', 0xc2, 0x7};
const char camera_dword_800CFD64[] = {0xc2, '#', 0x82, 0xf};
const char camera_dword_800CFD68[] = {0x81, 0x17, 0x81, '&'};
const char camera_dword_800CFD6C[] = {0x81, 0x4, 0x81, '>'};
const char camera_dword_800CFD70[] = {0x81, 0x19, 0xd0, 0x3};
const char camera_dword_800CFD74[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFD78[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFD7C[] = {0x82, '6', 0x90, 0xcd};
const char camera_dword_800CFD80[] = {0x81, '\'', 0x81, 0x19};
const char camera_dword_800CFD84[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFD88[] = {0x82, 'A', 0x82, 'B'};
const char camera_dword_800CFD8C[] = {0x82, 'J', 0xd0, 0x6};
const char camera_dword_800CFD90[] = {0x82, 0xb, 0xd0, 0x6};
const char camera_dword_800CFD94[] = {0x82, ')', 0x81, 0xc};
const char camera_dword_800CFD98[] = {0x81, 0x15, 0x81, 0x15};
const char camera_dword_800CFD9C[] = {0x81, 'L', 0x81, '&'};
const char camera_dword_800CFDA0[] = {0x81, 0x4, 0x81, '>'};
const char camera_dword_800CFDA4[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFDA8[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFDAC[] = {0x82, '5', 0xc2, 0x9};
const char camera_dword_800CFDB0[] = {0xd0, 0x6, 0x82, '>'};
const char camera_dword_800CFDB4[] = {0xc2, '#', 0x82, '('};
const char camera_dword_800CFDB8[] = {0x81, '+', 0x91, 0x9};
const char camera_dword_800CFDBC[] = {0x91, '\n', 0x81, 0x17};
const char camera_dword_800CFDC0[] = {0x81, '>', 0x81, 0x17};
const char camera_dword_800CFDC4[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFDC8[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFDCC[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFDD0[] = {0x82, '6', 0x81, 0x17};
const char camera_dword_800CFDD4[] = {0x81, '>', 0x81, 0x17};
const char camera_dword_800CFDD8[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFDDC[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFDE0[] = {0x82, 'A', 0x82, 'B'};
const char camera_dword_800CFDE4[] = {0x82, 'J', 0xd0, 0x6};
const char camera_dword_800CFDE8[] = {0x82, 0xb, 0xd0, 0x6};
const char camera_dword_800CFDEC[] = {0x82, ')', 0x81, 0xc};
const char camera_dword_800CFDF0[] = {0x91, 0x10, 0x91, 0x11};
const char camera_dword_800CFDF4[] = {0x90, 'd', 0x81, 0x15};
const char camera_dword_800CFDF8[] = {0x81, 'L', 0x81, '&'};
const char camera_dword_800CFDFC[] = {0x81, 0x4, 0x81, '>'};
const char camera_dword_800CFE00[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFE04[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE08[] = {0x90, 0x92, 0x81, 0xd};
const char camera_dword_800CFE0C[] = {0x82, '6', 0x82, 'M'};
const char camera_dword_800CFE10[] = {0xc2, '#', 0x82, 0xf};
const char camera_dword_800CFE14[] = {0x81, 0xc, 0x81, 0x1f};
const char camera_dword_800CFE18[] = {0x81, 'J', 0x81, '>'};
const char camera_dword_800CFE1C[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFE20[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE24[] = {0x82, 0x8, 0x82, 'I'};
const char camera_dword_800CFE28[] = {0xd0, 0x6, 0x81, 0xc};
const char camera_dword_800CFE2C[] = {0x90, '~', 0x90, 0xca};
const char camera_dword_800CFE30[] = {0x81, 0x17, 0x81, '>'};
const char camera_dword_800CFE34[] = {0x81, 0x17, 0x81, 0x1f};
const char camera_dword_800CFE38[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE3C[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFE40[] = {0x82, '6', 0x81, '\''};
const char camera_dword_800CFE44[] = {0x81, 0xd, 0x81, '>'};
const char camera_dword_800CFE48[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFE4C[] = {0x81, '\'', 0x81, 0x17};
const char camera_dword_800CFE50[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFE54[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFE58[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFE5C[] = {0x82, '6', 0x81, 0xc};
const char camera_dword_800CFE60[] = {0x91, 0x7, 0x91, 0x8};
const char camera_dword_800CFE64[] = {0x81, 0x17, 0x81, '>'};
const char camera_dword_800CFE68[] = {0x81, 0x17, 0x81, 0x1f};
const char camera_dword_800CFE6C[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE70[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFE74[] = {0x82, 'M', 0xd0, 0x6};
const char camera_dword_800CFE78[] = {0x82, ')', 0x90, 0xcd};
const char camera_dword_800CFE7C[] = {0x81, '\'', 0x81, 0x19};
const char camera_dword_800CFE80[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE84[] = {0x82, 'M', 0xd0, 0x6};
const char camera_dword_800CFE88[] = {0x82, ')', 0x81, 0x17};
const char camera_dword_800CFE8C[] = {0x81, '>', 0x81, 0x17};
const char camera_dword_800CFE90[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFE94[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFE98[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFE9C[] = {0x82, '6', 0x82, '5'};
const char camera_dword_800CFEA0[] = {0xc2, 0x1, 0x82, 0x4};
const char camera_dword_800CFEA4[] = {0x82, 'K', 0x81, 0xc};
const char camera_dword_800CFEA8[] = {0x81, 0x2, 0x81, 'J'};
const char camera_dword_800CFEAC[] = {0x81, '>', 0x81, 0x1b};
const char camera_dword_800CFEB0[] = {0x81, 'S', 0xd0, 0x3};
const char camera_dword_800CFEB4[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFEB8[] = {0x82, 'M', 0xd0, 0x6};
const char camera_dword_800CFEBC[] = {0x82, ')', 0x81, '\''};
const char camera_dword_800CFEC0[] = {0x81, 0xd, 0x81, '>'};
const char camera_dword_800CFEC4[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFEC8[] = {0x81, '\'', 0x81, 0x17};
const char camera_dword_800CFECC[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFED0[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFED4[] = {0x82, 'M', 0xd0, 0x6};
const char camera_dword_800CFED8[] = {0x82, ')', 0x81, 0xc};
const char camera_dword_800CFEDC[] = {0x91, 0x7, 0x91, 0x8};
const char camera_dword_800CFEE0[] = {0x81, 0x17, 0x81, '>'};
const char camera_dword_800CFEE4[] = {0x81, 0x17, 0x81, 0x1f};
const char camera_dword_800CFEE8[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFEEC[] = {0x82, '5', 0xc2, 0x9};
const char camera_dword_800CFEF0[] = {0xd0, 0x6, 0x82, '>'};
const char camera_dword_800CFEF4[] = {0xc2, '#', 0x82, '('};
const char camera_dword_800CFEF8[] = {0x81, 0x17, 0x81, '>'};
const char camera_dword_800CFEFC[] = {0x81, 0x19, 0x81, 0xb};
const char camera_dword_800CFF00[] = {0xc0, '?', 0x0, 0x0};
const char camera_dword_800CFF04[] = {0x91, 0xb, 0x90, '\''};
const char camera_dword_800CFF08[] = {0x81, 0xd, 0x81, 0x17};
const char camera_dword_800CFF0C[] = {0x81, '&', 0x81, 'H'};
const char camera_dword_800CFF10[] = {0x81, 'M', 0x81, 0x17};
const char camera_dword_800CFF14[] = {0x81, 0x4, 0x81, '\''};
const char camera_dword_800CFF18[] = {0x81, 0x19, 0x81, 0xb};
const char camera_dword_800CFF1C[] = {0xc0, '?', 0x0, 0x0};
const char camera_aFormatok_800CFF20[] = "FORMAT OK?";
const char camera_aOverwriteok_800CFF2C[] = "OVERWRITE OK?";
const char camera_aRequestx_800CFF3C[] = "REQUEST %X\n";
const char camera_aResultx_800CFF48[] = "RESULT %X\n";
const char camera_aNomemoryforstack_800CFF54[] = "NO MEMORY FOR STACK\n";
const char camera_aError_800CFF6C[] = "ERROR";
const char camera_aComplete_800CFF74[] = "COMPLETE";
const char camera_aNomemoryforobj_800CFF80[] = "NO MEMORY FOR OBJ\n";
const char camera_aDiscd_800CFF94[] = "DISC %d";
const char camera_aTime_800CFF9C[] = "TIME";
const char camera_aNewfileneeddblocks_800CFFA4[] = "NEW FILE [ NEED %d BLOCK%s ]";
const char camera_aS_800CFFC4[] = "S";
const char camera_dword_800CFFC8[] = {0x0, 0x0, 0x0, 0x0};
const char camera_aFreedblocks_800CFFCC[] = "FREE: %d BLOCK%s";
const char camera_aCloseinfo_800CFFE0[] = "close info\n";
const char camera_aNomemoryforinfo_800CFFEC[] = "NO MEMORY FOR INFO\n";
const char camera_aAllocinfox_800D0000[] = "alloc info %X\n";
const char camera_aFiles_800D0010[] = "FILE %s\n";
const char camera_aMemorycard_800D001C[] = "MEMORY CARD 2";
const char camera_aMemorycard_800D002C[] = "MEMORY CARD 1";
const char camera_aNocard_800D003C[] = "NO CARD";
const char camera_aSaving_800D0044[] = "SAVING...";
const char camera_aNospace_800D0050[] = "NO SPACE";
const char camera_aPhotodata_800D005C[] = "PHOTO DATA";
const char camera_aLoading_800D0068[] = "LOADING...";
const char camera_aNofile_800D0074[] = "NO FILE";
const char camera_aSelectmemorycard_800D007C[] = "SELECT MEMORY CARD";
const char camera_aNo_800D0090[] = "NO";
const char camera_aYes_800D0094[] = "YES";
const char camera_aPresstoexit_800D0098[] = "PRESS * TO EXIT";
const char camera_aResd_800D00A8[] = "Res %d\n";
const char camera_aPresstoselectmemorycard_800D00B0[] = "PRESS * TO SELECT MEMORY CARD";
const char camera_aEndsavemode_800D00D0[] = "END SAVE MODE\n";
const char camera_aEndstated_800D00E0[] = "END STATE %d\n";





extern int camera_dword_800C3438[6][40];

int camera_800C4790(struct MEM_CARD *pMemcard)
{
    short hours, minutes;
    int file;
    char *buffer, *buffer_copy;
    int size;
    int success;
    int retries;
    int flags1, flags2;
    int i, idx;

    GM_PadResetDisable = TRUE;

    size = camera_dword_800D072C->blocks_count * MC_BLOCK_SIZE;
    buffer = GV_AllocMemory(GV_NORMAL_MEMORY, size);
    if (!buffer)
    {
        printf((char *)camera_aNomemoryforfilebody_800CFCF8);
    }

    GV_ZeroMemory(buffer, size);

    buffer[0] = 'S';
    buffer[1] = 'C';
    buffer[2] = 0x11;   // static icon
    buffer[3] = camera_dword_800D072C->blocks_count;

    idx = camera_dword_800D072C->field_0[1];
    buffer_copy = buffer;

    if (idx == 0)
    {
        flags2 = GM_BonusItemsFlag;
        idx = flags2;

        if (flags2 >= 4)
        {
        idx = 3;
        if (flags2 == 6)
        {
            idx = 0;
        }
        }

        flags2 |= (GM_CurrentDiskFlag - 1) * 8;
    }
    else
    {
        flags2 = idx;
    }

    // 96: start position (offset) of CLUT.
    // 160 = 32 + 128 = CLUT + icon
    // The save data title, which comes before the CLUT, is set few lines below.
    memcpy(buffer_copy + 96, camera_dword_800C3438[idx], 160);

    hours = GM_TotalHours;
    minutes = GM_TotalSeconds / 60;
    // 4: start position (offset) of save data title.
    camera_dword_800D072C->make_title(buffer_copy + 4, pMemcard, hours, minutes);
    strcpy(camera_dword_800C37F8, MGS_MemoryCardName);

    // 12: start position (offset) of the public part of the memory card file name.
    camera_dword_800C37F8[12] = camera_dword_800D072C->field_0[0];
    camera_dword_800C37F8[13] = (hours / 10) + '0';
    camera_dword_800C37F8[14] = (hours % 10) + '0';

    camera_dword_800C37F8[15] = (minutes / 10) + '0';
    camera_dword_800C37F8[16] = (minutes % 10) + '0';
    camera_dword_800C37F8[17] = flags2 + '@';
    camera_dword_800C37F8[18] = camera_dword_800D072C->field_2 + '@';

    for (i = 0; i < 16; i++)
    {
        flags1 = 0;
        camera_dword_800C37F8[19] = 'A' + i;
        for (file = 0; file < pMemcard->file_count; file++)
        {
            if (!strcmp(pMemcard->files[file].name, camera_dword_800C37F8))
            {
                flags1 = 1;
            }
        }

        if (!flags1)
        {
            break;
        }
    }

    // 256: start position (offset) of game data (as there is only one icon).
    camera_dword_800D072C->make_game_data(buffer_copy + 256);

    // Now try to physically write to the memory card.
    success = 0;
    for (retries = 4; retries > 0; retries--)
    {
        memcard_write(pMemcard->card_idx, camera_dword_800C37F8, 0, buffer, size);
        while (memcard_get_status() > 0)
        {
            mts_wait_vbl(2);
        }

        if (memcard_get_status() == 0)
        {
            // Mark successful write and stop retrying.
            success = 1;
            break;
        }
    }

    GV_FreeMemory(GV_NORMAL_MEMORY, buffer);
    GM_PadResetDisable = FALSE;
    return success;
}

int camera_800C4BAC(MEM_CARD *card, int index) {

    char         *buffer;
    int           result;
    int           retries;
    int           i;

    GM_PadResetDisable = 1;
    buffer = GV_AllocMemory(2, 0x4000);

    if (!buffer) {
        printf((char *)camera_aNomemoryforfilebody_800CFCF8);
    }

    result = 0;
    retries = 4;

    camera_dword_800D0700 = (int)buffer;
    camera_dword_800D0704 = (int)buffer;

    for (; retries > 0; retries--) {
        memcard_read(card->card_idx, card->files[index].name, 0, buffer, 0x4000);

        while (memcard_get_status() > 0) {
            mts_wait_vbl(2);
        }

        if (memcard_get_status() == 0) {
            *(char *)&camera_dword_800D0708 = card->card_idx;
            for (i = 0; i < 24; i++) {
                /* per-iteration scope for p710 is required for the match */
                char *p710 = (char *)&camera_dword_800D0710;
                p710[i] = card->files[index].name[i];
            }
            printf((char *)camera_aCardnodfilenames_800CFD14, *(unsigned char *)&camera_dword_800D0708, (char *)&camera_dword_800D0710);
            result = 1;
            break;
        }
    }

    GM_PadResetDisable = 0;
    return result;
}

int camera_800C4D20(int arg0) {

    camera_dword_800D0738 = arg0;
    printf(camera_aRequestx_800CFF3C, arg0);

    mts_slp_tsk();
    printf(camera_aResultx_800CFF48, camera_dword_800D073C);

    return camera_dword_800D073C;
}

extern int       camera_dword_800D0734;
extern int       camera_dword_800C3880;
extern int       camera_dword_800C3884;
extern int       camera_dword_800C3430;
extern int       camera_dword_800D0740[2];
extern MEM_CARD *camera_dword_800D0748[2];

/* Memory-card worker, sibling of init_file_mode_helper_helper_80049EDC. */
void camera_800C4D70(void)
{
    int           temp_a0;
    int           temp_a0_2;
    int           temp_s0;
    int           err;
    int           temp_v0;
    int           temp_v0_2;
    int           fidx;
    int           temp_v1;
    int           temp_v1_2;
    int           port;
    int           var_s2;
    MEM_CARD     *pMemcard;
    unsigned char one;

    mts_set_vsync_task();
reset_selection:
    camera_dword_800D0734 = 1;

loop_3:
    camera_800C4D20(0x100000A);

    temp_a0 = camera_dword_800C3880;
    var_s2 = 0;

    if (temp_a0 == -1)
    {
        camera_dword_800C3884 = 0;

        for (port = 0; port < 2; port++)
        {
            temp_v0 = memcard_check(port);
            temp_v1 = temp_v0 & 0xFF;
            camera_dword_800D0740[port] = temp_v1;

            if ((temp_v0 & 0x1000000) && camera_dword_800C3430 == port)
            {
                camera_dword_800C3430 = -1;
            }

            if (temp_v1 != 3)
            {
                var_s2 += 1;
                camera_dword_800C3884 |= 1 << port;
            }
        }

        if (var_s2 == 0)
        {
            camera_800C4D20(0x41000008);

            for (port = 0; port < 2; port++)
            {
                if ((memcard_check(port) & 0xFF) != 3)
                {
                    goto reset_selection;
                }
            }

            camera_dword_800D0734 = 2;
            camera_dword_800C3430 = -1;
            goto block_73;
        }

        camera_dword_800D073C = -2;
        camera_dword_800D0738 = 0x20000001;
        camera_dword_800C3884 &= ~0x80;
        one = 1;

        do
        {
            for (port = 0; port < 2; port++)
            {
                temp_a0_2 = memcard_check(port) & 0xFF;
                if (temp_a0_2 != camera_dword_800D0740[port])
                {
                    camera_dword_800D0740[port] = temp_a0_2;
                    if (temp_a0_2 == 3)
                    {
                        camera_dword_800C3884 &= ~(one << port);
                        if (camera_dword_800C3430 == port)
                        {
                            camera_dword_800C3430 = -1;
                        }
                    }
                    else if (temp_a0_2 != 0x80000000)
                    {
                        camera_dword_800C3884 |= (one << port);
                    }
                    camera_dword_800D0734 = one;
                    camera_dword_800C3884 |= 0x80;
                }
            }

            temp_v1_2 = camera_dword_800D073C;

            if (temp_v1_2 >= 0)
            {
                if ((camera_dword_800C3884 == 0) || !(camera_dword_800C3884 & (one << temp_v1_2)))
                {
                    camera_dword_800C3880 = -1;
                    camera_dword_800C3430 = -1;
                    goto reset_selection;
                }
                camera_dword_800C3880 = temp_v1_2;
                if (camera_dword_800C3430 != temp_v1_2)
                {
                    camera_dword_800C342C = -1;
                }
                camera_dword_800C3430 = temp_v1_2;
                goto check_selection;
            }

            if (temp_v1_2 == -1)
            {
                camera_800C4D20(0x80000000);
                return;
            }
        check_selection:;
        } while (camera_dword_800D073C == -2);
        goto block_40;
    }
    else
    {
        temp_v0_2 = memcard_check(temp_a0);
        if (temp_v0_2 & 0x1000000)
        {
            camera_dword_800C342C = -1;
        }
        temp_v0_2 &= 0xFF;

        camera_dword_800D0740[camera_dword_800C3880] = temp_v0_2;
        if (camera_dword_800D0740[camera_dword_800C3880] == 3)
        {
            camera_dword_800C3880 = -1;
            camera_dword_800C342C = -1;
            goto loop_3;
        }

    block_40:
        temp_s0 = camera_dword_800D0740[camera_dword_800C3880];
        if (temp_s0 != 0x80000000)
        {
            if (temp_s0 == 1)
            {
                camera_800C4D20(0x43000005);
                if (camera_dword_800D0728 == 0)
                {
                    if (camera_800C4D20(0x10000001) == 0)
                    {
                        err = memcard_check(camera_dword_800C3880) & 0xFF;
                        if (err != temp_s0)
                        {
                            camera_800C4D20(0x45000003);
                            goto loop_3;
                        }

                        camera_800C4D20(0x0100000B);

                        if (!memcard_format(camera_dword_800C3880))
                        {
                            camera_dword_800C3880 = -1;
                            camera_800C4D20(0x45000007);
                            goto block_72;
                        }

                        camera_dword_800D0740[camera_dword_800C3880] = memcard_check(camera_dword_800C3880) & 0xFF;

                        if (camera_dword_800D0740[camera_dword_800C3880] == 0)
                        {
                            camera_dword_800C3434 = err;
                            goto block_51;
                        }
                        else
                        {
                            camera_800C4D20(0x45000003);
                            goto block_72;
                        }
                    }

                    camera_dword_800D0734 = 4;
                    camera_dword_800C3880 = -1;
                    goto loop_3;
                }
                else
                {
                    camera_dword_800D0734 = 4;
                    camera_dword_800C3880 = -1;
                    goto loop_3;
                }
            }
        block_51:
            pMemcard = memcard_get_files(camera_dword_800C3880);
            camera_dword_800D0748[camera_dword_800C3880] = pMemcard;

            if (pMemcard == NULL)
            {
                camera_800C4D20(0x45000003);
                goto loop_3;
            }

        loop_52:
            fidx = camera_800C4D20(0x20000000);

            if (fidx < 0)
            {
                camera_dword_800C3880 = -1;
                goto loop_3;
            }

            if (memcard_check(camera_dword_800C3880) != 0)
            {
                camera_800C4D20(0x45000003);
                goto loop_3;
            }

            if (camera_dword_800D0728 == 0)
            {
                if (fidx < 16)
                {
                    if (camera_800C4D20(0x10000000) != 0)
                    {
                        goto loop_52;
                    }

                    if (memcard_check(camera_dword_800C3880) != 0)
                    {
                        camera_800C4D20(0x45000003);
                        goto loop_3;
                    }

                    if (memcard_delete(camera_dword_800C3880, pMemcard->files[fidx].name) == 0)
                    {
                        camera_800C4D20(0x45000003);
                        goto block_72;
                    }

                    pMemcard = memcard_get_files(camera_dword_800C3880);
                    camera_dword_800D0748[camera_dword_800C3880] = pMemcard;
                }

                if (pMemcard->free_blocks == 0)
                {
                    camera_800C4D20(0x43200004);
                    goto block_72;
                }

                camera_800C4D20(0x01000009);

                if (camera_800C4790(pMemcard) != 0)
                {
                    goto block_75;
                }
            }
            else
            {
                camera_800C4D20(0x01000009);

                if (camera_800C4BAC(pMemcard, fidx) != 0)
                {
                    goto block_69;
                }
            }
        }

        camera_800C4D20(0x45000003);
        goto block_72;

    block_69:
        camera_dword_800D0728 = 2;
    block_75:
        camera_dword_800D0734 = 0;
        camera_800C4D20(0xC1000001);
        return;

    block_72:
        camera_dword_800D0734 = 5;

    block_73:
        camera_800C4D20(0xC5000002);
    }
}

void camera_800C4D70(void);
void camera_800C5308(int arg0) {

    void* temp_v0;

    temp_v0 = GV_AllocMemory(GV_NORMAL_MEMORY, 2048);
    camera_dword_800D0730 = temp_v0;

    if (temp_v0 == NULL) {

        printf(camera_aNomemoryforstack_800CFF54);
    }

    camera_dword_800D0728 = arg0;
    mts_start_task(MTSID_MEMORY_CARD, camera_800C4D70, camera_dword_800D0730 + 2048, 2048);
}


void move_coord_800C5388(int *arr, int len)
{
    int i;

    for (i = 0; i < len; i++, arr += 2)
    {
        arr[0] += arr[1];
    }
}

// Copy of menu_radio_do_file_mode_helper2_helper_8004A4C4
void camera_800C53B8(MenuPrim *prim, RadioFileModeStruElem *pElem)
{
    RadioFileModeUnk1 *pUnk;
    TextConfig         textConfig;

    pUnk = pElem->field_C_unk1;
    if (pElem->field_0 == 1)
    {
        move_coord_800C5388(&pUnk->field_8, 2);
        pUnk->field_18 = 0x3d482e;
    }
    textConfig.xpos = pUnk->field_8 >> 16;
    textConfig.ypos = pUnk->field_10 >> 16; // pUnk->field_10 / 65536 wouldn't match
    textConfig.flags = 0x12;
    textConfig.color = pUnk->field_18 | 0x66000000;

    _menu_number_draw_string2(prim, &textConfig, (char *)pUnk->field_4); // TODO: Fix cast
}

// Copy of menu_radio_do_file_mode_helper4_helper_8004A54C
void camera_800C5440(MenuPrim *prim, RadioFileModeStruElem *pElem)
{
    LINE_F2           *pPrim;
    RadioFileModeUnk1 *pUnk;

    pUnk = pElem->field_C_unk1;
    if (pElem->field_0 == 1)
    {
        move_coord_800C5388(&pUnk->field_4, 4);
    }

    if (pUnk->field_4 != pUnk->field_14 || pUnk->field_C != pUnk->field_1C)
    {
        _NEW_PRIM(pPrim, prim);

        LSTORE(pUnk->field_24, &pPrim->r0);
        pPrim->x0 = pUnk->field_4 >> 16;
        pPrim->y0 = pUnk->field_C >> 16;
        pPrim->x1 = pUnk->field_14 >> 16;
        pPrim->y1 = pUnk->field_1C >> 16; // pUnk->field_1C / 65536 wouldn't match
        setLineF2(pPrim);
        addPrim(prim->ot, pPrim);
    }
}

// duplicate of sub_8004A648
void camera_800C553C(MenuPrim *prim, RadioFileModeStruElem *pElem)
{
    RadioFileModeUnk1 *pUnk;
    int                x, y, w, h;
    TILE              *pTile;

    pUnk = pElem->field_C_unk1;
    if (pElem->field_0 == 1)
    {
        move_coord_800C5388(&pUnk->field_4, 4);
    }
    x = (pUnk->field_4 >> 16);
    y = (pUnk->field_C >> 16);
    w = pUnk->field_14 >> 16;
    h = pUnk->field_1C >> 16;
    x -= w / 2;
    y -= h / 2;

    _NEW_PRIM(pTile, prim);

    LSTORE(0x72A452, &pTile->r0);
    setTile(pTile);
    pTile->x0 = x;
    pTile->y0 = y;
    pTile->w = w;
    pTile->h = h;
    setSemiTrans(pTile, 0);
    addPrim(prim->ot, pTile);

    radio_draw_face_frame(prim, x, y, w, h);
    radio_draw_face_frame(prim, x, y, w, h);
}

void camera_800C714C(MenuPrim *prim, SELECT_INFO *info);

// duplicate of menu_radio_do_file_mode_helper3_helper_8004A790
void camera_800C5684(MenuPrim *prim, RadioFileModeStruElem *pElem)
{
    RadioFileModeUnk1 *pUnk;

    pUnk = pElem->field_C_unk1;
    if (pElem->field_0 == 1)
    {
        move_coord_800C5388(&pUnk->field_4, 2);
    }

    *(short *)pUnk->field_14 = pUnk->field_4 >> 16; // TODO: Fix type of field_14
    *(short *)(pUnk->field_14 + 2) = pUnk->field_C >> 16; // pUnk->field_C / 65536 wouldn't match
    camera_800C714C(prim, (SELECT_INFO *)pUnk->field_14);
}

// duplicate of init_file_mode_helper2_8004A800
// but with GV_AllocMemory(GV_NORMAL_MEMORY, ...)
// instead of GV_AllocMemory(0, ...)
void camera_800C56F4()
{
    int i;

    camera_dword_800D075C =
        (RadioFileModeStru_800ABB7C *)GV_AllocMemory(GV_NORMAL_MEMORY, sizeof(RadioFileModeStru_800ABB7C));
    if (camera_dword_800D075C == NULL)
    {
        printf((char *)camera_aNomemoryforobj_800CFF80);
    }

    for (i = 0; i < 12; i++)
    {
        camera_dword_800D075C->field_0_array[i].field_0 = 0;
    }
}

void camera_800C5750(void)
{
    GV_FreeMemory(GV_NORMAL_MEMORY, camera_dword_800D075C);
}

extern const char *camera_dword_800C3888[5];

void camera_800C5778(int idx, int param_2, int param_3, int divisor, int idx2)
{
    RadioFileModeUnk2     *pUnk;
    RadioFileModeStruElem *pElem;

    pUnk = &camera_dword_800D075C->field_c0_array[idx];
    pElem = &camera_dword_800D075C->field_0_array[idx];

    pUnk->field_4 = camera_dword_800C3888[idx2];

    pElem->field_8_pFn = camera_800C53B8;
    pElem->field_C_unk1 = (RadioFileModeUnk1 *)pUnk;

    if (idx2 < 0)
    {
        pElem->field_0 = 0;
        return;
    }

    if (divisor <= 0)
    {
        pUnk->field_8 = param_2 * 65536;
        pUnk->field_10 = param_3 * 65536;
        pElem->field_0 = 2;
    }
    else
    {
        pUnk->field_C = (param_2 * 65536 - pUnk->field_8) / divisor;
        pUnk->field_14 = (param_3 * 65536 - pUnk->field_10) / divisor;
        pElem->field_0 = 1;
    }

    pUnk->field_18 = 0x748956;
    pElem->field_4 = divisor;
}

void camera_800C5898(int idx, int param_2, int param_3, int divisor, SELECT_INFO *field_14)
{
    RadioFileModeUnk1     *pUnk;
    RadioFileModeStruElem *pElem;

    pElem = &camera_dword_800D075C->field_0_array[idx];
    pUnk = &camera_dword_800D075C->field_220_unk1;

    pElem->field_8_pFn = camera_800C5684;
    pElem->field_C_unk1 = pUnk;

    if (divisor <= 0)
    {
        pUnk->field_4 = param_2 * 65536;
        pUnk->field_C = param_3 * 65536;
        pElem->field_0 = 2;
    }
    else
    {
        pUnk->field_8 = (param_2 * 65536 - pUnk->field_4) / divisor;
        pUnk->field_10 = (param_3 * 65536 - pUnk->field_C) / divisor;
        pElem->field_0 = 1;
    }

    pUnk->field_14 = (int)field_14;
    pElem->field_4 = divisor;
}

void camera_800C5440(MenuPrim *prim, RadioFileModeStruElem *pElem);

void camera_800C5970(int idx, int param_2, int param_3, int param_4, int param_5, int divisor) // duplicate of menu_radio_do_file_mode_helper4_8004AA68
{
    RadioFileModeUnk1     *pUnk;
    RadioFileModeStruElem *pElem;

    pElem = &camera_dword_800D075C->field_0_array[idx];

    // callers to this function use idx in range 5..8
    pUnk = &camera_dword_800D075C->field_130_array[idx - 5]; // TODO: really -5?

    pElem->field_8_pFn = camera_800C5440;
    pElem->field_C_unk1 = pUnk;
    if (divisor <= 0)
    {
        pUnk->field_4 = param_2 * 65536;
        pUnk->field_C = param_3 * 65536;
        pUnk->field_14 = param_4 * 65536;
        pUnk->field_1C = param_5 * 65536;
        pElem->field_0 = 2;
    }
    else
    {
        pUnk->field_8 = (param_2 * 65536 - pUnk->field_4) / divisor;
        pUnk->field_10 = (param_3 * 65536 - pUnk->field_C) / divisor;
        pUnk->field_18 = (param_4 * 65536 - pUnk->field_14) / divisor;
        pUnk->field_20 = (param_5 * 65536 - pUnk->field_1C) / divisor;
        pElem->field_0 = 1;
    }

    pUnk->field_24 = 0x3d482e;
    pElem->field_4 = divisor;
}

void camera_800C5AE8(int index)
{
    camera_dword_800D075C->field_0_array[index].field_0 = 0;
}
void camera_800C5B00(int param_1, int param_2, int param_3, int param_4, int divisor)
{
    RadioFileModeStruElem *pElem;
    RadioFileModeUnk1     *pUnk;

    pElem = &camera_dword_800D075C->field_0_array[11];
    pUnk = (RadioFileModeUnk1 *)&camera_dword_800D075C->field_220_unk1.field_18;

    pElem->field_8_pFn = camera_800C553C;
    pElem->field_C_unk1 = pUnk;

    if (divisor <= 0)
    {
        pUnk->field_4 = param_1 * 65536;
        pUnk->field_C = param_2 * 65536;
        pUnk->field_14 = param_3 * 65536;
        pUnk->field_1C = param_4 * 65536;
        pElem->field_0 = 2;
    }
    else
    {
        pUnk->field_8 = (param_1 * 65536 - pUnk->field_4) / divisor;
        pUnk->field_10 = (param_2 * 65536 - pUnk->field_C) / divisor;
        pUnk->field_18 = (param_3 * 65536 - pUnk->field_14) / divisor;
        pUnk->field_20 = (param_4 * 65536 - pUnk->field_1C) / divisor;
        pElem->field_0 = 1;
    }

    pElem->field_4 = divisor;
}

void camera_800C5C54(MenuPrim *prim) // duplicate of menu_radio_do_file_mode_helper6_8004AD40
{
    int                    i;
    RadioFileModeStruElem *pElem;

    pElem = camera_dword_800D075C->field_0_array;
    for (i = 0; i < 12; i++, pElem++)
    {
        if (pElem->field_0 != 0)
        {
            if (pElem->field_4 < 0)
            {
                pElem->field_4++;
            }
            else
            {
                pElem->field_8_pFn(prim, pElem);
                if (pElem->field_0 == 1 && --pElem->field_4 == 0)
                {
                    pElem->field_0 = 2;
                }
            }
        }
    }
}

void camera_800C5D2C(SPRT *sprt) // duplicate of menu/datasave.c: set_sprt_default
{
    LSTORE(0x80808080, &sprt->r0);
    setSprt(sprt);
    setClut(sprt, 960, 510);
}

// duplicate of init_radio_message_board_80040F74
// but with GV_AllocMemory(GV_NORMAL_MEMORY, ...)
// instead of GV_AllocMemory(0, ...)
// and with one font_set_color missing
void camera_800C5D54(MenuWork *work)
{
    KCB  local_kcb;
    KCB *allocated_kcb;

    if (work->field_214_font == NULL)
    {
        KCB *ptr_local_kcb = &local_kcb;

        GV_ZeroMemory(ptr_local_kcb, sizeof(KCB));
        ClearImage(&camera_dword_800C389C, 0, 0, 0);

        font_init_kcb(ptr_local_kcb, &camera_dword_800C389C, 960, 510);
        font_set_kcb(ptr_local_kcb, -1, -1, 0, 6, 2, 0);

        allocated_kcb = (KCB *)GV_AllocMemory(GV_NORMAL_MEMORY, font_get_buffer_size(ptr_local_kcb) + sizeof(KCB));
        font_set_buffer(ptr_local_kcb, allocated_kcb + 1);
        font_set_color(ptr_local_kcb, 0, 0x6739, 0);
        font_set_color(ptr_local_kcb, 1, 0x3bef, 0);
        font_set_color(ptr_local_kcb, 2, 0x3a4b, 0);
        // font_set_color(ptr_local_kcb, 3, 0x1094, 0);
        font_clut_update(ptr_local_kcb);

        work->field_214_font = allocated_kcb;
        memcpy(allocated_kcb, ptr_local_kcb, sizeof(KCB));

        camera_dword_800D0760 = NULL;
    }
}

// duplicate of drawCaption_8004AE3C
void drawCaption_800C5EB4(MenuWork *work, const char *caption)
{
    int  height;
    KCB *kcb;

    kcb = work->field_214_font;

    height = kcb->height;
    kcb->height = 14;
    font_clear(kcb);
    kcb->height = height;

    font_draw_string(kcb, 0, 0, caption, 0);
    font_update(kcb);
}

// duplicate of sub_8004AEA8
void camera_800C5F20(SELECT_INFO *info)
{
    int   top;
    int   i, y;
    int   count;
    int   x, val2;
    KCB  *kcb;
    char  mes[32];
    char *name;

    kcb = info->field_1C_kcb;
    x = 0;
    font_clear(kcb);

    val2 = 14;
    y = val2;
    count = info->max_num - info->top;
    if (count > 6)
    {
        count = 6;
    }

    top = info->top;
    for (i = 0; i < count; i++, y += 14)
    {
        if (i == 4)
        {
            x = 128;
            y = val2;
        }

        name = info->menu[i + top].mes;
        if (name[0] != '\0')
        {
            camera_dword_800D072C->make_menu(mes, name);
            font_draw_string(kcb, x, y, mes, 2);
        }
    }

    font_draw_string(kcb, 0, 0, info->message, 0);
    font_update(kcb);
}

// duplicate of show_message_8004AFE4
void camera_800C6054(MenuWork *work, u_long *ot, SELECT_INFO *info)
{
    unsigned int xoff;
    SPRT        *pPrim;
    KCB         *kcb;

    kcb = work->field_214_font;

    NEW_PRIM(pPrim, work);

    camera_800C5D2C(pPrim);

    xoff = kcb->max_width;

    pPrim->y0 = 200;
    pPrim->v0 = 4;
    pPrim->w = 252;
    pPrim->h = 14;
    pPrim->u0 = 0;
    pPrim->x0 = 160 - xoff / 2;

    addPrim(ot, pPrim);
}

extern MEM_CARD *camera_dword_800D0748[2];
extern SELECT_INFO *camera_dword_800D0754;
extern int camera_dword_800C3880;
extern Menu_Triangle camera_dword_800C38A4;
extern Menu_Triangle camera_dword_800C38B4;

/* File-list renderer, sibling of the main menu memory-card renderer. */
void camera_800C6110(MenuWork *work, u_long *ot, SELECT_INFO *info)
{
    TextConfig config;

    char saveid[16];
    char discnum[16];
    char newfile[32];
    char freeBlocksText[32];

    LINE_F2  *pLine;
    SPRT     *pSprt;
    TILE     *pTile;
    POLY_FT4 *pPoly;
    DR_TPAGE *pTpage;

    int                  sp88;
    int                  freeBlocksCount;
    int                  sp8C;
    int                  sp90;
    int                  sp94;
    int                  sp98;
    int                  sp9C;
    int                  spA0;
    MENU_CURPOS         *pos;
    MenuPrim            *prim;

    int var_a2;
    int var_s5;
    int i;
    int var_s0;
    int var_t0;

    int mult;
    int mult2;

    unsigned int s8;
    unsigned int s6;

    int new_var;
    int new_var2, new_var3;

    prim = work->prim;

    if (info->max_num == 0)
    {
        return;
    }

    s8 = 0;
    sp90 = info->top;
    sp8C = info->max_num - info->top;

    s6 = 200;
    if (sp8C > 6)
    {
        sp8C = 6;
    }
    sp94 = 0;
    sp98 = 274;

    var_s5 = 80;

    mult = 52;
    mult2 = 18;

    new_var2 = 18;
    if (info->open_count > 0)
    {
        if (--info->open_count >= 5)
        {
            return;
        }

        sp9C = (4 - info->open_count) * mult;
    }
    else
    {
        sp9C = s6 + 10;
    }

    if (info->field_18 > 0)
    {
        spA0 = --info->field_18 * (mult2 / 4);
    }
    else if (info->field_18 == 0)
    {
        spA0 = 0;
    }
    else
    {
        spA0 = 18;
    }

    new_var3 = 210;
    for (sp88 = 0; sp88 < sp8C; sp88++)
    {
        new_var = 'A' - 1;

        _NEW_PRIM(pTile, prim);
        LSTORE(0, &pTile->r0);

        setXY0(pTile, s8, s6);
        setWH(pTile, new_var3, new_var2);

        setTile(pTile);
        addPrim(prim->ot, pTile);

        var_a2 = 293;
        if (GV_Clock == 0)
        {
            var_a2 = 288;
        }

        _NEW_PRIM(pPoly, prim);
        LSTORE(0x80808080, &pPoly->r0);

        if ((sp90 + sp88) == info->current_index)
        {
            var_s0 = 18;
        }
        else
        {
            var_s0 = spA0;
        }

        pPoly->x0 = 160 - (sp9C / 2);
        pPoly->y0 = var_s5;

        pPoly->x1 = 160 - (sp9C / 2) + sp9C;
        pPoly->y1 = var_s5;

        pPoly->x2 = 160 - (sp9C / 2);
        pPoly->y2 = var_s5 + var_s0;

        pPoly->x3 = 160 - (sp9C / 2) + sp9C;
        pPoly->y3 = var_s5 + var_s0;

        setUVWH(pPoly, s8, s6, 210, 18);

        pPoly->tpage = var_a2;

        setPolyFT4(pPoly);
        setSemiTrans(pPoly, 1);

        addPrim(prim->ot, pPoly);

        if (((sp90 + sp88) == info->current_index) && (info->field_14 != 0))
        {
            camera_800C5B00(160, var_s5 + 9, info->field_12, 16, 2);
        }

        config.color = 0x66748956;
        config.flags = 0;
        var_s5 += var_s0;

        if ((info->menu[sp90 + sp88].field_20 >= 0) && (info->menu[sp90 + sp88].field_20 < 16))
        {
            pos = &info->menu[sp90 + sp88];

            if (pos->mes[0] == 'G')
            {
                config.xpos = s8 + 178;
                config.ypos = s6 + 3;
                sprintf(discnum, camera_aDiscd_800CFF94, ((pos->mes[5] - new_var) >> 3) + 1);
                _menu_number_draw_string(prim, &config, discnum);
            }
            else
            {
                config.xpos = s8 + 178;
                config.ypos = s6 + 3;
                _menu_number_draw_string(prim, &config, camera_aTime_800CFF9C);
            }

            config.xpos = s8 + 180;
            config.ypos = s6 + 10;

            saveid[0] = pos->mes[1];
            saveid[1] = pos->mes[2];
            saveid[2] = ':';
            saveid[3] = pos->mes[3];
            saveid[4] = pos->mes[4];

            saveid[5] = 0;
            _menu_number_draw_string(prim, &config, saveid);
        }
        else
        {
            const char *msg;
            char *dst;
            const char *plural;
            unsigned char blocksCount;
            long          blocksCount_long; // Why?
            config.ypos = s6 + 8;
            config.flags = 0x2;
            config.xpos = s8 + (sp9C / 2);
            blocksCount = camera_dword_800D072C->blocks_count;
            dst = newfile;
            msg = camera_aNewfileneeddblocks_800CFFA4;
            blocksCount_long = blocksCount;
            if (blocksCount_long >= 2)
                plural = camera_aS_800CFFC4;
            else
                plural = camera_dword_800CFFC8;

            sprintf(dst, msg, blocksCount, plural);

            _menu_number_draw_string2(prim, &config, newfile);
        }

        if (sp88 == 4)
        {
            sp94 = 128;
            sp98 = 274;
        }

        _NEW_PRIM(pSprt, prim);
        camera_800C5D2C(pSprt);

        setUV0(pSprt, sp94, sp98);
        setWH(pSprt, 128, 14);
        setXY0(pSprt, s8, s6 + 5);

        addPrim(ot, pSprt);

        _NEW_PRIM(pTpage, prim);
        setDrawTPage(pTpage, 0, 1, getTPage(0, 1, 960, 256));
        addPrim(prim->ot, pTpage);

        sp98 += 14;
    }

    var_t0 = -(sp9C + 10) / 2;

    for (i = 0; i < 2; i++)
    {
        _NEW_PRIM(pLine, prim);

        pLine->x0 = pLine->x1 = var_t0 + 160;
        pLine->y0 = 78;
        pLine->y1 = var_s5 + 4;

        LSTORE(0x748956, &pLine->r0);

        setLineF2(pLine);
        setSemiTrans(pLine, 1);
        addPrim(prim->ot, pLine);

        var_t0 += 10 + sp9C;
    }

    if (info->field_18 >= 0)
    {
        return;
    }

    freeBlocksCount = camera_dword_800D0748[camera_dword_800C3880]->free_blocks;

    if (camera_dword_800D0754->max_num == 1)
    {
        config.xpos = 160;
    }
    else if (camera_dword_800C3880 == 0)
    {
        config.xpos = 96;
    }
    else
    {
        config.xpos = 224;
    }

    config.ypos = 68;
    config.flags = 0x2;
    config.color = 0x66748956;

    sprintf(freeBlocksText, camera_aFreedblocks_800CFFCC, freeBlocksCount, (freeBlocksCount > 1) ? camera_aS_800CFFC4 : camera_dword_800CFFC8);
    _menu_number_draw_string2(prim, &config, freeBlocksText);

    // Blinking effect.
    if ((GV_Time % 32) > 10)
    {
        // If the list scrolled up at least once, it means there are more
        // entries above the visible ones, so show the upper triangle.
        if (sp90 > 0)
        {
            menu_draw_triangle(work->prim, &camera_dword_800C38A4);
        }

        // If there are more entries below the visible ones
        // (which are always six), show the lower triangle.
        if ((sp90 + 6) < info->max_num)
        {
            menu_draw_triangle(work->prim, &camera_dword_800C38B4);
        }
    }
}



void camera_800C68BC(char *arg0, char *arg1)
{
    strcpy(arg0, arg1 + 0xC);
}

void camera_800C68DC(void *ptr)
{
    printf((char *)camera_aCloseinfo_800CFFE0);
    if (ptr)
    {
        GV_FreeMemory(GV_NORMAL_MEMORY, ptr);
    }
}

void camera_800C6918(void **arg0, int arg1)
{
    void *temp_v0;

    if (*arg0 == NULL)
    {
        temp_v0 = GV_AllocMemory(GV_NORMAL_MEMORY, (arg1 * 0x24) + 0x24);
        *arg0 = temp_v0;
        if (temp_v0 == NULL)
        {
            printf((char *)camera_aNomemoryforinfo_800CFFEC);
        }
        printf((char *)camera_aAllocinfox_800D0000, *arg0);
    }
}

// See also updateCurrentEntry_8004B9C4() in datasave.c
void updateCurrentEntry_800C6984(SELECT_INFO *info, int dir)
{
    short top;
    short newIndex;
    int   previousIndex;

    previousIndex = info->current_index;
    newIndex = info->current_index + dir;
    info->current_index = newIndex;
    if (newIndex < 0)
    {
        info->current_index = 0;
    }
    else if (newIndex >= info->max_num)
    {
        info->current_index = info->max_num - 1;
    }
    else
    {
        top = info->top;
        if (newIndex < top)
        {
            info->top = newIndex;
        }
        else if (newIndex >= (top + 6))
        {
            info->top = newIndex - 5;
        }
    }
    if (info->current_index != previousIndex)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
    }
    camera_800C5F20(info);
}

// duplicate of menu_radio_do_file_mode_helper12_8004BA80
int camera_800C6A40(MenuWork *work, MEM_CARD *pMemcard, const char *param_3,
                    SELECT_INFO *info)
{
    MENU_CURPOS *pIter;
    MEM_CARD_FILE       *pMcFile;
    int                  i;

    pIter = info->menu;

    strcpy(camera_dword_800C37F8, MGS_MemoryCardName);
    camera_dword_800C37F8[12] = camera_dword_800D072C->field_0[0];

    for (i = 0; i < pMemcard->file_count; i++)
    {
        pMcFile = &pMemcard->files[i];
        printf((char *)camera_aFiles_800D0010, pMcFile->name);

        if (strncmp(pMcFile->name, camera_dword_800C37F8, 13) == 0)
        {
            camera_800C68BC(pIter->mes, pMcFile->name);
            pIter->field_20 = i;
            pIter++;
        }
    }

    if (camera_dword_800D0728 == 0 && pMemcard->free_blocks >= camera_dword_800D072C->blocks_count)
    {
        memcpy(pIter->mes, (char *)camera_dword_800CFFC8, 1);
        pIter->field_20 = 16;
        pIter++;
    }

    info->field_1C_kcb = work->field_214_font;
    info->max_num = pIter - info->menu;

    if (camera_dword_800D072C->field_0[0] != 71)
    {
        if (info->max_num && pIter[-1].field_20 == 16)
        {
            info->current_index = info->max_num - 1;
        }
        else
        {
            info->current_index = 0;
        }
    }
    else if (camera_dword_800C342C == -1 || camera_dword_800C342C >= info->max_num)
    {
        if (camera_dword_800D0728 == 0 && info->max_num && pIter[-1].field_20 == 16)
        {
            info->current_index = info->max_num - 1;
        }
        else
        {
            info->current_index = 0;
        }
    }
    else
    {
        info->current_index = camera_dword_800C342C;
    }

    info->top = 0;
    info->message = param_3;
    info->field_E = -1;
    info->field_0_xpos = 40;
    info->field_2_ypos = 40;
    info->open_count = 8;
    info->current_dir = 0;
    info->field_18 = -1;
    info->field_12 = 240;
    info->field_14 = 1;
    updateCurrentEntry_800C6984(info, 0);
    return info->max_num != 0;
}

int camera_800C6CCC(GV_PAD *pPad, int *pOut, SELECT_INFO *info)
{
    int newDir;
    int field_20;
    int press;
    int status;

    if (camera_dword_800C3434 != 0)
    {
        camera_dword_800C3434 = 0;
        pPad->press |= PAD_CIRCLE;
    }
    else
    {
        status = pPad->status;
        if (info->max_num != 0)
        {
            if (status & (PAD_DOWN | PAD_UP))
            {
                newDir = 1;
                if (status & PAD_UP)
                {
                    newDir = -1;
                }
                if (info->current_dir == newDir)
                {
                    if (--info->scroll_delay < 0)
                    {
                        updateCurrentEntry_800C6984(info, newDir);
                        info->scroll_delay = 2;
                    }
                }
                else
                {
                    updateCurrentEntry_800C6984(info, newDir);
                    info->scroll_delay = 10;
                    info->current_dir = newDir;
                }
            }
            else
            {
                info->current_dir = 0;
            }
        }
    }

    press = pPad->press;
    if (press & PAD_CIRCLE)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        if (info->max_num == 0)
        {
            *pOut = -1;
            return 1;
        }
        field_20 = info->menu[info->current_index].field_20;
        *pOut = field_20;
        if (camera_dword_800D072C->field_0[0] == 71)
        {
            if (field_20 < 16)
            {
                camera_dword_800C342C = info->current_index;
            }
            else
            {
                camera_dword_800C342C = -1;
            }
        }
        return 1;
    }
    if (press & PAD_CROSS)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        *pOut = info->field_E;
        return 1;
    }
    return 0;
}

extern int camera_dword_800C3884;
extern const char *gMemoryCardNames_800C38C4[];
extern int camera_dword_800C3430;
extern const char camera_aNocard_800D003C[];

// duplicate of menu_radio_do_file_mode_helper14_8004BE98
void camera_800C6E78(MenuWork *work, char *param_2, SELECT_INFO *info)
{
    MENU_CURPOS *infoChild;
    int                  idx, idx_copy;
    int                  memoryCardNo;
    int                  bit;
    int                  minusOne;

    infoChild = info->menu;
    idx = -1;
    for (memoryCardNo = 0; memoryCardNo < 2; memoryCardNo++)
    {
        int *new_var;
        new_var = &camera_dword_800C3884;
        bit = 1;
        bit <<= memoryCardNo;

        if (*new_var & bit)
        {
            strcpy(infoChild->mes, gMemoryCardNames_800C38C4[memoryCardNo]);
            infoChild->field_20 = memoryCardNo;
            if (memoryCardNo == camera_dword_800C3430)
            {
                idx = infoChild - info->menu;
            }
            infoChild++;
        }
    }

    idx_copy = idx;
    if (infoChild == info->menu)
    {
        memcpy(&info->menu[0].mes, camera_aNocard_800D003C, 8);
        infoChild->field_20 = 2;
        infoChild = &info->menu[1];
    }

    info->field_1C_kcb = work->field_214_font;
    info->max_num = infoChild - info->menu;

    if (idx_copy < 0)
    {
        idx_copy = 0;
    }

    minusOne = -1;
    do {} while (0);

    info->field_0_xpos = 160;
    info->field_2_ypos = 100;
    info->current_index = idx_copy;
    info->top = 0;
    info->message = param_2;
    info->field_E = minusOne;
    info->field_10 = 128;
    info->field_18 = minusOne;
    info->open_count = 4;
    info->field_12 = 128;
    info->field_14 = 1;
    info->current_dir = 0;
}

// duplicate of menu_radio_do_file_mode_helper15_8004C04C, but with one missing line
void camera_800C703C(MenuWork *work, const char **srcs, int cnt, int field_4, const char *field_20,
                     SELECT_INFO *info)
{
    KCB                 *kcb;
    const char          *src;
    int                  i;
    MENU_CURPOS *dest;

    dest = info->menu;
    for (i = 0; i < cnt; i++, dest++)
    {
        src = srcs[i];
        strcpy(dest->mes, src);
        dest->field_20 = i;
    }

    kcb = work->field_214_font;

    info->max_num = dest - info->menu;
    info->current_index = field_4;
    info->top = 0;
    info->message = field_20;
    info->field_E = 1;
    info->field_0_xpos = 160;
    info->current_dir = 0;
    info->field_14 = 1;
    info->field_2_ypos = 128;
    info->field_10 = 64;
    info->field_12 = 32;
    // info->field_16 = 4;
    info->field_1C_kcb = kcb;
}

// duplicate of menu_radio_do_file_mode_helper16_8004C164
void camera_800C714C(MenuPrim *prim, SELECT_INFO *info)
{
    int        i;
    int        xpos, ypos;
    TextConfig textConfig;

    textConfig.flags = 0x12;
    if (info->field_14 != 0)
    {
        textConfig.color = 0x66748956;
    }
    else
    {
        textConfig.color = 0x663d482e;
    }
    textConfig.xpos = info->field_0_xpos;
    textConfig.ypos = info->field_2_ypos;
    _menu_number_draw_string2(prim, &textConfig, info->message);
    if (info->max_num == 1)
    {
        xpos = info->field_0_xpos;
    }
    else
    {
        xpos = info->field_0_xpos - info->field_10 / 2;
    }
    for (i = 0; i < info->max_num; i++, xpos += info->field_10)
    {
        textConfig.xpos = xpos;
        ypos = info->field_2_ypos;
        textConfig.ypos = ypos + 12;

        if (i == info->current_index)
        {
            textConfig.color = 0x66748956;
            if (info->field_14 != 0)
            {
                ypos += 16;
                camera_800C5B00(textConfig.xpos, ypos, info->field_12, 12, 2);
            }
        }
        else
        {
            textConfig.color = 0x663d482e;
        }
        _menu_number_draw_string2(prim, &textConfig, info->menu[i].mes);
    }
}

int camera_800C72CC(GV_PAD *pPad, int *pOut, SELECT_INFO *info)
{
    int status;
    int press;

    status = pPad->status;
    if (info->max_num >= 2)
    {
        if (status & PAD_LEFT)
        {
            if (info->current_index != 0)
            {
                GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
                info->current_index = 0;
            }
        }
        else if ((status & PAD_RIGHT) && info->current_index == 0)
        {
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            info->current_index = 1;
        }
    }

    press = pPad->press;
    if (press & PAD_CIRCLE)
    {
        *pOut = info->menu[info->current_index].field_20;
        GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        return 1;
    }

    if (press & PAD_CROSS)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        *pOut = info->field_E;
        return 1;
    }

    return 0;
}
extern const char *camera_dword_800C3810[12];
extern const char *camera_dword_800C3840[12];
extern const char *camera_dword_800C3870[2];
extern const char *camera_dword_800C3878[2];
extern SELECT_INFO *camera_dword_800D0750;
extern SELECT_INFO *camera_dword_800D0758;
extern SELECT_INFO *camera_dword_800D076C;
extern int camera_dword_800D0768;
int camera_800C73E4(MenuWork *work, GV_PAD *pPad)
{
    TextConfig   textConfig1, textConfig2;
    int          res1, res2, res3;
    char       **captions;
    SELECT_INFO *info;
    int          xpos;
    int          divisor;
    int          var_v0_2; // ypos?
    unsigned int flags;
    DR_TPAGE    *tpage;
    u_long      *ot;
    int          flagsExtracted;

    ot = work->prim->ot;
    if (camera_dword_800D0728 == 0)
    {
        captions = (char **)camera_dword_800C3810;
        camera_dword_800C3888[0] = camera_dword_800D072C->field_4_name;
        camera_dword_800C3888[1] = camera_aSaving_800D0044;
        camera_dword_800C3888[3] = camera_aNospace_800D0050;
    }
    else
    {
        captions = (char **)camera_dword_800C3840;
        camera_dword_800C3888[0] = camera_aPhotodata_800D005C;
        camera_dword_800C3888[1] = camera_aLoading_800D0068;
        camera_dword_800C3888[3] = camera_aNofile_800D0074;
    }
    switch (camera_dword_800D0764)
    {
    case 0:
        sub_80048124();
        camera_dword_800D0768 = 0;
        camera_800C5D54(work);
        font_set_color(work->field_214_font, 1, 0x19F2, 0);
        font_clut_update(work->field_214_font);
        camera_dword_800D0764 = 1;
        camera_dword_800D076C = NULL;
        camera_dword_800D0758 = NULL;
        camera_dword_800D0754 = NULL;
        camera_dword_800D0750 = NULL;
        camera_800C5778(0, 160, 100, 0, 0);
        camera_800C5B00(160, 0x67, 0x60, 0xC, 0);
        GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        camera_dword_800C3434 = 0;
        camera_dword_800C3880 = -1;
        break;
    case 1:
        camera_800C5778(3, 160, 0x80, 0, -1);
        flags = camera_dword_800D0738;
        if (flags == 0)
        {
            break;
        }
        if (flags == 0xC1000001)
        {
            if (camera_dword_800D0728 == 0)
            {
                strcpy(camera_dword_800D0750->menu[camera_dword_800D0750->current_index].mes,
                       camera_dword_800C37F8 + 0xc);
                camera_dword_800D0750->menu[camera_dword_800D0750->current_index].field_20 = 0;
                camera_800C5F20(camera_dword_800D0750);
            }
            camera_800C5778(2, 160, 0x80, 0, 2);
        }
        if (flags == 0x1000009)
        {
            camera_800C5778(2, 160, 0x80, 0, 1);
            camera_800C5970(8, 160, 0x6E, 160, 0x7A, 0);
            camera_800C5B00(160, 0x83, 0x60, 0xC, 4);
        }
        if (flags & 0x04000000)
        {
            camera_800C5778(2, 160, 0x80, 0, 4);
            camera_800C5B00(160, 0x83, 0x60, 0xC, 4);
        }
        if (flags & 0x01000000)
        {
            drawCaption_800C5EB4(work, captions[(unsigned char)camera_dword_800D0738]);
            camera_dword_800D0768 = 0xF;
        }
        if (flags & 0x40000000)
        {
            camera_dword_800D0764 = 2;
            camera_dword_800D0768 = 1;
        }
        else if (flags & 0x20000000)
        {
            camera_dword_800D0768 = 0;
            switch ((unsigned char)camera_dword_800D0738)
            {
            case 0:
                camera_dword_800D0764 = 4;
                camera_800C6918((void **)&camera_dword_800D0750, 0x11);
                camera_dword_800D076C = camera_dword_800D0750;
                if (camera_800C6A40(work, camera_dword_800D0748[camera_dword_800C3880], camera_dword_800CFFC8,
                                    camera_dword_800D0750) == 0)
                {
                    drawCaption_800C5EB4(work, captions[4]);
                    camera_dword_800D0768 = 1;
                    camera_800C5778(3, 160, 0x80, 0, 3);
                    camera_800C5B00(160, 0x83, 0x60, 0xC, 4);
                    camera_dword_800D0734 = 3;
                }
                if (camera_dword_800D0754 == NULL)
                {
                    camera_800C6918((void **)&camera_dword_800D0754, 3);
                    camera_800C6E78(work, camera_aSelectmemorycard_800D007C, camera_dword_800D0754);
                    divisor = -4;
                    camera_dword_800D0754->field_14 = 0;
                }
                else
                {
                    divisor = 4;
                }
                camera_800C5778(0, 0x40, 0x18, 4, 0);
                camera_800C5898(4, 160, 0x28, divisor, camera_dword_800D0754);
                camera_800C5970(5, 0x6C, 0x1A, 160, 0x1A, divisor);
                camera_800C5970(6, 160, 0x1A, 160, 0x24, divisor);
                info = camera_dword_800D0754;
                if (camera_dword_800D0754->max_num == 1)
                {
                    xpos = info->field_0_xpos;
                }
                else
                {
                    xpos = info->field_0_xpos - info->field_10 / 2;
                    if (info->current_index == 1)
                    {
                        xpos += info->field_10;
                    }
                }

                if (camera_dword_800D076C->max_num == 0)
                {
                    xpos = info->field_0_xpos;
                    var_v0_2 = 0x7A;
                }
                else
                {
                    var_v0_2 = 0x40;
                }
                camera_800C5970(7, xpos, 0x3C, xpos, var_v0_2, -4);
                camera_800C5AE8(8);
                break;
            case 1:
                if (camera_dword_800D0754 != NULL)
                {
                    divisor = 4;
                }
                else
                {
                    divisor = -4;
                }
                if (camera_dword_800D0750 != NULL)
                {
                    camera_800C68DC(camera_dword_800D0750);
                    camera_dword_800D0750 = NULL;
                }
                camera_800C6918((void **)&camera_dword_800D0754, 3);
                camera_dword_800D076C = camera_dword_800D0754;
                camera_800C6E78(work, camera_aSelectmemorycard_800D007C, camera_dword_800D0754);
                camera_dword_800D0764 = 3;
                camera_800C5778(0, 160, 0x18, 4, 0);
                camera_800C5898(4, 160, 100, divisor, camera_dword_800D0754);
                camera_800C5970(5, 160, 0x1A, 160, 0x1A, divisor);
                camera_800C5970(6, 160, 0x20, 160, 0x60, divisor);
                camera_800C5AE8(7);
                camera_800C5AE8(8);
                break;
            }
        }
        else if (flags & 0x10000000)
        {

            flagsExtracted = ((flags >> 20) ^ 1);
            flagsExtracted &= 1;
            camera_dword_800D0764 = 5;
            camera_800C6918((void **)&camera_dword_800D0758, 2);
            camera_dword_800D076C = camera_dword_800D0758;
            camera_800C703C(work, &gMemoryCardNames_800C38C4[2], 2, flagsExtracted,
                            camera_dword_800C3878[(unsigned char)camera_dword_800D0738], camera_dword_800D0758);
            drawCaption_800C5EB4(work, camera_dword_800C3870[(unsigned char)camera_dword_800D0738]);
            camera_dword_800D0768 = 1;
        }
        else if ((int)flags < 0)
        {
            camera_dword_800D0764 = 6;
            camera_dword_800D0738 = 0;
            mts_wup_tsk(MTSID_MEMORY_CARD);
        }
        else
        {
            camera_dword_800D0764 = 1;
            camera_dword_800D0738 = 0;
            mts_wup_tsk(MTSID_MEMORY_CARD);
        }
        break;
    case 2:
        if (pPad->press & (PAD_TRIANGLE | PAD_CROSS | PAD_SQUARE | PAD_CIRCLE))
        {
            camera_dword_800D0768 = 0;
            if (camera_dword_800D0738 < 0)
            {
                camera_dword_800D0764 = 6;
            }
            else
            {
                camera_dword_800D0764 = 1;
            }
            camera_dword_800D0738 = 0;
            mts_wup_tsk(MTSID_MEMORY_CARD);
            camera_800C5778(3, 160, 0x80, 0, -1);
            camera_800C5778(2, 160, 0x80, 0, -1);
        }
        else
        {
            draw_radio_wait_mark(work, ot);
        }
        break;
    case 3:
        if (camera_dword_800C3884 & 0x80)
        {
            camera_800C6E78(work, camera_aSelectmemorycard_800D007C, camera_dword_800D0754);
            camera_dword_800C3884 &= ~0x80;
        }
        textConfig1.xpos = 160;
        textConfig1.ypos = 0xC8;
        textConfig1.flags = 0x12;
        textConfig1.color = 0x66748956;
        _menu_number_draw_string2(work->prim, &textConfig1, camera_aPresstoexit_800D0098);
        if (camera_800C72CC(pPad, &res1, camera_dword_800D0754) != 0)
        {
            printf(camera_aResd_800D00A8, res1);
            camera_dword_800D0738 = 0;
            camera_dword_800D0764 = 1;
            camera_dword_800D0768 = 0;
            camera_dword_800D0754->field_14 = 0;
            camera_dword_800D073C = res1;
        }
        break;
    case 5:
        if (camera_800C72CC(pPad, &res2, camera_dword_800D0758) != 0)
        {
            printf(camera_aResd_800D00A8, res2);
            camera_dword_800D0758->field_14 = 0;
            if (res2 == -1)
            {
                camera_800C5AE8(8);
            }
            camera_dword_800D0738 = 0;
            camera_dword_800D073C = res2;
            mts_wup_tsk(MTSID_MEMORY_CARD);
            camera_dword_800D0764 = 1;
            camera_dword_800D0768 = 0;
        }
        else
        {
            camera_800C714C(work->prim, camera_dword_800D076C);
            if (camera_dword_800D0750 != NULL)
            {
                camera_800C5970(8, 160, 0x6E, 160, 0x7A, 0);
            }
        }
        break;
    case 4:
        if (camera_dword_800D0750->max_num != 0)
        {
            textConfig2.xpos = 160;
            textConfig2.ypos = 0xC8;
            textConfig2.flags = 0x12;
            textConfig2.color = 0x66748956;
            _menu_number_draw_string2(work->prim, &textConfig2, camera_aPresstoselectmemorycard_800D00B0);
        }
        if (camera_800C6CCC(pPad, &res3, camera_dword_800D0750) != 0)
        {
            printf(camera_aResd_800D00A8, res3);
            camera_dword_800D0750->field_14 = 0;
            if (res3 == -1)
            {
                camera_800C68DC(camera_dword_800D0750);
                camera_dword_800D0750 = NULL;
            }
            else
            {
                camera_dword_800D0750->field_18 = 4;
            }
            camera_dword_800D073C = res3;
            if (camera_dword_800D0764 == 4)
            {
                camera_dword_800D0738 = 0;
                mts_wup_tsk(MTSID_MEMORY_CARD);
            }
            camera_dword_800D0764 = 1;
            camera_dword_800D0768 = 0;
        }
        break;
    case 6:
        if (mts_get_task_status(MTSID_MEMORY_CARD) == 0)
        {
            printf(camera_aEndsavemode_800D00D0);
            camera_800C68DC(camera_dword_800D0750);
            camera_800C68DC(camera_dword_800D0754);
            camera_800C68DC(camera_dword_800D0758);
            camera_800C5750();
            GV_FreeMemory(GV_NORMAL_MEMORY, camera_dword_800D0730);
            GM_LastResultFlag = camera_dword_800D0734;
            printf(camera_aEndstated_800D00E0, GM_LastResultFlag);
            if (camera_dword_800D0728 != 2)
            {
                font_set_color(work->field_214_font, 1, 0x3BEF, 0);
                return 1;
            }
            return 2;
        }
        break;
    }
    if (camera_dword_800D0768 >= 2)
    {
        camera_dword_800D0768--;
    }
    else if (camera_dword_800D0768 > 0)
    {
        camera_800C6054(work, ot, camera_dword_800D076C);
    }
    NEW_PRIM(tpage, work);
    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 960, 256));
    addPrim(ot, tpage);
    if (camera_dword_800D0750 != NULL)
    {
        camera_800C6110(work, ot, camera_dword_800D0750);
    }
    camera_800C5C54(work->prim);
    return 0;
}

const char camera_aNoplace_800D0110[] = "NO PLACE";
const char camera_dword_800D011C[] = {0x81, '@', 0x0, 0x0};
const char camera_aSssss_800D0120[] = "%s%s%s%s%s";
const char camera_dword_800D012C[] = {0x82, 'l', 0x82, 'f'};
const char camera_dword_800D0130[] = {0x82, 'r', 0x81, 0xe7};
const char camera_dword_800D0134[] = {0x0, 0x0, 0x0, 0x0};
const char camera_aPhotod_800D0138[] = "PHOTO %02d\n";
const char camera_a_800D0144[] = "*";
const char camera_aSavedata_800D0148[] = "SAVE DATA";


extern int        camera_dword_800D0770;
extern int        camera_dword_800D0728;
extern int        camera_dword_800D0774;
extern const char camera_aNoplace_800D0110[];
extern const char camera_dword_800D011C[];

void camera_800C7FF4(int code, char **pAreaNameForMenu, char **pAreaNameForSaveData)
{
    int i;

    if (code == 0)
    {
        *pAreaNameForMenu = (char *)camera_aNoplace_800D0110;
        *pAreaNameForSaveData = (char *)camera_dword_800D011C;
    }

    GCL_SetArgTop((unsigned char *)camera_dword_800D0770);

    for (i = 0; i < code; i++)
    {
        if (GCL_NextStr() == 0)
        {
            return;
        }
        *pAreaNameForMenu = GCL_GetString((char *)GCL_NextStr());
        if (camera_dword_800D0774 > 0 && camera_dword_800D0728 == 0)
        {
            *pAreaNameForSaveData = GCL_GetString((char *)GCL_NextStr());
        }
    }
}

extern const char camera_aSssss_800D0120[];
extern const char camera_dword_800D011C[];
extern const char camera_dword_800D012C[];
extern int        camera_dword_800C38D4;
extern int        camera_dword_800D0774;

void camera_800C80E4(char *out, MEM_CARD *unused, int hours, int minutes)
{
    char  playTime[11];
    char *discard;
    char *areaName;

    playTime[0] = 0x82;
    playTime[1] = (hours / 10) + 0x4F;
    playTime[2] = 0x82;
    playTime[3] = (hours % 10) + 0x4F;
    playTime[4] = 0x81;
    playTime[5] = 0x46;
    playTime[6] = 0x82;
    playTime[7] = (minutes / 10) + 0x4F;
    playTime[8] = 0x82;
    playTime[9] = (minutes % 10) + 0x4F;
    playTime[10] = '\0';

    if (camera_dword_800D0774 == 0)
    {
        camera_800C7FF4(1, &discard, &areaName);
        areaName = (char *)&camera_dword_800C38D4;
    }
    else
    {
        camera_800C7FF4(camera_dword_800D0774, &discard, &areaName);
    }

    sprintf(out, (char *)camera_aSssss_800D0120,
            camera_dword_800D012C, camera_dword_800D011C, playTime, camera_dword_800D011C, areaName);
}

void camera_800C8208(char *out, char *in)
{
    sprintf(out, (char *)camera_aPhotod_800D0138, in[6] - 0x40);
}

void jpegcam_initSaveBuffer_800C8234(char *arg0)
{
    int chunkSize;
    int totalSavedSize = 0x100;
    char *buff = arg0;

    GM_TotalSaves++;

    while (1)
    {
        chunkSize = GCL_MakeSaveFile(buff);
        totalSavedSize += chunkSize;
        if (totalSavedSize + chunkSize > MC_BLOCK_SIZE)
        {
            break;
        }
        buff += chunkSize;
        printf((char *)camera_a_800D0144);
    }
}

void        camera_800C5308(int);

void camera_800C82B0(DATA_INFO *arg0, int arg1)
{
    camera_dword_800D0764 = 0;
    camera_dword_800D072C = arg0;
    camera_800C56F4();
    camera_800C5308(arg1);
}

void camera_800C82EC(void)
{
    camera_800C82B0(&camera_dword_800C38E0, 1);
}

void camera_800C8314(MenuPrim *prim, SELECT_INFO *info)
{
    DR_TPAGE *pTpage;

    _NEW_PRIM(pTpage, prim);

    setlen(pTpage, 1);
    pTpage->code[0] = 0xE100061F | ((*(int *)((char *)info + 8) >> 3) & 0x60);
    addPrim(prim->ot, pTpage);
}
typedef struct CaptionInfo
{
    int     x;
    u_short y;
    short   field_6;
    int     field_8;
    int     color;
} CaptionInfo;

extern int camera_dword_800C38F4;

void camera_800C838C(MenuPrim *prim, CaptionInfo *info, char *str)
{
    SPRT   *sprt;
    u_long *ot;
    int     x;
    int     color;
    int     c;
    int     u, v, w;
    char   *tbl;

    x = info->x;
    ot = prim->ot;
    color = info->color;

    for (; *str; str++)
    {
        c = *str | 0x20;

        if ((unsigned int)(c - '0') < 10)
        {
            u = (c - '0') * 8;
            v = 0xF8;
            w = 9;
        }
        else if ((unsigned int)(c - 'a') < 26)
        {
            if (c == 'i')
            {
                x += 3;
                u = 0x40;
                v = 0xF2;
                w = 6;
            }
            else
            {
                u = (c - 'a') * 8;
                v = 0xF2;
                w = 9;
            }
        }
        else if (c == ' ')
        {
            x += 9;
            continue;
        }
        else
        {
            u = 0;
            for (tbl = (char *)&camera_dword_800C38F4;; tbl += 2, u += 8)
            {
                if (*tbl == c)
                {
                    if (c == '!' || c == ':' || c == '[' || c == ']')
                    {
                        x += 3;
                        u += 0x50;
                        v = 0xF8;
                        w = 6;
                    }
                    else
                    {
                        u += 0x50;
                        v = 0xF8;
                        w = 9;
                    }
                    break;
                }
            }
        }

        _NEW_PRIM(sprt, prim);
        *sprt = camera_sprt_800D0780;
        *(int *)&sprt->r0 = color;
        sprt->x0 = x;
        sprt->y0 = info->y;
        sprt->u0 = u;
        sprt->v0 = v;
        x += w;
        addPrim(ot, sprt);
    }
}

void camera_800C8554(int *arg0, int arg1, int arg2, int arg3)
{
    arg0[0] = arg1;
    arg0[1] = arg2;
    arg0[2] = arg3;
}

void camera_800C8564(MenuPrim *prim, SELECT_INFO *info, char *arg2)
{
    char sp10[64];

    sprintf(sp10, arg2);
    camera_800C838C(prim, (CaptionInfo *)info, sp10);
    camera_800C8314(prim, info);
}

void camera_800C85B8(int *arg0, int arg1, int arg2, int arg3)
{
    arg0[3] = (arg1 | (arg2 << 8) | (arg3 << 16) | 0x64000000);
}

void camera_800C85D8(void)
{
    short sp0[4];
    SPRT *sprt;

    // Let's waste cycles by puting unused stuff on stack:
    sp0[0] = 976;
    sp0[1] = 511;
    sp0[2] = 16;
    sp0[3] = 1;

    sprt = &camera_sprt_800D0780;
    LSTORE(0x80808080, &sprt->r0);
    setUV0(sprt, 0, 242);
    setWH(sprt, 8, 6);
    setSprt(sprt);
    setClut(sprt, 976, 511);
}

void camera_800C864C(Work *work)
{
    int i;

    for (i = 3; i >= 0; i--)
    {
        work->field_654[i] = 0;
    }

    for (i = 8; i >= 0; i--)
    {
        work->field_664[i] = NULL;
    }

    for (i = 25; i >= 0; i--)
    {
        work->field_688[i] = NULL;
    }
}

void camera_800C869C(Work *work)
{
    int i;
    for (i = 8; i >= 0; i--)
    {
        work->field_664[i] = NULL;
    }
}
void camera_800C86BC(Work *work, int x, int y, int w, int h, int color, int unused)
{
    POLY_FT4 *p;
    int i;
    int xl0, xl1, xr0, xr1, yt0, yt1, yb0, yb1;
    int xw, yh;

    p = work->polys;
    for (i = 0; i < 9; i++)
    {
        work->field_664[i] = (GV_ACT *)0x400;
        setRGB0(&p[i], color, color, color);
    }

    xw = x + w;
    yh = y + h;
    xl0 = x - 6;   xl1 = x + 2;
    yt0 = y - 6;   yt1 = y + 2;
    xr0 = xw - 2;  xr1 = xw + 6;
    yb0 = yh - 2;  yb1 = yh + 6;

    /* corners */
    setXY4(&p[0], xl0, yt0, xl1, yt0, xl0, yt1, xl1, yt1);
    setXY4(&p[1], xr0, yt0, xr1, yt0, xr0, yt1, xr1, yt1);
    setXY4(&p[2], xl0, yb0, xl1, yb0, xl0, yb1, xl1, yb1);
    setXY4(&p[3], xr0, yb0, xr1, yb0, xr0, yb1, xr1, yb1);
    /* edges */
    setXY4(&p[4], xl1, yt0, xr0, yt0, xl1, yt1, xr0, yt1);
    setXY4(&p[5], xl1, yb0, xr0, yb0, xl1, yb1, xr0, yb1);
    setXY4(&p[6], xl0, yt1, xl1, yt1, xl0, yb0, xl1, yb0);
    setXY4(&p[7], xr0, yt1, xr1, yt1, xr0, yb0, xr1, yb0);
    /* center */
    setXY4(&p[8], xl1, yt1, xr0, yt1, xl1, yb0, xr0, yb0);
}
void camera_800C884C(Work *work, int x, int y, int w, int h, int color, int unused)
{
    POLY_FT4 *p;
    int i;
    int xl0, xl1, xr0, xr1, yt0, yt1, yb0, yb1;
    int xw, yh;

    p = work->polys;
    for (i = 0; i < 9; i++)
    {
        work->field_664[i] = (GV_ACT *)0x200;
        setRGB0(&p[i], color, color, color);
    }

    xw = x + w;
    yh = y + h;
    xl0 = x - 6;   xl1 = x + 2;
    yt0 = y - 6;   yt1 = y + 2;
    xr0 = xw - 2;  xr1 = xw + 6;
    yb0 = yh - 2;  yb1 = yh + 6;

    /* corners */
    setXY4(&p[0], xl0, yt0, xl1, yt0, xl0, yt1, xl1, yt1);
    setXY4(&p[1], xr0, yt0, xr1, yt0, xr0, yt1, xr1, yt1);
    setXY4(&p[2], xl0, yb0, xl1, yb0, xl0, yb1, xl1, yb1);
    setXY4(&p[3], xr0, yb0, xr1, yb0, xr0, yb1, xr1, yb1);
    /* edges */
    setXY4(&p[4], xl1, yt0, xr0, yt0, xl1, yt1, xr0, yt1);
    setXY4(&p[5], xl1, yb0, xr0, yb0, xl1, yb1, xr0, yb1);
    setXY4(&p[6], xl0, yt1, xl1, yt1, xl0, yb0, xl1, yb0);
    setXY4(&p[7], xr0, yt1, xr1, yt1, xr0, yb0, xr1, yb0);
    /* center */
    setXY4(&p[8], xl1, yt1, xr0, yt1, xl1, yb0, xr0, yb0);
}

void camera_800C89DC(Work *work)
{
    POLY_FT4 *p = work->polys_lr;
    int counter = work->field_4938;
    int rgb;

    if (counter < 31)
    {
        return;
    }

    if (counter < 47)
    {
        work->field_654[3] = 0x100;
        rgb = (counter - 30) * 255 / 16;
        p[3].r0 = rgb;
        p[3].g0 = rgb;
        p[3].b0 = rgb;
        return;
    }
    if (counter < 75)
    {
        work->field_654[2] = 0;
        work->field_4934 = 0;
        work->field_688[2] = (GV_ACT *)0x200;
        work->field_688[3] = (GV_ACT *)0x200;
        work->field_688[4] = (GV_ACT *)0x200;
        work->field_688[25] = NULL;
        work->field_688[22] = NULL;
        return;
    }
    if (counter < 91)
    {
        rgb = 0xFF - (counter - 74) * 255 / 16;
        p[3].r0 = rgb;
        p[3].g0 = rgb;
        p[3].b0 = rgb;
        return;
    }

    work->f28 = 3;
    work->f2C = 0;
    work->field_4938 = 0;
    camera_800C86BC(work, -0x90, 0x5A, 0x70, 0xC, 0xFF, 0);
}
void camera_800C8AD4(Work *work)
{
    int status;
    int press;
    int changed;
    int action;
    int i;

    status = work->pad->status;
    press = work->pad->press;
    if (status != 0)
    {
        if (work->field_49C0 == 0)
        {
            if (press & PAD_CIRCLE)
            {
                work->field_49C4 = 4;
                work->field_49C0 = 6;
            }
            else if (press & PAD_CROSS)
            {
                work->field_49C4 = 5;
                work->field_49C0 = 6;
            }
            else if (press & PAD_RIGHT)
            {
                work->field_49C4 = 2;
                work->field_49C0 = 6;
            }
            else if (press & PAD_LEFT)
            {
                work->field_49C4 = 3;
                work->field_49C0 = 6;
            }
            else if (press & PAD_UP)
            {
                work->field_49C4 = 0;
                work->field_49C0 = 6;
            }
            else if (press & PAD_DOWN)
            {
                work->field_49C4 = 1;
                work->field_49C0 = 6;
            }
            else if (status & PAD_RIGHT)
            {
                work->field_49C4 = 2;
                work->field_49C0 = 1;
            }
            else if (status & PAD_LEFT)
            {
                work->field_49C4 = 3;
                work->field_49C0 = 1;
            }
            else if (status & PAD_UP)
            {
                work->field_49C4 = 0;
                work->field_49C0 = 1;
            }
            else if (status & PAD_DOWN)
            {
                work->field_49C4 = 1;
                work->field_49C0 = 1;
            }
        }
        else
        {
            switch (work->field_49C4)
            {
            case 4:
                if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 5:
                if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 0:
                if (status & PAD_UP)
                {
                    work->field_49C0++;
                }
                else if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 1:
                if (status & PAD_DOWN)
                {
                    work->field_49C0++;
                }
                else if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 2:
                if (status & PAD_RIGHT)
                {
                    work->field_49C0++;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 3:
                if (status & PAD_LEFT)
                {
                    work->field_49C0++;
                }
                else if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            }
        }
    }
    else
    {
        work->field_49C0 = 0;
    }
    changed = 0;
    if (work->field_49C0 >= 6)
    {
        changed = 1;
        work->field_49C0 = 1;
    }
    if (changed)
    {
        action = work->field_49C4;
        if (action == 2 || action == 3 || action == 0 || action == 1)
        {
            GM_SeSet2(0, 63, 103);
        }
        switch (work->field_4940)
        {
        case 0:
            if (action == 2)
            {
                work->field_4940 = 1;
                camera_800C884C(work, -84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 13;
                camera_800C884C(work, -98, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 26;
                camera_800C884C(work, -98, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 42;
                camera_800C884C(work, 135, 65, 9, 8, 255, 0);
            }
            break;
        case 1:
            if (action == 2)
            {
                work->field_4940 = 2;
                camera_800C884C(work, -70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 14;
                camera_800C884C(work, -84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 27;
                camera_800C884C(work, -84, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 0;
                camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            }
            break;
        case 2:
            if (action == 2)
            {
                work->field_4940 = 3;
                camera_800C884C(work, -56, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 15;
                camera_800C884C(work, -70, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 28;
                camera_800C884C(work, -70, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 1;
                camera_800C884C(work, -84, 65, 10, 8, 255, 0);
            }
            break;
        case 3:
            if (action == 2)
            {
                work->field_4940 = 4;
                camera_800C884C(work, -42, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 16;
                camera_800C884C(work, -56, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 29;
                camera_800C884C(work, -56, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 2;
                camera_800C884C(work, -70, 65, 10, 8, 255, 0);
            }
            break;
        case 4:
            if (action == 2)
            {
                work->field_4940 = 5;
                camera_800C884C(work, -28, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 17;
                camera_800C884C(work, -42, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 30;
                camera_800C884C(work, -42, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 3;
                camera_800C884C(work, -56, 65, 10, 8, 255, 0);
            }
            break;
        case 5:
            if (action == 2)
            {
                work->field_4940 = 6;
                camera_800C884C(work, -14, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 18;
                camera_800C884C(work, -28, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 31;
                camera_800C884C(work, -28, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 4;
                camera_800C884C(work, -42, 65, 10, 8, 255, 0);
            }
            break;
        case 6:
            if (action == 2)
            {
                work->field_4940 = 7;
                camera_800C884C(work, 0, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 19;
                camera_800C884C(work, -14, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 5;
                camera_800C884C(work, -28, 65, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 32;
                camera_800C884C(work, -14, 87, 10, 8, 255, 0);
            }
            break;
        case 7:
            if (action == 2)
            {
                work->field_4940 = 8;
                camera_800C884C(work, 14, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 20;
                camera_800C884C(work, 0, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 33;
                camera_800C884C(work, 0, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 6;
                camera_800C884C(work, -14, 65, 10, 8, 255, 0);
            }
            break;
        case 8:
            if (action == 2)
            {
                work->field_4940 = 9;
                camera_800C884C(work, 28, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 21;
                camera_800C884C(work, 14, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 34;
                camera_800C884C(work, 14, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 7;
                camera_800C884C(work, 0, 65, 10, 8, 255, 0);
            }
            break;
        case 9:
            if (action == 2)
            {
                work->field_4940 = 10;
                camera_800C884C(work, 42, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 22;
                camera_800C884C(work, 28, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 35;
                camera_800C884C(work, 28, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 8;
                camera_800C884C(work, 14, 65, 10, 8, 255, 0);
            }
            break;
        case 10:
            if (action == 2)
            {
                work->field_4940 = 11;
                camera_800C884C(work, 56, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 23;
                camera_800C884C(work, 42, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 36;
                camera_800C884C(work, 42, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 9;
                camera_800C884C(work, 28, 65, 10, 8, 255, 0);
            }
            break;
        case 11:
            if (action == 2)
            {
                work->field_4940 = 12;
                camera_800C884C(work, 70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 24;
                camera_800C884C(work, 56, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 38;
                camera_800C884C(work, 56, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 10;
                camera_800C884C(work, 42, 65, 10, 8, 255, 0);
            }
            break;
        case 12:
            if (action == 2)
            {
                work->field_4940 = 39;
                camera_800C884C(work, 84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 25;
                camera_800C884C(work, 70, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 11;
                camera_800C884C(work, 56, 65, 10, 8, 255, 0);
            }
            break;
        case 13:
            if (action == 2)
            {
                work->field_4940 = 14;
                camera_800C884C(work, -84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 0;
                camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 26;
                camera_800C884C(work, -98, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            break;
        case 14:
            if (action == 2)
            {
                work->field_4940 = 15;
                camera_800C884C(work, -70, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 13;
                camera_800C884C(work, -98, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 1;
                camera_800C884C(work, -84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 27;
                camera_800C884C(work, -84, 87, 10, 8, 255, 0);
            }
            break;
        case 15:
            if (action == 2)
            {
                work->field_4940 = 16;
                camera_800C884C(work, -56, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 14;
                camera_800C884C(work, -84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 2;
                camera_800C884C(work, -70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 28;
                camera_800C884C(work, -70, 87, 10, 8, 255, 0);
            }
            break;
        case 16:
            if (action == 2)
            {
                work->field_4940 = 17;
                camera_800C884C(work, -42, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 15;
                camera_800C884C(work, -70, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 3;
                camera_800C884C(work, -56, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 29;
                camera_800C884C(work, -56, 87, 10, 8, 255, 0);
            }
            break;
        case 17:
            if (action == 2)
            {
                work->field_4940 = 18;
                camera_800C884C(work, -28, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 16;
                camera_800C884C(work, -56, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 4;
                camera_800C884C(work, -42, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 30;
                camera_800C884C(work, -42, 87, 10, 8, 255, 0);
            }
            break;
        case 18:
            if (action == 2)
            {
                work->field_4940 = 19;
                camera_800C884C(work, -14, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 17;
                camera_800C884C(work, -42, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 5;
                camera_800C884C(work, -28, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 31;
                camera_800C884C(work, -28, 87, 10, 8, 255, 0);
            }
            break;
        case 19:
            if (action == 2)
            {
                work->field_4940 = 20;
                camera_800C884C(work, 0, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 18;
                camera_800C884C(work, -28, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 6;
                camera_800C884C(work, -14, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 32;
                camera_800C884C(work, -14, 87, 10, 8, 255, 0);
            }
            break;
        case 20:
            if (action == 2)
            {
                work->field_4940 = 21;
                camera_800C884C(work, 14, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 19;
                camera_800C884C(work, -14, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 7;
                camera_800C884C(work, 0, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 33;
                camera_800C884C(work, 0, 87, 10, 8, 255, 0);
            }
            break;
        case 21:
            if (action == 2)
            {
                work->field_4940 = 22;
                camera_800C884C(work, 28, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 20;
                camera_800C884C(work, 0, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 8;
                camera_800C884C(work, 14, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 34;
                camera_800C884C(work, 14, 87, 10, 8, 255, 0);
            }
            break;
        case 22:
            if (action == 2)
            {
                work->field_4940 = 23;
                camera_800C884C(work, 42, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 21;
                camera_800C884C(work, 14, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 9;
                camera_800C884C(work, 28, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 35;
                camera_800C884C(work, 28, 87, 10, 8, 255, 0);
            }
            break;
        case 23:
            if (action == 2)
            {
                work->field_4940 = 24;
                camera_800C884C(work, 56, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 22;
                camera_800C884C(work, 28, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 10;
                camera_800C884C(work, 42, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 36;
                camera_800C884C(work, 42, 87, 10, 8, 255, 0);
            }
            break;
        case 24:
            if (action == 2)
            {
                work->field_4940 = 25;
                camera_800C884C(work, 70, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 23;
                camera_800C884C(work, 42, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 11;
                camera_800C884C(work, 56, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 38;
                camera_800C884C(work, 56, 87, 10, 8, 255, 0);
            }
            break;
        case 25:
            if (action == 2)
            {
                work->field_4940 = 40;
                camera_800C884C(work, 84, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 24;
                camera_800C884C(work, 56, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 12;
                camera_800C884C(work, 70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            break;
        case 26:
            if (action == 2)
            {
                work->field_4940 = 27;
                camera_800C884C(work, -84, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 13;
                camera_800C884C(work, -98, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 0;
                camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            break;
        case 27:
            if (action == 2)
            {
                work->field_4940 = 28;
                camera_800C884C(work, -70, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 26;
                camera_800C884C(work, -98, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 14;
                camera_800C884C(work, -84, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 1;
                camera_800C884C(work, -84, 65, 10, 8, 255, 0);
            }
            break;
        case 28:
            if (action == 2)
            {
                work->field_4940 = 29;
                camera_800C884C(work, -56, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 27;
                camera_800C884C(work, -84, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 15;
                camera_800C884C(work, -70, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 2;
                camera_800C884C(work, -70, 65, 10, 8, 255, 0);
            }
            break;
        case 29:
            if (action == 2)
            {
                work->field_4940 = 30;
                camera_800C884C(work, -42, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 28;
                camera_800C884C(work, -70, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 16;
                camera_800C884C(work, -56, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 3;
                camera_800C884C(work, -56, 65, 10, 8, 255, 0);
            }
            break;
        case 30:
            if (action == 2)
            {
                work->field_4940 = 31;
                camera_800C884C(work, -28, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 29;
                camera_800C884C(work, -56, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 17;
                camera_800C884C(work, -42, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 4;
                camera_800C884C(work, -42, 65, 10, 8, 255, 0);
            }
            break;
        case 31:
            if (action == 2)
            {
                work->field_4940 = 32;
                camera_800C884C(work, -14, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 30;
                camera_800C884C(work, -42, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 18;
                camera_800C884C(work, -28, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 5;
                camera_800C884C(work, -28, 65, 10, 8, 255, 0);
            }
            break;
        case 32:
            if (action == 2)
            {
                work->field_4940 = 33;
                camera_800C884C(work, 0, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 31;
                camera_800C884C(work, -28, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 19;
                camera_800C884C(work, -14, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 6;
                camera_800C884C(work, -14, 65, 10, 8, 255, 0);
            }
            break;
        case 33:
            if (action == 2)
            {
                work->field_4940 = 34;
                camera_800C884C(work, 14, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 32;
                camera_800C884C(work, -14, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 20;
                camera_800C884C(work, 0, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 7;
                camera_800C884C(work, 0, 65, 10, 8, 255, 0);
            }
            break;
        case 34:
            if (action == 2)
            {
                work->field_4940 = 35;
                camera_800C884C(work, 28, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 33;
                camera_800C884C(work, 0, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 21;
                camera_800C884C(work, 14, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 8;
                camera_800C884C(work, 14, 65, 10, 8, 255, 0);
            }
            break;
        case 35:
            if (action == 2)
            {
                work->field_4940 = 36;
                camera_800C884C(work, 42, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 34;
                camera_800C884C(work, 14, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 22;
                camera_800C884C(work, 28, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 9;
                camera_800C884C(work, 28, 65, 10, 8, 255, 0);
            }
            break;
        case 36:
            if (action == 2)
            {
                work->field_4940 = 38;
                camera_800C884C(work, 56, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 35;
                camera_800C884C(work, 28, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 23;
                camera_800C884C(work, 42, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 10;
                camera_800C884C(work, 42, 65, 10, 8, 255, 0);
            }
            break;
        case 38:
            if (action == 2)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 36;
                camera_800C884C(work, 42, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 24;
                camera_800C884C(work, 56, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 11;
                camera_800C884C(work, 56, 65, 10, 8, 255, 0);
            }
            break;
        case 37:
            if (action == 2)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 38;
                camera_800C884C(work, 56, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 25;
                camera_800C884C(work, 70, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 12;
                camera_800C884C(work, 70, 65, 10, 8, 255, 0);
            }
            break;
        case 40:
            if (action == 2)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 25;
                camera_800C884C(work, 70, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 39;
                camera_800C884C(work, 84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            break;
        case 39:
            if (action == 2)
            {
                work->field_4940 = 41;
                camera_800C884C(work, 98, 65, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 12;
                camera_800C884C(work, 70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 40;
                camera_800C884C(work, 84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            break;
        case 41:
            if (action == 2)
            {
                work->field_4940 = 43;
                camera_800C884C(work, 121, 65, 9, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 39;
                camera_800C884C(work, 84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            break;
        case 43:
            if (action == 2)
            {
                work->field_4940 = 42;
                camera_800C884C(work, 135, 65, 9, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 41;
                camera_800C884C(work, 98, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            break;
        case 42:
            if (action == 3)
            {
                work->field_4940 = 43;
                camera_800C884C(work, 121, 65, 9, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 2)
            {
                work->field_4940 = 0;
                camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            break;
        case 44:
            if (action == 3)
            {
                work->field_4940 = 40;
                camera_800C884C(work, 84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 42;
                camera_800C884C(work, 135, 65, 9, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            else if (action == 2)
            {
                work->field_4940 = 13;
                camera_800C884C(work, -98, 76, 10, 8, 255, 0);
            }
            break;
        case 45:
            if (action == 3)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 42;
                camera_800C884C(work, 135, 65, 9, 8, 255, 0);
            }
            else if (action == 2)
            {
                work->field_4940 = 26;
                camera_800C884C(work, -98, 87, 10, 8, 255, 0);
            }
            break;
        }
        if (action == 5)
        {
            if (work->field_4960 > 0)
            {
                work->field_4960--;
            }
        }
        else if (action == 4)
        {
            switch (work->field_4940)
            {
            case 44:
                GM_SeSet2(0, 63, 32);
                if (work->field_4934 == 0)
                {
                    work->field_493C = 2;
                }
                else
                {
                    work->field_493C = 4;
                }
                work->field_4938 = 0;
                for (i = 0; i < 16; i++)
                {
                    work->field_494C[i] = work->field_4994[i];
                }
                camera_800C869C(work);
                break;
            case 45:
                GM_SeSet2(0, 63, 33);
                if (work->field_4934 == 0)
                {
                    work->field_493C = 2;
                }
                else
                {
                    work->field_493C = 4;
                }
                work->field_4938 = 0;
                camera_800C869C(work);
                break;
            case 42:
                if (work->field_4964 > work->field_4960)
                {
                    work->field_4960++;
                }
                break;
            case 43:
                if (work->field_4960 > 0)
                {
                    work->field_4960--;
                }
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = (unsigned char)work->field_4940 + 65;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = (unsigned char)work->field_4940 + 65;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
            case 35:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = (unsigned char)work->field_4940 + 22;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = (unsigned char)work->field_4940 + 22;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 36:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 58;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 58;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 37:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 93;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 93;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 38:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 91;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 91;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 39:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 33;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 33;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 40:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 63;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 63;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 41:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 32;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 63, 178);
                    work->field_4994[work->field_4960] = 32;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            }
        }
    }
}

const char camera_a_800D02DC[] = "-";

void camera_800C8AD4(Work *work);
void camera_800CA918(Work *work)
{
    int state = work->field_493C;
    int counter = work->field_4938;
    POLY_FT4 *polys = work->polys2;
    int x, y;
    int *caption;

    switch (state)
    {
    case 0:
        if (counter < 5)
        {
            x = (counter * 183 / 4) - 144;
            setXYWH(&polys[2], x, 90, 112, 12);
            x = (counter * 183 / 4) - 5;
            setXYWH(&polys[3], x, 90, 68, 12);
            x = (counter * 183 / 4) + 90;
            setXYWH(&polys[4], x, 90, 54, 12);
        }
        else if (counter < 9)
        {
            work->field_688[2] = NULL;
            work->field_688[3] = NULL;
            work->field_688[4] = NULL;
            work->field_688[8] = (GV_ACT *)0x400;
            work->field_688[9] = (GV_ACT *)0x400;
            work->field_688[10] = (GV_ACT *)0x400;
            y = 89 - ((counter - 4) * 58 / 4);
            setXYWH(&polys[8], 39, y, 112, 12);
            y = 105 - ((counter - 4) * 58 / 4);
            setXYWH(&polys[9], -104, y, 128, 54);
            setXYWH(&polys[10], 24, y, 128, 54);
        }
        else
        {
            camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            work->field_493C = 1;
            work->field_4940 = 0;
        }
        break;
    case 3:
        if (counter < 5)
        {
            x = (counter * 193 / 4) - 144;
            setXYWH(&polys[16], x, 90, 104, 12);
            x = (counter * 193 / 4) - 42;
            setXYWH(&polys[17], x, 90, 60, 12);
            x = (counter * 193 / 4) + 17;
            setXYWH(&polys[18], x, 90, 84, 12);
            x = (counter * 193 / 4) + 100;
            setXYWH(&polys[19], x, 90, 44, 12);
        }
        else if (counter < 9)
        {
            work->field_688[16] = NULL;
            work->field_688[17] = NULL;
            work->field_688[18] = NULL;
            work->field_688[19] = NULL;
            work->field_688[23] = (GV_ACT *)0x400;
            work->field_688[9] = (GV_ACT *)0x400;
            work->field_688[10] = (GV_ACT *)0x400;
            y = 89 - ((counter - 4) * 58 / 4);
            setXYWH(&polys[23], 49, y, 104, 12);
            y = 105 - ((counter - 4) * 58 / 4);
            setXYWH(&polys[9], -104, y, 128, 54);
            setXYWH(&polys[10], 24, y, 128, 54);
        }
        else
        {
            camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            work->field_493C = 1;
            work->field_4940 = 0;
        }
        break;
    case 1:
        caption = work->field_49A8;
        camera_800C8554(caption, 68, 162, 16);
        camera_800C85B8(caption, 112, 192, 128);
        camera_800C8564((MenuPrim *)&work->field_920, (SELECT_INFO *)caption, work->field_4994);
        MENU_Locate(work->field_4960 * 9 + 68, 167, 16);
        MENU_Color(112, 192, 128);
        MENU_Printf((char *)camera_a_800D02DC);
        camera_800C8AD4(work);
        break;
    case 2:
        if (counter < 5)
        {
            y = 31 + (counter * 58 / 4);
            setXYWH(&polys[8], 39, y, 112, 12);
            y = 47 + (counter * 58 / 4);
            setXYWH(&polys[9], -104, y, 128, 54);
            setXYWH(&polys[10], 24, y, 128, 54);
        }
        else if (counter < 9)
        {
            work->field_688[2] = (GV_ACT *)0x200;
            work->field_688[3] = (GV_ACT *)0x200;
            work->field_688[4] = (GV_ACT *)0x200;
            work->field_688[8] = NULL;
            work->field_688[9] = NULL;
            work->field_688[10] = NULL;
            x = 39 - ((counter - 4) * 183 / 4);
            setXYWH(&polys[2], x, 90, 112, 12);
            x = 178 - ((counter - 4) * 183 / 4);
            setXYWH(&polys[3], x, 90, 68, 12);
            x = 273 - ((counter - 4) * 183 / 4);
            setXYWH(&polys[4], x, 90, 54, 12);
        }
        else
        {
            work->f28 = 3;
            work->f2C = 0;
            work->field_4938 = 0;
            camera_800C86BC(work, -144, 90, 112, 12, 255, 0);
        }
        break;
    case 4:
        if (counter < 5)
        {
            y = 31 + (counter * 58 / 4);
            setXYWH(&polys[23], 49, y, 104, 12);
            y = 47 + (counter * 58 / 4);
            setXYWH(&polys[9], -104, y, 128, 54);
            setXYWH(&polys[10], 24, y, 128, 54);
        }
        else if (counter < 9)
        {
            work->field_688[16] = (GV_ACT *)0x200;
            work->field_688[17] = (GV_ACT *)0x200;
            work->field_688[18] = (GV_ACT *)0x200;
            work->field_688[19] = (GV_ACT *)0x200;
            work->field_688[23] = NULL;
            work->field_688[9] = NULL;
            work->field_688[10] = NULL;
            x = 49 - ((counter - 4) * 193 / 4);
            setXYWH(&polys[16], x, 90, 104, 12);
            x = 151 - ((counter - 4) * 193 / 4);
            setXYWH(&polys[17], x, 90, 60, 12);
            x = 210 - ((counter - 4) * 193 / 4);
            setXYWH(&polys[18], x, 90, 84, 12);
            x = 293 - ((counter - 4) * 193 / 4);
            setXYWH(&polys[19], x, 90, 44, 12);
        }
        else
        {
            work->f28 = 3;
            work->f2C = 3;
            work->field_4938 = 0;
            camera_800C86BC(work, -144, 90, 104, 12, 255, 0);
        }
        break;
    }
}



void camera_800CB024(Work *work)
{
    int press = work->pad->press;
    int held = work->pad->status;
    switch (work->field_4948)
    {
    case 0:
        if (press & PAD_DOWN)
        {
            work->field_4948 = 1;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -143, 65, 10, 8, 255, 0);
        }
        else if (held & PAD_RIGHT)
        {
            if (work->field_4980 < 100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4980++;
            }
        }
        else if (held & PAD_LEFT)
        {
            if (work->field_4980 > -100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4980--;
            }
        }
        else if (held & PAD_R1)
        {
            if (work->field_4980 <= 90)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4980 += 10;
            }
            else if (work->field_4980 < 100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4980 = 100;
            }
        }
        else if (held & PAD_L1)
        {
            if (work->field_4980 >= -90)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4980 -= 10;
            }
            else if (work->field_4980 > -100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4980 = -100;
            }
        }
        break;
    case 1:
        if (press & PAD_DOWN)
        {
            work->field_4948 = 2;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -143, 77, 10, 8, 255, 0);
        }
        else if (press & PAD_UP)
        {
            work->field_4948 = 0;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -143, 53, 10, 8, 255, 0);
        }
        else if (held & PAD_RIGHT)
        {
            if (work->field_4984 < 100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4984++;
            }
        }
        else if (held & PAD_LEFT)
        {
            if (work->field_4984 > -100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4984--;
            }
        }
        else if (held & PAD_R1)
        {
            if (work->field_4984 <= 90)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4984 += 10;
            }
            else if (work->field_4984 < 100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4984 = 100;
            }
        }
        else if (held & PAD_L1)
        {
            if (work->field_4984 >= -90)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4984 -= 10;
            }
            else if (work->field_4984 > -100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4984 = -100;
            }
        }
        break;
    case 2:
        if (press & PAD_DOWN)
        {
            work->field_4948 = 3;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -129, 92, 28, 8, 255, 0);
        }
        else if (press & PAD_UP)
        {
            work->field_4948 = 1;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -143, 65, 10, 8, 255, 0);
        }
        else if (held & PAD_RIGHT)
        {
            if (work->field_4988 < 100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4988++;
            }
        }
        else if (held & PAD_LEFT)
        {
            if (work->field_4988 > -100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4988--;
            }
        }
        else if (held & PAD_R1)
        {
            if (work->field_4988 <= 90)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4988 += 10;
            }
            else if (work->field_4988 < 100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4988 = 100;
            }
        }
        else if (held & PAD_L1)
        {
            if (work->field_4988 >= -90)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4988 -= 10;
            }
            else if (work->field_4988 > -100)
            {
                GM_SeSet2(0, 63, 103);
                work->field_4988 = -100;
            }
        }
        break;
    case 3:
        if (press & PAD_UP)
        {
            work->field_4948 = 2;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -143, 77, 10, 8, 255, 0);
        }
        else if (press & PAD_RIGHT)
        {
            work->field_4948 = 4;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -81, 92, 48, 8, 255, 0);
        }
        break;
    case 4:
        if (press & PAD_UP)
        {
            work->field_4948 = 2;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -143, 77, 10, 8, 255, 0);
        }
        else if (press & PAD_RIGHT)
        {
            work->field_4948 = 5;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -25, 92, 56, 8, 255, 0);
        }
        else if (press & PAD_LEFT)
        {
            work->field_4948 = 3;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -129, 92, 28, 8, 255, 0);
        }
        break;
    case 5:
        if (press & PAD_UP)
        {
            work->field_4948 = 2;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -143, 77, 10, 8, 255, 0);
        }
        else if (press & PAD_LEFT)
        {
            work->field_4948 = 4;
            GM_SeSet2(0, 63, 31);
            camera_800C884C(work, -81, 92, 48, 8, 255, 0);
        }
        break;
    }
    if (press & PAD_CROSS)
    {
        if (work->field_4934 == 0)
            work->field_4944 = 2;
        else
            work->field_4944 = 4;
        work->field_4938 = 0;
        camera_800C869C(work);
        work->field_4980 = work->field_4974;
        work->field_4984 = work->field_4978;
        work->field_4988 = work->field_497C;
        work->field_4968 = (work->field_4980 + 100) * 255 / 200;
        work->field_496C = (work->field_4984 + 100) * 255 / 200;
        work->field_4970 = (work->field_4988 + 100) * 255 / 200;
        GM_SeSet2(0, 63, 33);
    }
    else if (press & PAD_CIRCLE)
    {
        if (work->field_4948 == 3)
        {
            if (work->field_4934 == 0)
                work->field_4944 = 2;
            else
                work->field_4944 = 4;
            work->field_4938 = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 63, 32);
        }
        else if (work->field_4948 == 5)
        {
            if (work->field_4934 == 0)
                work->field_4944 = 2;
            else
                work->field_4944 = 4;
            work->field_4938 = 0;
            camera_800C869C(work);
            work->field_4980 = work->field_4974;
            work->field_4984 = work->field_4978;
            work->field_4988 = work->field_497C;
            work->field_4968 = (work->field_4980 + 100) * 255 / 200;
            work->field_496C = (work->field_4984 + 100) * 255 / 200;
            work->field_4970 = (work->field_4988 + 100) * 255 / 200;
            GM_SeSet2(0, 63, 33);
        }
        else if (work->field_4948 == 4)
        {
            work->field_4980 = 0;
            work->field_4984 = 0;
            work->field_4988 = 0;
            work->field_4968 = (work->field_4980 + 100) * 255 / 200;
            work->field_496C = (work->field_4984 + 100) * 255 / 200;
            work->field_4970 = (work->field_4988 + 100) * 255 / 200;
            GM_SeSet2(0, 63, 32);
        }
    }
}

const char camera_a_800D0314[] = "+";
const char camera_aD_800D0318[] = "%3d";

void camera_800CB8AC(Work *work)
{
    POLY_FT4 *polys;
    POLY_FT4 *sliders;
    int x;
    work->field_4968 = (work->field_4980 + 100) * 255 / 200;
    work->field_496C = (work->field_4984 + 100) * 255 / 200;
    work->field_4970 = (work->field_4988 + 100) * 255 / 200;
    polys = work->polys_lr;
    sliders = work->polys2;
    MENU_Locate(41, 166, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4980 != 0)
    {
        if (work->field_4980 > 0)
        {
            MENU_Printf((char *)camera_a_800D0314);
        }
        else
        {
            MENU_Printf((char *)camera_a_800D02DC);
        }
    }
    MENU_Locate(41, 178, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4984 != 0)
    {
        if (work->field_4984 > 0)
        {
            MENU_Printf((char *)camera_a_800D0314);
        }
        else
        {
            MENU_Printf((char *)camera_a_800D02DC);
        }
    }
    MENU_Locate(41, 190, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4988 != 0)
    {
        if (work->field_4988 > 0)
        {
            MENU_Printf((char *)camera_a_800D0314);
        }
        else
        {
            MENU_Printf((char *)camera_a_800D02DC);
        }
    }
    MENU_Locate(46, 166, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4980 >= 0)
    {
        MENU_Printf((char *)camera_aD_800D0318, work->field_4980);
    }
    else
    {
        MENU_Printf((char *)camera_aD_800D0318, -work->field_4980);
    }
    MENU_Locate(46, 178, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4984 >= 0)
    {
        MENU_Printf((char *)camera_aD_800D0318, work->field_4984);
    }
    else
    {
        MENU_Printf((char *)camera_aD_800D0318, -work->field_4984);
    }
    MENU_Locate(46, 190, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4988 >= 0)
    {
        MENU_Printf((char *)camera_aD_800D0318, work->field_4988);
    }
    else
    {
        MENU_Printf((char *)camera_aD_800D0318, -work->field_4988);
    }
    setRGB0(&polys[0], work->field_4968, work->field_496C, work->field_4970);
    setRGB0(&polys[1], work->field_4968, work->field_496C, work->field_4970);
    setRGB0(&polys[2], work->field_4968, work->field_496C, work->field_4970);
    x = (work->field_4980 + 100) * 88 / 200 - 72;
    setXY4(&sliders[13], x, 52, x + 4, 52, x, 62, x + 4, 62);
    x = (work->field_4984 + 100) * 88 / 200 - 72;
    setXY4(&sliders[14], x, 64, x + 4, 64, x, 74, x + 4, 74);
    x = (work->field_4988 + 100) * 88 / 200 - 72;
    setXY4(&sliders[15], x, 76, x + 4, 76, x, 86, x + 4, 86);
}

extern void camera_800C884C(Work *work, int x, int y, int w, int h, int color, int unused);

void camera_800CBCC8(Work *work)
{
    GV_PAD   *pad   = work->pad;
    int       state = work->field_49BC;
    u_short   press = pad->press;

    switch (state)
    {
    case 0:
        if (press & PAD_RIGHT)
        {
            work->field_49BC = 1;
            camera_800C884C(work, 0x30, 0x5A, 0x26, 0xC, 0xFF, 0);
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            break;
        }
        if (press & PAD_CIRCLE)
        {
            work->field_49B8 = 2;
            work->field_4938 = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, 0xB1);
            break;
        }
        if (press & PAD_CROSS)
        {
            work->field_49B8 = 3;
            work->field_4938 = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        }
        break;
    case 1:
        if (press & PAD_LEFT)
        {
            work->field_49BC = 0;
            camera_800C884C(work, 3, 0x5A, 0x1A, 0xC, 0xFF, 0);
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            break;
        }
        if (press & PAD_CIRCLE)
        {
            work->field_49B8 = 3;
            work->field_4938 = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
            break;
        }
        if (press & PAD_CROSS)
        {
            work->field_49B8 = 3;
            work->field_4938 = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        }
        break;
    }
}
extern Menu_Triangle camera_dword_800C341C;

void camera_800CBDE4(Work *work)
{
    GV_PAD *pad = work->pad;
    int state = work->field_49B8;
    int counter = work->field_4938;
    unsigned short press = pad->press;
    POLY_FT4 *polys = work->polys2;
    int x, y;
    int *caption;

    switch (state)
    {
    case 0:
        if (counter < 5)
        {
            x = -144 - counter * 167 / 4;
            setXYWH(&polys[16], x, 90, 104, 12);
            x = -42 - counter * 167 / 4;
            setXYWH(&polys[17], x, 90, 60, 12);
            x = 17 - counter * 167 / 4;
            setXYWH(&polys[18], x, 90, 84, 12);
        }
        else if (counter < 7)
        {
            work->field_688[25] = (GV_ACT *)0x400;
            work->field_688[20] = (GV_ACT *)0x400;
            work->field_688[21] = (GV_ACT *)0x400;
            work->field_688[16] = NULL;
            work->field_688[17] = NULL;
            work->field_688[18] = NULL;
            y = 90 - (counter - 4) * 15;
            setXYWH(&polys[25], -150, y, 84, 12);
            y = 120 - (counter - 4) * 16;
            setXYWH(&polys[20], -150, y, 144, 14);
            setXYWH(&polys[21], -6, y, 128, 14);
            y = 90 + (counter - 4) * 16;
            setXYWH(&polys[19], 100, y, 44, 12);
        }
        else if (counter == 7)
        {
            work->field_688[19] = NULL;
        }
        else if (counter == 8)
        {
            if (GV_Time % 32 > 10)
            {
                menu_draw_triangle((MenuPrim *)&work->field_920, &camera_dword_800C341C);
            }
            if (!(press & (PAD_CIRCLE | PAD_CROSS)))
            {
                work->field_4938--;
            }
        }
        else if (counter == 9)
        {
            work->field_688[22] = (GV_ACT *)0x400;
            work->field_688[20] = NULL;
            work->field_688[21] = NULL;
            setXYWH(&polys[22], -140, 88, 228, 14);
            work->field_49B8 = 1;
            work->field_49BC = 0;
            camera_800C884C(work, 3, 90, 26, 12, 255, 0);
        }
        MENU_Locate(26, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(work->field_49D4);
        MENU_Locate(75, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(&work->field_49D4[9]);
        caption = work->field_49A8;
        camera_800C8554(caption, 83, 13, 16);
        camera_800C85B8(caption, 86, 137, 116);
        camera_800C8564((MenuPrim *)&work->field_920, (SELECT_INFO *)caption, work->field_494C);
        break;
    case 1:
        MENU_Locate(26, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(work->field_49D4);
        MENU_Locate(75, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(&work->field_49D4[9]);
        caption = work->field_49A8;
        camera_800C8554(caption, 83, 13, 16);
        camera_800C85B8(caption, 86, 137, 116);
        camera_800C8564((MenuPrim *)&work->field_920, (SELECT_INFO *)caption, work->field_494C);
        camera_800CBCC8(work);
        break;
    case 2:
        camera_800C89DC(work);
        break;
    case 3:
        if (counter < 3)
        {
            work->field_688[19] = (GV_ACT *)0x200;
            y = 60 + counter * 15;
            setXYWH(&polys[25], -150, y, 84, 12);
            y = 88 + counter * 16;
            setXYWH(&polys[22], -140, y, 228, 14);
            y = 122 - counter * 16;
            setXYWH(&polys[19], 100, y, 44, 12);
        }
        else if (counter < 7)
        {
            work->field_688[16] = (GV_ACT *)0x200;
            work->field_688[17] = (GV_ACT *)0x200;
            work->field_688[18] = (GV_ACT *)0x200;
            work->field_688[22] = NULL;
            work->field_688[25] = NULL;
            x = -311 + (counter - 2) * 167 / 4;
            setXYWH(&polys[16], x, 90, 104, 12);
            x = -209 + (counter - 2) * 167 / 4;
            setXYWH(&polys[17], x, 90, 60, 12);
            x = -150 + (counter - 2) * 167 / 4;
            setXYWH(&polys[18], x, 90, 84, 12);
        }
        else
        {
            work->f2C = 5;
            work->f28 = 3;
            camera_800C86BC(work, 17, 90, 84, 12, 255, 0);
            work->field_4938 = 0;
        }
        MENU_Locate(26, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(work->field_49D4);
        MENU_Locate(75, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(&work->field_49D4[9]);
        caption = work->field_49A8;
        camera_800C8554(caption, 83, 13, 16);
        camera_800C85B8(caption, 86, 137, 116);
        camera_800C8564((MenuPrim *)&work->field_920, (SELECT_INFO *)caption, work->field_494C);
        break;
    }
}

void camera_800CB024(Work *work);

void camera_800CC3C8(Work *work)
{
    int state = work->field_4944;
    int counter = work->field_4938;
    POLY_FT4 *polys = work->polys2;
    int x, y;

    switch (state)
    {
    case 0:
        if (counter < 5)
        {
            x = -144 - counter * 145 / 4;
            setXYWH(&polys[2], x, 90, 112, 12);
            x = -5 - counter * 145 / 4;
            setXYWH(&polys[3], x, 90, 68, 12);
        }
        else if (counter < 9)
        {
            work->field_688[2] = NULL;
            work->field_688[3] = NULL;
            work->field_688[11] = (GV_ACT *)0x400;
            work->field_688[12] = (GV_ACT *)0x400;
            y = 90 - (counter - 4) * 70 / 4;
            setXYWH(&polys[11], -150, y, 68, 12);
            y = 106 - (counter - 4) * 70 / 4;
            setXYWH(&polys[12], -150, y, 188, 66);
            y = 90 + (counter - 4) * 70 / 4;
            setXYWH(&polys[4], 90, y, 54, 12);
        }
        else
        {
            work->field_688[4] = NULL;
            work->field_688[13] = (GV_ACT *)0x200;
            work->field_688[14] = (GV_ACT *)0x200;
            work->field_688[15] = (GV_ACT *)0x200;
            x = (work->field_4980 + 100) * 88 / 200 - 72;
            setXYWH(&polys[13], x, 52, 4, 10);
            x = (work->field_4984 + 100) * 88 / 200 - 72;
            setXYWH(&polys[14], x, 64, 4, 10);
            x = (work->field_4988 + 100) * 88 / 200 - 72;
            setXYWH(&polys[15], x, 76, 4, 10);
            camera_800C884C(work, -143, 53, 10, 8, 255, 0);
            work->field_4944 = 1;
            work->field_4948 = 0;
        }
        break;
    case 3:
        if (counter < 5)
        {
            x = -144 - counter * 27;
            setXYWH(&polys[16], x, 90, 104, 12);
            x = -42 - counter * 27;
            setXYWH(&polys[17], x, 90, 60, 12);
        }
        else if (counter < 9)
        {
            work->field_688[16] = NULL;
            work->field_688[17] = NULL;
            work->field_688[24] = (GV_ACT *)0x400;
            work->field_688[12] = (GV_ACT *)0x400;
            y = 90 - (counter - 4) * 70 / 4;
            setXYWH(&polys[24], -150, y, 60, 12);
            y = 106 - (counter - 4) * 70 / 4;
            setXYWH(&polys[12], -150, y, 188, 66);
            y = 90 + (counter - 4) * 70 / 4;
            setXYWH(&polys[18], 17, y, 84, 12);
            y = 90 + (counter - 4) * 70 / 4;
            setXYWH(&polys[19], 100, y, 44, 12);
        }
        else
        {
            work->field_688[18] = NULL;
            work->field_688[19] = NULL;
            work->field_688[13] = (GV_ACT *)0x200;
            work->field_688[14] = (GV_ACT *)0x200;
            work->field_688[15] = (GV_ACT *)0x200;
            x = (work->field_4980 + 100) * 88 / 200 - 72;
            setXYWH(&polys[13], x, 52, 4, 10);
            x = (work->field_4984 + 100) * 88 / 200 - 72;
            setXYWH(&polys[14], x, 64, 4, 10);
            x = (work->field_4988 + 100) * 88 / 200 - 72;
            setXYWH(&polys[15], x, 76, 4, 10);
            camera_800C884C(work, -143, 53, 10, 8, 255, 0);
            work->field_4944 = 1;
            work->field_4948 = 0;
        }
        break;
    case 1:
        camera_800CB024(work);
        camera_800CB8AC(work);
        break;
    case 2:
        if (counter < 5)
        {
            work->field_688[4] = (GV_ACT *)0x200;
            work->field_688[13] = NULL;
            work->field_688[14] = NULL;
            work->field_688[15] = NULL;
            y = 20 + counter * 70 / 4;
            setXYWH(&polys[11], -150, y, 68, 12);
            y = 36 + counter * 70 / 4;
            setXYWH(&polys[12], -150, y, 188, 66);
            y = 160 - counter * 70 / 4;
            setXYWH(&polys[4], 90, y, 54, 12);
        }
        else if (counter < 9)
        {
            work->field_688[2] = (GV_ACT *)0x200;
            work->field_688[3] = (GV_ACT *)0x200;
            work->field_688[11] = NULL;
            work->field_688[12] = NULL;
            x = -289 + (counter - 4) * 145 / 4;
            setXYWH(&polys[2], x, 90, 112, 12);
            x = -150 + (counter - 4) * 145 / 4;
            setXYWH(&polys[3], x, 90, 68, 12);
        }
        else
        {
            work->f28 = 3;
            work->f2C = 1;
            work->field_4938 = 0;
            camera_800C86BC(work, -5, 90, 68, 12, 255, 0);
        }
        break;
    case 4:
        if (counter < 5)
        {
            work->field_688[18] = (GV_ACT *)0x200;
            work->field_688[19] = (GV_ACT *)0x200;
            work->field_688[13] = NULL;
            work->field_688[14] = NULL;
            work->field_688[15] = NULL;
            y = 20 + counter * 70 / 4;
            setXYWH(&polys[24], -150, y, 60, 12);
            y = 36 + counter * 70 / 4;
            setXYWH(&polys[12], -150, y, 188, 66);
            y = 160 - counter * 70 / 4;
            setXYWH(&polys[18], 17, y, 84, 12);
            y = 160 - counter * 70 / 4;
            setXYWH(&polys[19], 100, y, 44, 12);
        }
        else if (counter < 9)
        {
            work->field_688[16] = (GV_ACT *)0x200;
            work->field_688[17] = (GV_ACT *)0x200;
            work->field_688[24] = NULL;
            work->field_688[12] = NULL;
            x = -252 + (counter - 4) * 27;
            setXYWH(&polys[16], x, 90, 104, 12);
            x = -150 + (counter - 4) * 27;
            setXYWH(&polys[17], x, 90, 60, 12);
        }
        else
        {
            work->f28 = 3;
            work->f2C = 4;
            work->field_4938 = 0;
            camera_800C86BC(work, -42, 90, 60, 12, 255, 0);
        }
        break;
    }
}

void camera_800CCBB0(Work *work)
{
    int i;
    unsigned short press = work->pad->press;

    if (press & PAD_CROSS)
    {
        if (work->f49E0)
        {
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
            work->f28 = 7;
            work->field_498C = 0;
            work->field_4938 = 0;
            camera_800C864C(work);
        }
        else
        {
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
            work->f28 = 0;
            camera_800C864C(work);
            work->field_4938 = 0;
            GV_FreeMemory(2, (void *)camera_dword_800D0704);
            camera_800C82EC();
        }
    }
    else if (press & PAD_CIRCLE)
    {
        switch (work->f2C)
        {
        case 0:
            GM_SeSet2(0, 0x3F, 0x20);
            work->f28 = 4;
            work->field_493C = 0;
            work->field_4938 = 0;
            work->field_4960 = 0;
            for (i = 0; i < 16; i++)
            {
                work->field_4994[i] = work->field_494C[i];
            }
            camera_800C869C(work);
            work->f49E0 = 1;
            break;
        case 1:
            GM_SeSet2(0, 0x3F, 0x20);
            work->f28 = 5;
            work->field_4944 = 0;
            work->field_4938 = 0;
            camera_800C869C(work);
            work->f49E0 = 1;
            work->field_4968 = (work->field_4980 + 100) * 255 / 200;
            work->field_496C = (work->field_4984 + 100) * 255 / 200;
            work->field_4970 = (work->field_4988 + 100) * 255 / 200;
            work->field_4974 = work->field_4980;
            work->field_4978 = work->field_4984;
            work->field_497C = work->field_4988;
            break;
        case 2:
            if (work->f49E0)
            {
                GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
                work->f28 = 7;
                work->field_498C = 0;
                work->field_4938 = 0;
                camera_800C864C(work);
            }
            else
            {
                GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
                work->f28 = 0;
                camera_800C864C(work);
                work->field_4938 = 0;
                GV_FreeMemory(2, (void *)camera_dword_800D0704);
                camera_800C82EC();
            }
            break;
        case 3:
            GM_SeSet2(0, 0x3F, 0x20);
            work->f28 = 4;
            work->field_493C = 3;
            work->field_4938 = 0;
            work->field_4960 = 0;
            for (i = 0; i < 16; i++)
            {
                work->field_4994[i] = work->field_494C[i];
            }
            camera_800C869C(work);
            work->f49E0 = 1;
            break;
        case 4:
            GM_SeSet2(0, 0x3F, 0x20);
            work->f28 = 5;
            work->field_4944 = 3;
            work->field_4938 = 0;
            camera_800C869C(work);
            work->f49E0 = 1;
            work->field_4968 = (work->field_4980 + 100) * 255 / 200;
            work->field_496C = (work->field_4984 + 100) * 255 / 200;
            work->field_4970 = (work->field_4988 + 100) * 255 / 200;
            work->field_4974 = work->field_4980;
            work->field_4978 = work->field_4984;
            work->field_497C = work->field_4988;
            break;
        case 5:
            GM_SeSet2(0, 0x3F, 0x20);
            work->f28 = 6;
            work->field_49B8 = 0;
            work->field_4938 = 0;
            camera_800C869C(work);
            work->f49E0 = 1;
            break;
        case 6:
            if (work->f49E0)
            {
                GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
                work->f28 = 7;
                work->field_498C = 0;
                work->field_4938 = 0;
                camera_800C864C(work);
            }
            else
            {
                GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
                work->f28 = 0;
                camera_800C864C(work);
                work->field_4938 = 0;
                GV_FreeMemory(2, (void *)camera_dword_800D0704);
                camera_800C82EC();
            }
            break;
        }
    }
    else if (press & PAD_LEFT)
    {
        switch (work->f2C)
        {
        case 2:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 1;
            camera_800C86BC(work, -5, 90, 68, 12, 255, 0);
            break;
        case 1:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 0;
            camera_800C86BC(work, -144, 90, 112, 12, 255, 0);
            break;
        case 4:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 3;
            camera_800C86BC(work, -144, 90, 104, 12, 255, 0);
            break;
        case 5:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 4;
            camera_800C86BC(work, -42, 90, 60, 12, 255, 0);
            break;
        case 6:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 5;
            camera_800C86BC(work, 17, 90, 84, 12, 255, 0);
            break;
        }
    }
    else if (press & PAD_RIGHT)
    {
        switch (work->f2C)
        {
        case 0:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 1;
            camera_800C86BC(work, -5, 90, 68, 12, 255, 0);
            break;
        case 1:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 2;
            camera_800C86BC(work, 90, 90, 54, 12, 255, 0);
            break;
        case 3:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 4;
            camera_800C86BC(work, -42, 90, 60, 12, 255, 0);
            break;
        case 4:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 5;
            camera_800C86BC(work, 17, 90, 84, 12, 255, 0);
            break;
        case 5:
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            work->f2C = 6;
            camera_800C86BC(work, 100, 90, 44, 12, 255, 0);
            break;
        }
    }
}

const char camera_dword_800D0384[] = {0x82, 0xb, 0xd0, 0x6};
const char camera_dword_800D0388[] = {0x82, ')', 0x81, 0xc};
const char camera_dword_800D038C[] = {0x90, '4', 0x81, '$'};
const char camera_dword_800D0390[] = {0x81, 0xb, 0x81, 'J'};
const char camera_dword_800D0394[] = {0x81, '>', 0x81, 0x1b};
const char camera_dword_800D0398[] = {0x81, 'S', 0xd0, 0x3};
const char camera_dword_800D039C[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800D03A0[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800D03A4[] = {0x82, '6', 0x90, 0xcd};
const char camera_dword_800D03A8[] = {0x81, '+', 0x82, 0x8};
const char camera_dword_800D03AC[] = {0x82, 'I', 0xd0, 0x6};
const char camera_dword_800D03B0[] = {0x81, 0xc, 0x90, '~'};
const char camera_dword_800D03B4[] = {0x90, 0xca, 0x81, 0x17};
const char camera_dword_800D03B8[] = {0x81, '>', 0x81, 0x17};
const char camera_dword_800D03BC[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800D03C0[] = {0x0, 0x0, 0x0, 0x0};
const char camera_aSsss_800D03C4[] = "%s%s%s%s";
const char camera_dword_800D03D0[] = {0x82, 'l', 0x82, 'f'};
const char camera_dword_800D03D4[] = {0x82, 'r', 0x0, 0x0};
const char camera_dword_800D03D8[] = {0x8e, 0xca, 0x90, '^'};
const char camera_dword_800D03DC[] = {0x82, 'm', 0x82, 0x8f};
const char camera_dword_800D03E0[] = {0x81, 'D', 0x0, 0x0};
const char camera_aResx_800D03E4[] = "res = %x\n";
const char camera_aS_800D03F0[] = "%s\n";
const char camera_aFind_800D03F4[] = "find!\n";
const char camera_aPhaseischangedbutdatafind_800D03FC[] = "phase is changed but data find\n";
const char camera_aPhaseischanged_800D041C[] = "phase is changed\n";
const char camera_aPhaseisnotchanged_800D0430[] = "phase is not changed\n";
const char camera_aSavedatadelete_800D0448[] = "save data delete\n";
const char camera_aDeletesuccess_800D045C[] = "delete success\n";
const char camera_aNewmemdataget_800D046C[] = "new memdata get\n";
const char camera_aDeletefail_800D0480[] = "delete fail\n";
const char camera_aNewdatacreate_800D0490[] = "new data create\n";
const char camera_aNewdatawrite_800D04A4[] = "new data write\n";
const char camera_aNewdatawriteok_800D04B4[] = "new data write ok\n";
const char camera_dword_800D04C8[] = {0x0, 0x0, 0x0, 0x0};

void camera_800CD0A0(MenuPrim *prim, int x, int y, int w, int h)
{
    TILE *pTile;

    _NEW_PRIM(pTile, prim);
    LSTORE(0x72A452, &pTile->r0);
    setTile(pTile);
    pTile->x0 = x;
    pTile->y0 = y;
    pTile->w = w;
    pTile->h = h;
    setSemiTrans(pTile, 0);
    addPrim(prim->ot, pTile);

    radio_draw_face_frame(prim, x, y, w, h);
    radio_draw_face_frame(prim, x, y, w, h);
}
void camera_800CD198(Work *work)
{
    int press = work->pad->press;
    int offset;

    switch (work->field_498C)
    {
    case 0:
        if (work->field_4938 < 5)
        {
            MENU_Locate(100, 90, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            camera_800CD0A0((MenuPrim *)&work->field_920, 92, 85, 130, 15);
        }
        else if (work->field_4938 < 10)
        {
            MENU_Locate(100, 90 - (work->field_4938 - 4) * 8, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            camera_800CD0A0((MenuPrim *)&work->field_920, 92, 85, 130, 15);
        }
        else if (work->field_4938 == 10)
        {
            MENU_Locate(100, 50, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            MENU_Locate(100, 105, 16);
            MENU_Color(46, 72, 61);
            MENU_Printf(camera_aYes_800D0094);
            MENU_Locate(200, 105, 16);
            MENU_Color(192, 192, 192);
            MENU_Printf(camera_aNo_800D0090);
            camera_800CD0A0((MenuPrim *)&work->field_920, 92, 85, 130, 15);
        }
        else if (work->field_4938 < 14)
        {
            MENU_Locate(100, 50, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            MENU_Locate(100, 105, 16);
            MENU_Color(46, 72, 61);
            MENU_Printf(camera_aYes_800D0094);
            MENU_Locate(200, 105, 16);
            MENU_Color(192, 192, 192);
            MENU_Printf(camera_aNo_800D0090);
            offset = work->field_4938 - 10;
            camera_800CD0A0((MenuPrim *)&work->field_920, 92 + offset * 32, 85 + offset * 5, 130 - offset * 30, 15);
        }
        else
        {
            work->field_498C = 2;
            MENU_Locate(100, 50, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            MENU_Locate(100, 105, 16);
            MENU_Color(46, 72, 61);
            MENU_Printf(camera_aYes_800D0094);
            MENU_Locate(200, 105, 16);
            MENU_Color(192, 192, 192);
            MENU_Printf(camera_aNo_800D0090);
            camera_800CD0A0((MenuPrim *)&work->field_920, 188, 100, 40, 15);
            drawCaption_800C5EB4(&work->u700.field_700, work->f49E4);
            work->field_49D0 = 3;
        }
        break;
    case 1: {
        DR_TPAGE *tpage;
        MENU_Locate(100, 50, 16);
        MENU_Color(86, 137, 116);
        MENU_Printf(camera_aOverwriteok_800CFF2C);
        MENU_Locate(100, 105, 16);
        MENU_Color(192, 192, 192);
        MENU_Printf(camera_aYes_800D0094);
        MENU_Locate(200, 105, 16);
        MENU_Color(46, 72, 61);
        MENU_Printf(camera_aNo_800D0090);
        camera_800CD0A0((MenuPrim *)&work->field_920, 92, 100, 40, 15);
        camera_800C6054(&work->u700.field_700, work->field_924_mOrderingTable, NULL);
        _NEW_PRIM(tpage, work->u700.field_700.prim);
        tpage->code[0] = 0xE100023F;
        setlen(tpage, 1);
        addPrim(work->field_924_mOrderingTable, tpage);
        if (press & PAD_RIGHT)
        {
            work->field_498C = 2;
            GM_SeSet2(0, 63, 31);
        }
        else if (press & PAD_CIRCLE)
        {
            work->f28 = 8;
            work->field_49C8 = 0;
            GM_SeSet2(0, 63, 32);
        }
        else if (press & PAD_CROSS)
        {
            GM_SeSet2(0, 63, 33);
            work->f28 = 0;
            GV_FreeMemory(2, (void *)camera_dword_800D0704);
            camera_800C82EC();
        }
        break;
    }
    case 2: {
        DR_TPAGE *tpage;
        MENU_Locate(100, 50, 16);
        MENU_Color(86, 137, 116);
        MENU_Printf(camera_aOverwriteok_800CFF2C);
        MENU_Locate(100, 105, 16);
        MENU_Color(46, 72, 61);
        MENU_Printf(camera_aYes_800D0094);
        MENU_Locate(200, 105, 16);
        MENU_Color(192, 192, 192);
        MENU_Printf(camera_aNo_800D0090);
        camera_800CD0A0((MenuPrim *)&work->field_920, 188, 100, 40, 15);
        camera_800C6054(&work->u700.field_700, work->field_924_mOrderingTable, NULL);
        _NEW_PRIM(tpage, work->u700.field_700.prim);
        tpage->code[0] = 0xE100023F;
        setlen(tpage, 1);
        addPrim(work->field_924_mOrderingTable, tpage);
        if (press & PAD_LEFT)
        {
            work->field_498C = 1;
            GM_SeSet2(0, 63, 31);
        }
        else if (press & PAD_CIRCLE)
        {
            GM_SeSet2(0, 63, 33);
            work->f28 = 0;
            GV_FreeMemory(2, (void *)camera_dword_800D0704);
            camera_800C82EC();
        }
        else if (press & PAD_CROSS)
        {
            GM_SeSet2(0, 63, 33);
            work->f28 = 0;
            GV_FreeMemory(2, (void *)camera_dword_800D0704);
            camera_800C82EC();
        }
        break;
    }
    }
}

void camera_800CD790(Work *work);
extern const char camera_aSsss_800D03C4[];
extern const char camera_dword_800D03D0[];
extern const char camera_dword_800D03D8[];

void camera_800CD790(Work *work)
{
    char header[256];
    char title[64];
    char name[40];
    unsigned int packed;
    char *title_bytes;
    char *dst;
    char *file;
    unsigned int value;
    int i;
    unsigned char c;
    int lead;

    file = (char *)camera_dword_800D0704;
    memcpy(header, file, 256);
    name[0] = 0x82;
    name[1] = work->field_4990 / 10 + 0x4F;
    name[2] = 0x82;
    name[3] = work->field_4990 % 10 + 0x4F;
    name[4] = 0x81;
    name[5] = 0x40;
    for (i = 0; i <= work->field_4964; i++)
    {
        c = work->field_494C[i];
        if (c == ' ')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x40;
        }
        else if (c == ':')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x46;
        }
        else if (c == '?')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x48;
        }
        else if (c == '!')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x49;
        }
        else if (c == '[')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x6D;
        }
        else if (c == ']')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x6E;
        }
        else
        {
            lead = 0x82;
            name[i * 2 + 6] = lead;
            name[i * 2 + 7] = c + 0x1F;
        }
    }
    name[i * 2 + 6] = 0;
    sprintf(title, (char *)camera_aSsss_800D03C4, camera_dword_800D03D0,
            camera_dword_800D011C, camera_dword_800D03D8, name);
    title[6] = 0x81;
    title_bytes = title;
    title[7] = 0xE7;
    for (i = 0; i < 64; i++)
    {
        dst = &header[i];
        c = title_bytes[i];
        value = c;
        dst[4] = value;
    }
    GV_CopyMemory(header, file, 256);
    {
        unsigned char r, g, b;
        r = work->field_4980 - 128;
        g = work->field_4984 - 128;
        b = work->field_4988 - 128;
        packed = ((unsigned int)b << 24) | (g << 16) | (r << 8) | (unsigned char)work->field_4934;
    }
    file += 256;
    GV_CopyMemory(&packed, file, 4);
}

extern const char camera_aResx_800D03E4[];
extern const char camera_aS_800D03F0[];
extern const char camera_aFind_800D03F4[];
extern const char camera_aPhaseischangedbutdatafind_800D03FC[];
extern const char camera_aPhaseischanged_800D041C[];
extern const char camera_aPhaseisnotchanged_800D0430[];
extern const char camera_aOverwriteok_800CFF2C[];
extern const char camera_aNo_800D0090[];
extern const char camera_aYes_800D0094[];
extern const char camera_aSavedatadelete_800D0448[];
extern const char camera_aDeletesuccess_800D045C[];
extern const char camera_aNewmemdataget_800D046C[];
extern const char camera_aDeletefail_800D0480[];
extern const char camera_aNewdatacreate_800D0490[];
extern const char camera_aNewdatawrite_800D04A4[];
extern const char camera_aNewdatawriteok_800D04B4[];
extern char *camera_dword_800C3928;
extern char *camera_dword_800C3914[];

void camera_800CDAB4(Work *work)
{
    int ret;
    int i;
    int j;
    int found;
    int diff;
    int status;
    long st;
    int phase;
    char *ref;

    ret = memcard_check(*(unsigned char *)&camera_dword_800D0708);
    printf((char *)camera_aResx_800D03E4, ret);
    if (ret & 0x1000000)
    {
        i = 0;
        work->field_49CC = memcard_get_files(*(unsigned char *)&camera_dword_800D0708);
        found = i;
        if (work->field_49CC->file_count != 0)
        {
            do
            {
                printf((char *)camera_aS_800D03F0, work->field_49CC->files[i].name);
                diff = 0;
                for (j = 0; j < 24; j++)
                {
                    if (work->field_49CC->files[i].name[j] != (ref = (char *)&camera_dword_800D0710)[j])
                    {
                        diff = 1;
                    }
                }
                if (diff == 0)
                {
                    printf((char *)camera_aFind_800D03F4);
                    found = 1;
                }
                i++;
            } while (i < work->field_49CC->file_count);
        }
        if (found)
        {
            work->field_49C8 = 1;
            printf((char *)camera_aPhaseischangedbutdatafind_800D03FC);
        }
        else if (work->field_49CC) /* branch duplicated to match */
        {
            work->field_49C8 = 5;
            work->field_4938 = 0;
            printf((char *)camera_aPhaseischanged_800D041C);
            drawCaption_800C5EB4(&work->u700.field_700, camera_dword_800C3928);
            work->field_49D0 = 3;
        }
        else
        {
            work->field_49C8 = 5;
            work->field_4938 = 0;
            printf((char *)camera_aPhaseischanged_800D041C);
            drawCaption_800C5EB4(&work->u700.field_700, camera_dword_800C3928);
            work->field_49D0 = 3;
        }
    }
    else if (ret != 0)
    {
        printf((char *)camera_aPhaseischanged_800D041C);
        status = ret;
        status = status & 0xFF;
        phase = 3;
        st = status;
        if (st == phase || st == 0x80000000 || st == 1)
        {
            work->field_49C8 = 5;
            work->field_4938 = 0;
            drawCaption_800C5EB4(&work->u700.field_700, camera_dword_800C3914[1]);
            work->field_49D0 = phase;
        }
    }
    else
    {
        work->field_49C8 = 1;
        printf((char *)camera_aPhaseisnotchanged_800D0430);
    }
}
void camera_800CDCA4(Work *work)
{
    int       state;
    MEM_CARD *files;

    MENU_Locate(100, 50, 16);
    MENU_Color(86, 137, 116);
    MENU_Printf((char *)camera_aOverwriteok_800CFF2C);

    MENU_Locate(100, 105, 16);
    MENU_Color(192, 192, 192);
    MENU_Printf((char *)camera_aYes_800D0094);

    MENU_Locate(200, 105, 16);
    MENU_Color(46, 72, 61);
    MENU_Printf((char *)camera_aNo_800D0090);

    camera_800CD0A0((MenuPrim *)((char *)work + 0x920), 92, 100, 40, 15);

    state = *(int *)((char *)work + 0x49C8);
    switch (state)
    {
    case 0:
        drawCaption_800C5EB4((MenuWork *)((char *)work + 0x700), camera_dword_800C3914[0]);
        *(int *)((char *)work + 0x49D0) = 1;
        camera_800CDAB4(work);
        break;

    case 1:
        printf((char *)camera_aSavedatadelete_800D0448);
        if (memcard_delete((unsigned char)camera_dword_800D0708, camera_dword_800D0710) != 0)
        {
            printf((char *)camera_aDeletesuccess_800D045C);
            printf((char *)camera_aNewmemdataget_800D046C);
            *(MEM_CARD **)((char *)work + 0x49CC) = memcard_get_files((unsigned char)camera_dword_800D0708);
            *(int *)((char *)work + 0x49C8) = 2;
        }
        else
        {
            printf((char *)camera_aDeletefail_800D0480);
            drawCaption_800C5EB4((MenuWork *)((char *)work + 0x700), camera_dword_800C3914[1]);
            *(int *)((char *)work + 0x49D0) = 3;
        }
        break;

    case 2:
        printf((char *)camera_aNewdatacreate_800D0490);
        camera_800CD790(work);
        *(int *)((char *)work + 0x49C8) = 3;
        break;

    case 3:
        printf((char *)camera_aNewdatawrite_800D04A4);
        files = *(MEM_CARD **)((char *)work + 0x49CC);
        memcard_write(files->card_idx, camera_dword_800D0710, 0, (char *)camera_dword_800D0704, 0x4000);

        while (memcard_get_status() > 0)
        {
            mts_wait_vbl(2);
        }

        if (memcard_get_status() == 0)
        {
            printf((char *)camera_aNewdatawriteok_800D04B4);
            *(int *)((char *)work + 0x49C8) = 4;
            work->field_4938 = 0;
            drawCaption_800C5EB4((MenuWork *)((char *)work + 0x700), camera_dword_800C3914[2]);
            *(int *)((char *)work + 0x49D0) = 3;
        }
        break;

    case 4:
    case 5:
        if (work->field_4938 >= 30)
        {
            void *buf = (void *)camera_dword_800D0704;
            work->f28 = 0;
            GV_FreeMemory(2, buf);
            camera_800C82EC();
        }
        break;
    }
}
int camera_800C73E4(MenuWork *work, GV_PAD *pad);
void camera_800CD198(Work *work);

void camera_800CDF18(Work *work)
{
    int state = work->f28;
    POLY_FT4 *polys = work->polys2;
    int result, i;
    int *caption;
    DR_TPAGE *tpage;

    switch (state)
    {
    case 0:
        result = camera_800C73E4(&work->u700.field_700, &GV_PadData[2]);
        if (result == 1)
        {
            work->f28 = 9;
        }
        if (result == 2)
        {
            work->f28 = 1;
            work->f49E0 = 0;
            for (i = 0; i < 16; i++)
            {
                work->field_494C[i] = ' ';
                work->field_4994[i] = ' ';
            }
            work->field_494C[16] = 0;
            work->field_4994[16] = 0;
        }
        break;
    case 1:
        camera_800C4394(work);
        work->f28 = 3;
        if (work->field_4934 == 0)
        {
            work->f2C = 0;
            work->field_4938 = 0;
            work->field_688[0] = (GV_ACT *)0x600;
            work->field_688[1] = (GV_ACT *)0x600;
            work->field_688[2] = (GV_ACT *)0x200;
            work->field_688[3] = (GV_ACT *)0x200;
            work->field_688[4] = (GV_ACT *)0x200;
            work->field_688[5] = (GV_ACT *)0x600;
            work->field_688[6] = (GV_ACT *)0x600;
            work->field_688[7] = (GV_ACT *)0x600;
            camera_800C86BC(work, -144, 90, 112, 12, 255, 0);
        }
        else
        {
            work->f2C = 3;
            work->field_4938 = 0;
            work->field_688[0] = (GV_ACT *)0x600;
            work->field_688[1] = (GV_ACT *)0x600;
            work->field_688[16] = (GV_ACT *)0x200;
            work->field_688[17] = (GV_ACT *)0x200;
            work->field_688[18] = (GV_ACT *)0x200;
            work->field_688[19] = (GV_ACT *)0x200;
            work->field_688[5] = (GV_ACT *)0x600;
            work->field_688[6] = (GV_ACT *)0x600;
            work->field_688[7] = (GV_ACT *)0x600;
            camera_800C86BC(work, -144, 90, 104, 12, 255, 0);
            setXYWH(&polys[16], -144, 90, 104, 12);
            setXYWH(&polys[17], -42, 90, 60, 12);
            setXYWH(&polys[18], 17, 90, 84, 12);
            setXYWH(&polys[19], 100, 90, 44, 12);
        }
        break;
    case 3:
        MENU_Locate(26, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(work->field_49D4);
        MENU_Locate(75, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(&work->field_49D4[9]);
        caption = work->field_49A8;
        camera_800C8554(caption, 83, 13, 16);
        camera_800C85B8(caption, 86, 137, 116);
        camera_800C8564((MenuPrim *)&work->field_920, (SELECT_INFO *)caption, work->field_494C);
        camera_800CCBB0(work);
        break;
    case 4:
        MENU_Locate(26, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(work->field_49D4);
        MENU_Locate(75, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(&work->field_49D4[9]);
        caption = work->field_49A8;
        camera_800C8554(caption, 83, 13, 16);
        camera_800C85B8(caption, 86, 137, 116);
        camera_800C8564((MenuPrim *)&work->field_920, (SELECT_INFO *)caption, work->field_494C);
        camera_800CA918(work);
        break;
    case 5:
        MENU_Locate(26, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(work->field_49D4);
        MENU_Locate(75, 14, 0);
        MENU_Color(58, 92, 78);
        MENU_Printf(&work->field_49D4[9]);
        caption = work->field_49A8;
        camera_800C8554(caption, 83, 13, 16);
        camera_800C85B8(caption, 86, 137, 116);
        camera_800C8564((MenuPrim *)&work->field_920, (SELECT_INFO *)caption, work->field_494C);
        camera_800CC3C8(work);
        break;
    case 6:
        camera_800CBDE4(work);
        break;
    case 7:
        camera_800CD198(work);
        break;
    case 8:
        camera_800CDCA4(work);
        if (work->field_49D0 >= 2)
        {
            work->field_49D0--;
        }
        else
        {
            camera_800C6054(&work->u700.field_700, work->field_924_mOrderingTable, NULL);
            _NEW_PRIM(tpage, work->u700.field_700.prim);
            tpage->code[0] = 0xE100023F;
            setlen(tpage, 1);
            addPrim(work->field_924_mOrderingTable, tpage);
        }
        break;
    case 9:
        GCL_ExecProc(work->f20, NULL);
        GV_DestroyActor(&work->actor);
        break;
    }
}


void CameraAct_800CE404(Work *work)
{
    work->field_920 = work->field_92C[GV_Clock];
    work->field_924_mOrderingTable = DG_Chanl(1)->ot[GV_Clock];
    camera_800CDF18(work);
    camera_800C3ED8(work);
    work->field_4938++;
}

void CameraDie_800CE470(Work *work)
{
    GM_FreePrim(work->prim1);
    GM_FreePrim(work->prim2);
    GM_FreePrim(work->prim3);
}

int camera_800CE6EC(Work *work, int where);

void camera_800CE4F8(Work *work, POLY_FT4 *pPoly, int x0, int y0, int x1, int y1, int semiTrans)
{
    setPolyFT4(pPoly);
    setRGB0(pPoly, 128, 128, 128);
    pPoly->x0 = x0;
    pPoly->y0 = y0;
    pPoly->y1 = y0;
    pPoly->x2 = x0;
    pPoly->x1 = x1;
    pPoly->y2 = y1;
    pPoly->x3 = x1;
    pPoly->y3 = y1;
    SetSemiTrans(pPoly, semiTrans);
}

void camera_800CE568(Work *work, int hashCode, POLY_FT4 *pPoly, int x0, int y0, int x1, int y1, int semiTrans, int arg9)
{
    DG_TEX *tex;
    camera_800CE4F8(work, pPoly, x0, y0, x1, y1, semiTrans);
    tex = DG_GetTexture(hashCode);

    if (arg9 == 0)
    {
        int offx, offx2, offx3;
        int offy, offy2;

        offx = tex->off_x;
        offx2 = offx + tex->w;
        offy = tex->off_y;
        offx3 = offx2 + 1;
        offy2 = offy + tex->h + 1;

        setUV4(pPoly, offx, offy, offx3, offy, offx, offy2, offx3, offy2);
        pPoly->tpage = tex->tpage;
        pPoly->clut = tex->clut;
    }

    else if (arg9 == 1)
    {
        int offx, offx2, offx3;
        int offy, offy2;

        offx = tex->off_x;
        offx2 = offx + tex->w;
        offy = tex->off_y;
        offx3 = offx2 + 1;
        offy2 = offy + tex->h;

        setUV4(pPoly, offx, offy, offx3, offy, offx, offy2, offx3, offy2);
        pPoly->tpage = tex->tpage;
        pPoly->clut = tex->clut;
    }

    else if (arg9 == 2)
    {
        int offx, offx2;
        int offy, offy2;

        offx = tex->off_x;
        offx2 = offx + tex->w;
        offy = tex->off_y;
        offy2 = offy + tex->h + 1;

        setUV4(pPoly, offx, offy, offx2, offy, offx, offy2, offx2, offy2);
        pPoly->tpage = tex->tpage;
        pPoly->clut = tex->clut;
    }

    else if (arg9 == 3)
    {
        int offx, offx2;
        int offy, offy2;

        offx = tex->off_x;
        offx2 = offx + tex->w;
        offy = tex->off_y;
        offy2 = offy + tex->h;

        setUV4(pPoly, offx, offy, offx2, offy, offx, offy2, offx2, offy2);
        pPoly->tpage = tex->tpage;
        pPoly->clut = tex->clut;
    }
}

int CameraGetResources_800CE6EC(Work *work, int map)
{
    POLY_FT4 *poly;
    int       i;

    GM_CurrentMap = map;

    work->prim1 = GM_MakePrim(DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 4, NULL, NULL);
    work->prim2 = GM_MakePrim(DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 9, NULL, NULL);
    work->prim3 = GM_MakePrim(DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 26, NULL, NULL);

    for (i = 3; i >= 0; i--)
    {
        work->field_654[i] = 0;
    }

    poly = work->polys;
    i = 0;

    camera_800CE568(work, GV_StrCode("cur_lu"), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->field_664[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cur_ru"), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->field_664[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cur_ld"), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->field_664[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cur_rd"), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->field_664[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cur_u"), poly, 0, 0, 0, 0, 1, 2);
    poly++;
    work->field_664[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cur_d"), poly, 0, 0, 0, 0, 1, 2);
    poly++;
    work->field_664[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cur_l"), poly, 0, 0, 0, 0, 1, 1);
    poly++;
    work->field_664[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cur_r"), poly, 0, 0, 0, 0, 1, 1);
    poly++;
    work->field_664[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cur_c"), poly, 0, 0, 0, 0, 1, 3);
    poly++;
    work->field_664[i] = NULL;
    i++;

    poly = work->polys2;
    i = 0;

    camera_800CE568(work, GV_StrCode("cam_album"), poly, 60, -102, 144, -90, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_frame"), poly, -144, -102, 60, -90, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_name"), poly, -144, 90, -32, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_color"), poly, -5, 90, 63, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_exit"), poly, 90, 90, 144, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_line1"), poly, -144, 84, 144, 86, 0, 2);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_line2"), poly, 142, -90, 146, 86, 0, 1);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_line3"), poly, -146, -90, -142, 86, 0, 1);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_name_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_name_entry_l"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_name_entry_r"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_color_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_color_ad"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_color_cur"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_color_cur"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_color_cur"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_name"), poly, -144, 90, -40, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_color"), poly, -42, 90, 18, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_exor"), poly, 17, 90, 101, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_exit"), poly, 100, 90, 144, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_ji1_l"), poly, -139, 90, 5, 104, 1, 0);
    setRGB0(poly, 192, 192, 192);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_ji1_r"), poly, 5, 90, 133, 104, 1, 0);
    setRGB0(poly, 192, 192, 192);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_ji2"), poly, -139, 90, 89, 104, 1, 0);
    setRGB0(poly, 192, 192, 192);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_name_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_color_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    camera_800CE568(work, GV_StrCode("cam_ex_exor_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->field_688[i] = NULL;
    i++;

    if (GCL_GetOption('e') != NULL)
    {
        work->f20 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->f20 = -1;
    }

    for (i = 0; i <= 0; i++)
    {
        work->f49E4 = GCL_GetString(GCL_NextStr());
    }

    work->pad = &GV_PadData[2];
    work->f28 = 0;

    work->u700.scratch.f720 = &work->field_920;
    work->field_92C[0] = work->u700.scratch.padding4 + 0x210;
    work->field_4938 = 0;
    work->field_92C[1] = work->u700.scratch.padding4 + 0x2210;

    camera_800C85D8();
    camera_800C82EC();

    work->f49E0 = 0;
    return 0;
}

void *NewCamera_800CF388(int name, int where, int argc, char **argv)
{
    Work *work;

    GM_GameStatus |= STATE_ALL_OFF;
    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, CameraAct_800CE404, CameraDie_800CE470, "camera.c");

        if (CameraGetResources_800CE6EC(work, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}
