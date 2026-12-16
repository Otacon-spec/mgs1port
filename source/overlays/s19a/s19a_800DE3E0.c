/* s19a_800DE3E0.c  —  drumsmke / drumfire (s19a stub s19a_800DE3E0.s, 801
 * insns, eleven functions)
 *
 *   0x800DE3E0  s17a_800D2744   drumsmke creator (takes an offset)  [xdef]
 *   0x800DE4AC  <static>        drumsmke InitPacks
 *   0x800DE56C  s17a_800D28D0   drumsmke InitPrim
 *   0x800DE630  s17a_800D2994   drumsmke UpdatePrim
 *   0x800DE964  <static>        drumfire Act
 *   0x800DEA40  <static>        drumfire Die
 *   0x800DEA7C  <static>        drumfire GetResources
 *   0x800DEB04  s17a_800D2E68   drumfire creator
 *   0x800DEBA8  <static>        drumfire InitPacks
 *   0x800DEC60  <static>        drumfire InitPrim
 *   0x800DED24  <static>        drumfire UpdatePrim
 *
 * The drumsmke act / destructor / resource functions live one stub earlier
 * (0x800DE19C / 0x800DE278 / 0x800DE2B4) in source/overlays/s19a/s19a_800DE19C.c;
 * the offset-less drumsmke creator (0x800DE33C) is in s19a_800DE33C.c.
 *
 * Struct layouts (retail displacements):
 *   DrumSmkeWork: actor 0x00, where 0x20, prim 0x24, tex 0x28, world 0x2C,
 *                 parent 0x4C, offset 0x50, flag 0x58, time 0x5C, fade 0x60,
 *                 unk64 0x64, unk68 0x68, verts 0x6C, speeds 0xEC, flags 0x16C
 *                 sizeof == 0x1AC  (GV_NewActor(5, 0x1AC))
 *   DrumFireWork: actor 0x00, map 0x20, prim 0x24, tex 0x28, world 0x2C,
 *                 root 0x4C, field_50 0x50, field_54 0x54, field_58 0x58,
 *                 field_5C 0x5C, field_60 0x60, vertices 0x64, speeds 0xE4
 *                 sizeof == 0x164  (GV_NewActor(5, 0x164))
 *
 * Both blobs are the same code as source/overlays/s17a/drumsmke.c and
 * source/overlays/s17a/drumfire.c (instruction identical), only the function
 * emission order differs: s19a emits the drumsmke creator/InitPacks/InitPrim/
 * UpdatePrim first because s19a_800DE19C.s holds the drumsmke act heads.
 */

#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

#include "strcode.h"
#include "takabe/prim.h"

/* --- drumsmke ---------------------------------------------------------- */

typedef struct _DrumSmkeWork
{
    GV_ACT   actor;
    int      where;
    DG_PRIM *prim;
    DG_TEX  *tex;
    MATRIX   world;
    MATRIX  *parent;
    SVECTOR  offset;
    int      flag;
    int      time;
    int      fade;
    int      unk64;
    int      unk68;
    SVECTOR  verts[16];
    SVECTOR  speeds[16];
    DVECTOR  flags[16];
} DrumSmkeWork;

extern void s17a_800D2500(DrumSmkeWork *work);
extern void s17a_800D25DC(DrumSmkeWork *work);
extern int  s17a_800D2618(DrumSmkeWork *work, MATRIX *mat, int flag, int time);

extern const char s19a_aDrumsmke_800E0410[];

void s17a_800D28D0(DrumSmkeWork *work);
void s17a_800D2994(DrumSmkeWork *work, int mode);

void *s17a_800D2744(MATRIX *mat, SVECTOR *offset, int flag, int time)
{
    DrumSmkeWork *work;

    work = (DrumSmkeWork *)GV_NewActor(5, sizeof(DrumSmkeWork));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (void *)s17a_800D2500,
                         (void *)s17a_800D25DC, s19a_aDrumsmke_800E0410);
        if (s17a_800D2618(work, mat, flag, time) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
        work->offset = *offset;
    }
    return (void *)work;
}

static void SmkeInitPacks(POLY_FT4 *packs, DG_TEX *tex, int n_packs)
{
    int x, y, w, h;

    while (--n_packs != -1)
    {
        setPolyFT4(packs);
        setSemiTrans(packs, 1);

        x = tex->off_x;
        w = tex->w;
        packs->u0 = packs->u2 = x;
        packs->u1 = packs->u3 = x + (w + 1) / 4 - 1;

        y = tex->off_y;
        h = tex->h;
        packs->v0 = packs->v1 = y;
        packs->v2 = packs->v3 = y + (h + 1) / 4 - 1;

        packs->tpage = tex->tpage;
        packs->clut = tex->clut;

        packs->tpage = (packs->tpage & ~0x60) | (2 << 5);

        setRGB0(packs, 0, 0, 0);
        packs++;
    }
}

void s17a_800D28D0(DrumSmkeWork *work)
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    work->tex = tex = DG_GetTexture(PCX_SMOKE);
    work->prim = prim = Takabe_MakeIndividualRect3DPrim(16, work->verts);

    SmkeInitPacks(prim->packs[0], tex, 16);
    SmkeInitPacks(prim->packs[1], tex, 16);

    prim->world = DG_ZeroMatrix;
    prim->raise = 500;
}

void s17a_800D2994(DrumSmkeWork *work, int mode)
{
    DVECTOR  *flag;
    SVECTOR  *vert;
    POLY_FT4 *packs;
    SVECTOR  *speed;
    int       i;
    int       xs, ys;
    int       x, y, w, h;
    int       shade;

    flag = work->flags;
    vert = work->verts;
    packs = work->prim->packs[GV_Clock];
    speed = work->speeds;

    if (mode != 0)
    {
        if (work->unk64 < 0)
        {
            work->flags[work->unk68].vx = work->fade;
            work->flags[work->unk68].vy = GV_RandU(16);

            DG_SetPos(&work->world);
            DG_PutVector(&work->offset, &work->verts[work->unk68], 1);
            work->verts[work->unk68].pad = 750;

            work->speeds[work->unk68].vx = GV_RandS(8);
            work->speeds[work->unk68].vy = GV_RandS(8) + 30;
            work->speeds[work->unk68].vz = GV_RandS(8);

            work->unk64 = 12;
            work->unk68 = (work->unk68 + 1) & 15;
        }
        else
        {
            work->unk64--;
        }
    }

    for (i = 16; i > 0; i--)
    {
        if (flag->vx != 0)
        {
            vert->pad += 5;

            vert->vx += speed->vx;
            vert->vy += speed->vy;
            vert->vz += speed->vz;

            xs = flag->vy & 7;
            ys = flag->vy / 8;

            x = work->tex->off_x;
            w = work->tex->w + 1;
            packs->u0 = packs->u2 = x + (w * xs) / 8;
            packs->u1 = packs->u3 = x + (w * (xs + 1)) / 8 - 1;

            y = work->tex->off_y;
            h = work->tex->h + 1;
            packs->v0 = packs->v1 = y + (h * ys) / 4;
            packs->v2 = packs->v3 = y + (h * (ys + 1)) / 4 - 1;

            if (++flag->vy >= 30)
            {
                flag->vy = 0;
            }

            shade = MIN(flag->vx * 2, 255);
            setRGB0(packs, shade, shade, shade);
            flag->vx--;
        }
        else
        {
            vert->pad = 0;
            setRGB0(packs, 0, 0, 0);
        }

        vert++;
        speed++;
        flag++;
        packs++;
    }
}

/* --- drumfire ---------------------------------------------------------- */

typedef struct _DrumFireWork
{
    GV_ACT   actor;
    int      map;
    DG_PRIM *prim;
    DG_TEX  *tex;
    MATRIX   world;
    MATRIX  *root;
    int      field_50;
    int      field_54;
    int      field_58;
    int      field_5C;
    int      field_60;
    SVECTOR  vertices[16];
    SVECTOR  speeds[16];
} DrumFireWork;

static void FireInitPrim(DrumFireWork *work);
static void FireUpdatePrim(DrumFireWork *work, int arg);

static void FireAct(DrumFireWork *work)
{
    GM_CurrentMap = work->map;

    if (work->field_50 & 1)
    {
        work->world = *work->root;
    }

    if (work->field_54 > 0)
    {
        FireUpdatePrim(work, 1);
    }
    else
    {
        FireUpdatePrim(work, 0);

        if (work->field_58 == 0)
        {
            GV_DestroyActor(&work->actor);
            return;
        }

        work->field_58--;
    }

    work->field_54--;
}

static void FireDie(DrumFireWork *work)
{
    GM_FreePrim(work->prim);
}

static int FireGetResources(DrumFireWork *work, MATRIX *world, int arg2, int arg3)
{
    work->root = world;
    work->map = GM_CurrentMap;
    work->world = *world;

    work->field_50 = arg2;
    work->field_54 = arg3;

    FireInitPrim(work);
    work->field_58 = 40;
    return 0;
}

void *s17a_800D2E68(MATRIX *world, int arg1, int arg2)
{
    DrumFireWork *work;

    work = (DrumFireWork *)GV_NewActor(5, sizeof(DrumFireWork));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, (void *)FireAct, (void *)FireDie,
                         "drumfire.c");

        if (FireGetResources(work, world, arg1, arg2) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }

    return (void *)work;
}

static void FireInitPacks(POLY_FT4 *packs, DG_TEX *tex, int n_packs)
{
    int x, y, w, h;

    while (--n_packs != -1)
    {
        setPolyFT4(packs);
        setSemiTrans(packs, 1);

        x = tex->off_x;
        w = tex->w;
        packs->u0 = packs->u2 = x;
        packs->u1 = packs->u3 = x + (w + 1) / 4 - 1;

        y = tex->off_y;
        h = tex->h;
        packs->v0 = packs->v1 = y;
        packs->v2 = packs->v3 = y + (h + 1) / 4 - 1;

        packs->tpage = tex->tpage;
        packs->clut = tex->clut;

        packs->tpage |= (3 << 5);

        setRGB0(packs, 0, 0, 0);
        packs++;
    }
}

static void FireInitPrim(DrumFireWork *work)
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    tex = work->tex = DG_GetTexture(PCX_FIRE2);
    prim = work->prim = Takabe_MakeIndividualRect3DPrim(16, work->vertices);

    FireInitPacks(prim->packs[0], tex, 16);
    FireInitPacks(prim->packs[1], tex, 16);

    prim->world = DG_ZeroMatrix;
    prim->raise = 1000;
}

static void FireUpdatePrim(DrumFireWork *work, int arg)
{
    SVECTOR  *speed;
    SVECTOR  *vert;
    POLY_FT4 *poly;
    int       i;
    int       b;
    int       t;
    int       x, y, w, h;

    if (arg != 0)
    {
        if (work->field_5C < 0)
        {
            speed = &work->speeds[work->field_60];

            speed->vx = work->field_58;
            speed->vy = 0xFF;
            speed->vz = GV_RandU(0x10);

            vert = &work->vertices[work->field_60];

            vert->vx = work->world.t[0] + GV_RandS(0x100) / 2;
            vert->vz = work->world.t[2] + GV_RandS(0x100) / 2;

            vert->pad = work->field_58 * 20;
            if (vert->pad < 400)
            {
                vert->pad = 400;
            }
            vert->vy = work->world.t[1] + vert->pad;

            work->field_5C = 0xC;
            work->field_60 = (work->field_60 + 1) & 0xF;
        }
        else
        {
            work->field_5C--;
        }
    }

    vert = work->vertices;
    speed = work->speeds;
    poly = work->prim->packs[GV_Clock];

    for (i = 16; i > 0; vert++, speed++, poly++, i--)
    {
        if (speed->vx != 0)
        {
            short f = speed->vz;
            int   c = f & 3;

            t = f / 4;

            x = work->tex->off_x;
            w = work->tex->w + 1;
            poly->u0 = poly->u2 = x + (w * c) / 4;
            poly->u1 = poly->u3 = x + (w * (c + 1)) / 4 - 1;

            y = work->tex->off_y;
            h = work->tex->h + 1;
            poly->v0 = poly->v1 = y + (h * t) / 4;
            poly->v2 = poly->v3 = y + (h * (t + 1)) / 4 - 1;

            if (++speed->vz >= 0x10)
            {
                speed->vz = 0;
            }

            b = speed->vx * 16;
            if (b >= 0x100)
            {
                b = 0xFF;
            }

            if (speed->vy > 0)
            {
                b -= speed->vy;
                if (b < 0)
                {
                    b = 0;
                }
                speed->vy /= 2;
            }

            setRGB0(poly, b, b, b);

            vert->pad -= 0xA;
            if (vert->pad < 400)
            {
                vert->pad = 400;
            }
            if (vert->pad != 400)
            {
                vert->vy -= 0xA;
            }

            speed->vx--;
        }
        else
        {
            vert->pad = 0;
            setRGB0(poly, 0, 0, 0);
        }
    }
}
