#include "common.h"
#include "libgv/libgv.h"
#include "libhzd/libhzd.h"
#include "game/game.h"

typedef struct
{
    char   pad00[0x38];
    short  n_zones;
    short  far_zone;
    short  zones[4];
    char   pad44[0x24];
    MAP   *map;
} ZAKO_COMMAND;

extern ZAKO_COMMAND ZAKO14Command;

void s03d_800D42DC(void)
{
    int      i;
    int      dist1;
    int      dist2;
    int      reset_pos;
    HZD_ZON *zone;
    SVECTOR  svec;

    i = dist1 = reset_pos = 0;

    for (; i < ZAKO14Command.n_zones; i++)
    {
        zone = &ZAKO14Command.map->hzd->def->zones[ZAKO14Command.zones[i]];

        svec.vx = zone->x;
        svec.vy = GM_PlayerPosition.vy;
        svec.vz = zone->z;

        dist2 = GV_DiffVec3(&svec, &GM_PlayerPosition);
        if (dist1 < dist2)
        {
            dist1 = dist2;
            reset_pos = i;
        }
    }

    ZAKO14Command.far_zone = reset_pos;
}
