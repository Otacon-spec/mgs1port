#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

static const SVECTOR c_pos = { -200, 1000, 600, 0 };
static const SVECTOR c_dir = { 5, 0, 100, 0 };
static const SVECTOR c_size = { 400, 1000, 400, 0 };
const int s19a_dword_800E0058 = 0; /* unreferenced, as s03d_dword_800DB560 */

void s03d_800CDE1C(char *work)
{
    SVECTOR rot;
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR size;
    TARGET *target;

    target = (TARGET *)(work + 0x994);
    pos = c_pos;
    dir = c_dir;
    size = c_size;
    GM_SetTarget(target, 4, 2, &size);
    DG_SetPos2((SVECTOR *)(work + 0x20), (SVECTOR *)(work + 0x28));
    DG_RotVector(&dir, &rot, 1);
    GM_SetPowerTarget(target, 0, 2, 0x20, 1, &rot);
    DG_PutVector(&pos, &target->center, 1);
    GM_PowerTarget(target);
}
