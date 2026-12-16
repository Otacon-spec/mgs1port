#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "strcode.h"
#include "takabe/thing.h"

typedef struct _Work
{
    GV_ACT actor;
    int map;
    int name;
    int allocated;
    SVECTOR pos;
    HZD_DEF *def;
    HZD_GRP *area;
    HZD_HDL *hzd;
    int n_floors;
    int n_walls;
    HZD_SEG *walls;
    HZD_FLR *floors;
} Work;

static unsigned short mesg_list[] = {HASH_ON2, HASH_OFF2};
void PutHZD_Queue(Work *work, HZD_GRP *area);
void PutHZD_Dequeue(Work *work, HZD_GRP *area);
void PutHZD_Translate(Work *work, HZD_GRP *area);

static void Act(Work *work)
{
    GM_CurrentMap = work->map;
    if (THING_Msg_CheckMessage(work->name, 2, mesg_list) == 1)
    {
        THING_Hzd_800C4874(work->n_walls, work->walls, work->n_floors, work->floors);
        GV_DestroyActor(&work->actor);
    }
}

static void Die(Work *work)
{
    PutHZD_Dequeue(work, work->area);
    if (work->allocated)
    {
        GV_Free(work->walls);
    }
}

static int GetResources(Work *work, int name, int where)
{
    work->map = where;
    GM_CurrentMap = where;
    work->name = name;
    work->hzd = GM_GetMap(work->map)->hzd;
    if (GCL_GetOption('p'))
    {
        work->allocated = 1;
        GCL_StrToSV(GCL_NextStr(), (short *)&work->pos);
    }
    if (GCL_GetOption('h'))
    {
        work->def = GV_GetCache(GV_CacheID(GCL_StrToInt(GCL_NextStr()), 'h'));
        work->area = work->def->groups;
        work->n_walls = work->area->n_walls;
        work->n_floors = work->area->n_floors;
        if (work->allocated)
        {
            work->walls = GV_Malloc(work->n_walls * sizeof(HZD_SEG) + work->n_floors * sizeof(HZD_FLR));
            work->floors = (HZD_FLR *)(work->walls + work->n_walls);
            PutHZD_Translate(work, work->area);
        }
        else
        {
            work->walls = work->area->walls;
            work->floors = work->area->floors;
        }
        PutHZD_Queue(work, work->area);
        return 0;
    }
    return 0;
}

void *NewPutHZD(int name, int where, int argc, char **argv)
{
    Work *work;
    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "puthzd.c");
        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return work;
}

void PutHZD_Queue(Work *work, HZD_GRP *area)
{
    HZD_SEG *wall;
    char *flags_lo;
    char *flags_hi;
    HZD_FLR *floor;
    int i;
    wall = work->walls;
    flags_lo = area->wallsFlags;
    flags_hi = flags_lo + area->n_walls;
    for (i = work->n_walls; i > 0; i--)
    {
        HZD_QueueDynamicSegment2(work->hzd, wall, *flags_lo | (*flags_hi << 8));
        wall++;
        flags_lo++;
        flags_hi++;
    }
    floor = work->floors;
    for (i = work->n_floors; i > 0; i--)
    {
        HZD_QueueDynamicFloor(work->hzd, floor);
        floor++;
    }
}

void PutHZD_Dequeue(Work *work, HZD_GRP *area)
{
    HZD_SEG *wall;
    HZD_FLR *floor;
    int i;
    wall = work->walls;
    for (i = work->n_walls; i > 0; i--)
    {
        HZD_DequeueDynamicSegment(work->hzd, wall);
        wall++;
    }
    floor = work->floors;
    for (i = work->n_floors; i > 0; i--)
    {
        HZD_DequeueDynamicFloor(work->hzd, floor);
        floor++;
    }
}

void PutHZD_Translate(Work *work, HZD_GRP *area)
{
    HZD_SEG *wall, *src_wall;
    HZD_FLR *floor, *src_floor;
    int x, y, z, i;
    src_wall = area->walls;
    wall = work->walls;
    x = work->pos.vx;
    y = work->pos.vy;
    z = work->pos.vz;
    for (i = work->n_walls; i > 0; i--)
    {
        *wall = *src_wall++;
        wall->p1.x += x;
        wall->p1.y += y;
        wall->p1.z += z;
        wall->p2.x += x;
        wall->p2.y += y;
        wall->p2.z += z;
        wall++;
    }
    src_floor = area->floors;
    floor = work->floors;
    for (i = work->n_floors; i > 0; i--)
    {
        *floor = *src_floor++;
        floor->b1.x += x;
        floor->b1.y += y;
        floor->b1.z += z;
        floor->b2.x += x;
        floor->b2.y += y;
        floor->b2.z += z;
        floor->p1.x += x;
        floor->p1.y += y;
        floor->p1.z += z;
        floor->p2.x += x;
        floor->p2.y += y;
        floor->p2.z += z;
        floor->p3.x += x;
        floor->p3.y += y;
        floor->p3.z += z;
        floor->p4.x += x;
        floor->p4.y += y;
        floor->p4.z += z;
        floor++;
    }
}
