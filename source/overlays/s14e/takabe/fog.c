#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"
#include "takabe/thing.h"

extern GM_CameraSystemWork GM_Camera;

void s14e_800D8698(int, int);
void s14e_800D87D0(int);

void FogSortChanl_800D8BB4(DG_CHANL *chanl, int idx);
void FogBoundChanl_800D921C(DG_CHANL *chanl, int idx);
void FogTransChanl_800DA0CC(DG_CHANL *chanl, int idx);
void FogShadeChanl_800DA720(DG_CHANL *chanl, int idx);

extern const char s14e_dword_800DD468[];

/*---------------------------------------------------------------------------*/

typedef struct _Work
{
    GV_ACT       actor;
    int          map;
    int          name;
    int          scale;
    int          f2C;
    DG_CHANLFUNC old_bound;
    DG_CHANLFUNC old_trans;
    DG_CHANLFUNC old_shade;
    DG_CHANLFUNC old_sort;
    int          f40;
} Work;

#define EXEC_LEVEL GV_ACTOR_PREV2

void FogAct_800D8470(Work *work)
{
    int scale;

    GM_CurrentMap = work->map;

    scale = work->scale;
    scale += (255 - scale) * (GM_Camera.zoom - 360) / 3640;
    s14e_800D87D0(scale);
}

void FogDie_800D84DC(Work *work)
{
    DG_SetChanlSystemUnits(DG_BOUND_CHANL, work->old_bound);
    DG_SetChanlSystemUnits(DG_TRANS_CHANL, work->old_trans);
    DG_SetChanlSystemUnits(DG_SHADE_CHANL, work->old_shade);
    DG_SetChanlSystemUnits(DG_SORT_CHANL,  work->old_sort);
}

int FogGetResources_800D852C(Work *work, int name, int map)
{
    int temp_s1;
    int temp_s2;

    work->name = name;

    GM_CurrentMap = map;
    work->map = map;

    temp_s2 = THING_Gcl_GetIntDefault('s', 50);
    temp_s1 = THING_Gcl_GetIntDefault('e', 50);

    work->f2C = THING_Gcl_GetInt('m');

    s14e_800D8698(temp_s2, temp_s1);
    work->scale = temp_s2;

    work->old_bound = DG_SetChanlSystemUnits(DG_BOUND_CHANL, FogBoundChanl_800D921C);
    work->old_trans = DG_SetChanlSystemUnits(DG_TRANS_CHANL, FogTransChanl_800DA0CC);
    work->old_shade = DG_SetChanlSystemUnits(DG_SHADE_CHANL, FogShadeChanl_800DA720);
    work->old_sort  = DG_SetChanlSystemUnits(DG_SORT_CHANL,  FogSortChanl_800D8BB4);
    work->f40 = 1;

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewFog(int name, int map)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, FogAct_800D8470, FogDie_800D84DC, (char *)s14e_dword_800DD468);

        if (FogGetResources_800D852C(work, name, map) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }

    return (void *)work;
}
