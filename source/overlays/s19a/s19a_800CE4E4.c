#include "common.h"
#include "game/game.h"

extern SVECTOR ZAKO14_ATTACK_FORCE;

void s14e_800C712C(char *work)
{
    TARGET *target;

    target = (TARGET *)(work + 0x904);
    GM_SetPowerTarget(target, 7, 5, 0, 3, &ZAKO14_ATTACK_FORCE);
    GM_MoveTarget(target, (SVECTOR *)(work + 0x20));
    GM_PowerTarget(target);
}
