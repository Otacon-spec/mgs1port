#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

extern int s19a_800D6698( int a0, int a1 );

int s03d_800D2DBC( Work *work )
{
    SVECTOR  dir;
    HZD_HDL *hzd;
    SVECTOR *pos;
    int      from, to;
    int      addr, addr2, addr3;
    HZD_ZON *zone;
    CONTROL *control;
    int      reach;

    hzd = work->control.map->hzd;

    if ( work->target_map == work->control.map->index )
    {
        pos = &work->target_pos;
        to = work->target_addr;
    }
    else
    {
        pos = &work->target_pos;
        addr = s19a_800D6698( work->control.map->index, work->target_map );
        to = ( addr << 8 ) | addr;

        zone = &hzd->def->zones[ addr ];
        pos->vx = zone->x;
        pos->vy = zone->y;
        pos->vz = zone->z;
    }

    control = &work->control;

    from = work->current_addr = HZD_GetAddress( hzd, &control->mov, work->current_addr );
    reach = HZD_ReachTo( hzd, from, work->next_addr );
    if ( to != work->last_addr || reach <= 0 )
    {
        work->last_addr = to;

        if ( HZD_ReachTo( hzd, from, to ) < 2 )
        {
            if ( work->target_map == work->control.map->index )
            {
                work->next_pos = *pos;
                work->next_addr = to;
                GV_SubVec3( &work->next_pos, &control->mov, &dir );
                work->pad.dir = GV_VecDir2( &dir );
                return -1;
            }

            addr2 = s19a_800D6698( work->target_map, control->map->index );
            control->map = GM_GetMap( work->target_map );

            zone = &control->map->hzd->def->zones[ addr2 ];
            control->mov.vx = zone->x;
            control->mov.vy = zone->y;
            control->mov.vz = zone->z;

            work->current_addr = -1;
            work->last_addr = -1;

            return control->rot.vy;
        }

        addr3 = HZD_Navigate( hzd, from, to, &control->mov );
        zone = &hzd->def->zones[ addr3 ];

        if ( *(int *)((char *)work + 0xBF8) == 4000 )
        {
            work->next_pos.vx = zone->x + 250;
            work->next_pos.vy = zone->y;
            work->next_pos.vz = zone->z + 250;
        }
        else
        {
            work->next_pos.vx = zone->x;
            work->next_pos.vy = zone->y;
            work->next_pos.vz = zone->z;
        }

        work->next_pos.vx = zone->x;
        work->next_pos.vy = zone->y;
        work->next_pos.vz = zone->z;

        work->next_addr = ( addr3 & 0xff ) | ( addr3 & 0xff ) << 8;
    }

    GV_SubVec3( &work->next_pos, &work->control.mov, &dir );

    pos = &dir;
    return GV_VecDir2( pos );
}
