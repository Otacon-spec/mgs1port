#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "okajima/stngrnd.h"
#include "okajima/stgfd_io.h"

typedef struct tagINVERSLIGHT
{
    GV_ACT actor;
    int nMap;
    DG_PRIM *prim[8];
    RECT rect[8];
    SVECTOR vec[8];
    int scale[8];
    int life;
    SVECTOR pos;
} INVERSLIGHT, *LPINVERSLIGHT;

static void Act(LPINVERSLIGHT lpAct);
static void Die(LPINVERSLIGHT lpAct);
static void InitVector(LPINVERSLIGHT lpAct, int i, SVECTOR *sxy);

void *NewInverseLight(SVECTOR *pos)
{
    LPINVERSLIGHT lpAct;
    DG_TEX *tex;
    int i;
    int x, y, w, h;
    int x2, y2, w2, h2;
    short params[8][2];
    SVECTOR sxy;
    long p, flag;

    lpAct = GV_NewActor(GV_ACTOR_USER, sizeof(INVERSLIGHT));
    if (lpAct == NULL)
    {
        return NULL;
    }
    GV_SetNamedActor(&lpAct->actor, Act, Die, "inverlt.c");
    lpAct->nMap = GM_CurrentMap;
    lpAct->life = 15;
    lpAct->pos = *pos;
    params[0][0] = 8;
    params[0][1] = 8;
    params[1][0] = 34;
    params[1][1] = 11;
    params[2][0] = 6;
    params[2][1] = 20;
    params[3][0] = 25;
    params[3][1] = 33;
    params[4][0] = 12;
    params[4][1] = 37;
    params[5][0] = 70;
    params[5][1] = 50;
    params[6][0] = 11;
    params[6][1] = -7;
    params[7][0] = 50;
    params[7][1] = -9;
    SetRotMatrix(&DG_Chanl(0)->eye_inv);
    SetTransMatrix(&DG_Chanl(0)->eye_inv);
    RotTransPers(&lpAct->pos, (long *)&sxy, &p, &flag);
    tex = DG_GetTexture(GV_StrCode("refrection6"));
    for (i = 0; i < 8; i++)
    {
        lpAct->rect[i].x = params[i][0] / 2;
        lpAct->rect[i].y = params[i][0] / 2;
        lpAct->rect[i].w = params[i][0];
        lpAct->rect[i].h = params[i][0];
        lpAct->scale[i] = params[i][1];
        InitVector(lpAct, i, &sxy);
        lpAct->prim[i] = GM_MakePrim(DG_PRIM_RECTANGLE | DG_PRIM_ON_CAMERA | DG_PRIM_POLY_FT4, 1, &lpAct->vec[i], &lpAct->rect[i]);
        lpAct->prim[i]->raise = 320;
#define POLY ((POLY_FT4 *)lpAct->prim[i]->packs[0])
        setPolyFT4(&POLY[0]);
        setPolyFT4(&POLY[1]);
        setRGB0(&POLY[0], 30, 30, 30);
        setRGB0(&POLY[1], 25, 25, 25);
        x = tex->off_x;
        w = tex->w;
        y = tex->off_y;
        h = tex->h;
        setUVWH(&POLY[0], x, y, w, h);
        POLY[0].tpage = tex->tpage;
        POLY[0].clut = tex->clut;
        x2 = tex->off_x;
        w2 = tex->w;
        y2 = tex->off_y;
        h2 = tex->h;
        setUVWH(&POLY[1], x2, y2, w2, h2);
        POLY[1].tpage = tex->tpage;
        POLY[1].clut = tex->clut;
        setSemiTrans(&POLY[0], 1);
        setSemiTrans(&POLY[1], 1);
#undef POLY
    }
    return lpAct;
}

#define ACTASSERT(cond)                         \
do {                                            \
    if (cond) {                                 \
        GV_DestroyActor(&lpAct->actor);         \
        return;                                 \
    }                                           \
} while (0)

static void Act(LPINVERSLIGHT lpAct)
{
    SVECTOR sxy;
    long p, flag;
    int i;
    ACTASSERT(lpAct->life <= 0);
    GM_CurrentMap = lpAct->nMap;
    if (lpAct->life == 15)
    {
        AN_Stn_G_Sonic(&lpAct->pos);
        AN_Stn_G_Center(&lpAct->pos);
        NewStnFade();
        sub_800790E8();
    }
    if (lpAct->life == 14)
    {
        sub_8007913C();
    }
    SetRotMatrix(&DG_Chanl(0)->eye_inv);
    SetTransMatrix(&DG_Chanl(0)->eye_inv);
    RotTransPers(&lpAct->pos, (long *)&sxy, &p, &flag);
    for (i = 0; i < 8; i++)
    {
        InitVector(lpAct, i, &sxy);
    }
    lpAct->life--;
}

static void Die(LPINVERSLIGHT lpAct)
{
    int i;
    for (i = 0; i < 8; i++)
    {
        GM_FreePrim(lpAct->prim[i]);
    }
}

static void InitVector(LPINVERSLIGHT lpAct, int i, SVECTOR *sxy)
{
    lpAct->vec[i].vx = sxy->vx - (sxy->vx * lpAct->scale[i]) / 16;
    lpAct->vec[i].vy = sxy->vy - (sxy->vy * lpAct->scale[i]) / 16;
    lpAct->vec[i].vz = 320;
}
