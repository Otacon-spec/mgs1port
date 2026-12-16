/* s19a_800DE19C.c  —  drumsmke (s17a_800D2500 family) actor slot
 *
 * Stub contains THREE functions:
 *   0x800DE19C  s17a_800D2500  (exec)
 *   0x800DE278  s17a_800D25DC  (destructor)
 *   0x800DE2B4  s17a_800D2618  (initialiser)
 *
 * Field layout (matches source/overlays/s17a/drumsmke.c and the retail
 * displacements: where 0x20, prim 0x24, world 0x2C, parent 0x4C, offset 0x50,
 * flag 0x58, time 0x5C, fade 0x60).
 *
 * 0x800DE56C (s17a_800D28D0) and 0x800DE630 (s17a_800D2994) are drumsmke
 * helpers defined in s19a_800DE3E0.c.
 */

#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern void s17a_800D28D0(void *work);           /* 0x800DE56C s17a_800D28D0 */
extern void s17a_800D2994(void *work, int mode); /* 0x800DE630 s17a_800D2994 */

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

void s17a_800D2500(DrumSmkeWork *work)
{
    GM_CurrentMap = work->where;

    if (work->flag & 1)
    {
        work->world = *work->parent;
    }

    if (work->time > 0)
    {
        s17a_800D2994(work, 1);
    }
    else
    {
        s17a_800D2994(work, 1);
        if (work->fade == 0)
        {
            GV_DestroyActor(&work->actor);
            return;
        }
        work->fade--;
    }

    work->time--;
}

void s17a_800D25DC(DrumSmkeWork *work)
{
    DG_PRIM *prim;

    prim = work->prim;
    if (prim != NULL)
    {
        DG_DequeuePrim(prim);
        DG_FreePrim(prim);
    }
}

int s17a_800D2618(DrumSmkeWork *work, MATRIX *mat, int flag, int time)
{
    work->parent = mat;
    work->where = GM_CurrentMap;
    work->world = *mat;
    work->flag = flag;
    work->time = time;
    s17a_800D28D0(work);
    work->fade = 80;
    return 0;
}
