#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"
#include "libhzd/libhzd.h"

typedef struct
{
    char    pad00[0xBD4];
    SVECTOR start_pos;
    SVECTOR target_pos;
    int     field_BE4;
    int     start_map;
    int     field_BEC;
    int     target_addr;
    int     target_map;
} ZakoWork;

typedef struct
{
    char    pad00[0x28];
    int     target_addr;
    int     target_map;
    SVECTOR target_pos;
} ZAKO_COMMAND;

extern ZAKO_COMMAND ZAKO14Command;
extern SVECTOR      ZAKO14_PlayerPosition;
extern int          ZAKO14_PlayerAddress;
extern int          ZAKO14_PlayerMap;
extern CONTROL     *GM_WhereList[96];
extern SVECTOR      GM_NoisePosition;

void s10a_800CC448(ZakoWork *work)
{
    work->target_addr = work->field_BE4;
    work->target_pos = work->start_pos;
    work->target_map = work->start_map;
}

void s10a_800CC480(ZakoWork *work)
{
    work->target_addr = ZAKO14_PlayerAddress;
    work->target_pos = ZAKO14_PlayerPosition;
    work->target_map = ZAKO14_PlayerMap;
}

void s10a_800CC4C8(ZakoWork *work)
{
    work->target_addr = HZD_GetAddress(GM_WhereList[0]->map->hzd, &GM_NoisePosition, -1);
    work->target_pos = GM_NoisePosition;
    work->target_map = ZAKO14_PlayerMap;
}

void s10a_800CC544(ZakoWork *work)
{
    work->target_addr = ZAKO14Command.target_addr;
    work->target_pos = ZAKO14Command.target_pos;
    work->target_map = ZAKO14Command.target_map;
}
