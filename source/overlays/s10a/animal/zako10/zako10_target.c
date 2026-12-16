#include "game/game.h"
#include "zako10.h"

extern COMMANDER ZAKO14Command;
extern CONTROL  *GM_WhereList[ 96 ];
extern int       s10a_800E4AA0;
extern int       s10a_800E4AA4;
extern SVECTOR   s10a_800E4AA8;

void s10a_800CC448( Work *work )
{
    work->target_addr = work->field_BE8;
    work->target_pos = work->start_pos;
    work->target_map = work->start_map;
}

void s10a_800CC480( Work *work )
{
    work->target_addr = s10a_800E4AA0;
    work->target_pos = s10a_800E4AA8;
    work->target_map = s10a_800E4AA4;
}

void s10a_800CC4C8( Work *work )
{
    work->target_addr = HZD_GetAddress( GM_WhereList[ 0 ]->map->hzd, &GM_NoisePosition, -1 );
    work->target_pos = GM_NoisePosition;
    work->target_map = s10a_800E4AA4;
}

void s10a_800CC544( Work *work )
{
    work->target_addr = ZAKO14Command.target_addr;
    work->target_pos = ZAKO14Command.target_pos;
    work->target_map = ZAKO14Command.target_map;
}
