#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern SVECTOR  GM_PlayerPosition;
extern CONTROL *GM_PlayerControl;
extern SVECTOR  s19a_dword_800C3628;

void s14e_800C82D0(char *work)
{
    SVECTOR pos;

    *(SVECTOR *)(work + 0x6C) = GM_PlayerControl->rot;
    DG_SetPos2(&GM_PlayerPosition, &GM_PlayerControl->rot);
    DG_PutVector(&s19a_dword_800C3628, &pos, 1);
    GV_SubVec3(&pos, (SVECTOR *)(work + 0x20), (SVECTOR *)(work + 0x64));
}
