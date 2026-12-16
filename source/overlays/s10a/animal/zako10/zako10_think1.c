#include "game/game.h"
#include "zako10.h"

extern void s10a_800CC4C8( Work *work );
extern void s10a_800CC544( Work *work );
extern void s10a_800CC584( Work *work );
extern void s10a_800CE21C( void );
extern int  NearAsiato( void );

void s10a_800CC5E0( Work *work )
{
    int idx;

    idx = work->next_node + 1;
    if ( idx >= work->n_nodes )
    {
        idx = 0;
    }
    work->next_node = idx;
    work->target_pos = work->nodes[ idx ];
    work->target_addr = HZD_GetAddress( work->control.map->hzd, &work->target_pos, -1 );
    work->target_map = work->start_map;
}

void s10a_800CC668( Work *work )
{
    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->count3 = 0;
    *(short *)&work->padB4C[ 0 ] = 0;
}

void s10a_800CC680( Work *work )
{
    work->think2 = 7;
    work->think3 = 11;
    work->count3 = 0;
}

void s10a_800CC698( Work *work )
{
    if ( work->param.next == 0xFF )
    {
        work->think1 = 1;
        work->think2 = 8;
        work->think3 = 14;
    }
    else
    {
        work->think1 = 1;
        work->think2 = 10;
        work->think3 = 23;
        s10a_800CC584( work );
    }
    work->count3 = 0;
    work->pad.field_4 = 1;
}

void s10a_800CC708( Work *work )
{
    if ( work->param.next == 0xFF )
    {
        s10a_800CC544( work );
    }
    else
    {
        s10a_800CC584( work );
    }
    work->think1 = 1;
    work->think2 = 10;
    work->think3 = 23;
    work->count3 = 0;
    work->pad.field_4 = 1;
}

void s10a_800CC774( Work *work )
{
    if ( work->param.next != 0xFF )
    {
        if ( !HZD_InsideZone( work->control.map->hzd, &work->control.mov, work->param.next ) )
        {
            s10a_800CC584( work );
            work->think1 = 2;
            work->think2 = 11;
            work->count3 = 0;
            work->pad.field_4 = 1;
            return;
        }
        work->think1 = 2;
        work->think2 = 13;
        work->think3 = 24;
        work->think4 = 2;
        work->count3 = 0;
        work->pad.field_4 = 0;
        return;
    }

    if ( work->chase_dis >= 7000 )
    {
        work->think1 = 2;
        work->think2 = 13;
        work->think3 = 24;
        work->think4 = 2;
        work->count3 = 0;
        work->pad.field_4 = 0;
        return;
    }

    s10a_800CC544( work );
    work->think1 = 2;
    work->think2 = 12;
    work->count3 = 0;
    work->pad.field_4 = 1;
}

void s10a_800CC838( Work *work )
{
    work->think2 = 4;
    work->think3 = 4;
    work->count3 = 0;
    work->modetime[ 2 ] = 0;
}

void s10a_800CC850( Work *work )
{
    switch ( GM_NoisePower )
    {
    case 5:
        work->think2 = 1;
        work->think3 = 7;
        break;
    case 200:
    case 255:
        s10a_800CC4C8( work );
        s10a_800CE21C();
        work->think2 = 7;
        work->think3 = 12;
        break;
    case 100:
    default:
        s10a_800CC4C8( work );
        work->think2 = 1;
        work->think3 = 5;
        work->modetime[ 0 ] = 0;
        break;
    }
    work->count3 = 0;
}

void s10a_800CC90C( Work *work )
{
    work->think2 = 2;
    work->think3 = 5;
    work->count3 = 0;
}

void s10a_800CC924( Work *work )
{
    work->think2 = 5;
    work->think3 = 5;
    work->modetime[ 4 ] = NearAsiato();
    work->count3 = 0;
}

int s10a_800CC95C( Work *work )
{
    if ( work->count3 == 0 )
    {
        work->pad.sound = 245;
    }
    else if ( work->count3 >= 33 )
    {
        return 1;
    }
    work->count3++;
    return 0;
}
