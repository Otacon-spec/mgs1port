/* s19a_800D3BE4.c
 *
 * The 0x800D3BE4..0x800D4120 blob is the zako19 think-helper bank:
 * fifteen small state helpers that stage think1..think4 / count3 and the
 * target bookkeeping. Fourteen of them are direct ports of the zako10
 * twins in source/overlays/s10a/animal/zako10/zako10_think1.c, and the
 * three count3 walkers match source/enemy/merylthink.c /
 * source/enemy/think.c (s07a_meryl_unk_800DC4F4 / _800DC560,
 * s00a_command_800CB6CC, s10a_800CC95C).
 *
 * The target sources are the s19a copies: s10a_800CC544 (commander),
 * s10a_800CC584 (zone), s10a_800CC4C8 (noise) from s19a_800D3A4C.c and
 * zako10_t1.c, plus the two helpers at 0x800D2B4C / 0x800D2C50 and the
 * commander target refresh at 0x800D6620 which have no symbol yet.
 */

#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

extern void s10a_800CC4C8( Work *work ); /* 0x800D3ACC noise target */
extern void s10a_800CC544( Work *work ); /* 0x800D3B48 commander    */
extern void s10a_800CC584( Work *work ); /* 0x800D3B88 zone         */

extern void AsiatoPos( int index, SVECTOR *dst ); /* 0x800D2B4C */
extern int  NearAsiato( void );                    /* 0x800D2C50 */
extern void s19a_800D6620( void );                    /* 0x800D6620 */

/* 0x800D3BE4 -- advance to the next patrol node. */
void s19a_800D3BE4( Work *work )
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

/* 0x800D3C6C -- re-derive target_pos from the modetime[4] entry and
 * relocate the target address on the current map. */
void s19a_800D3C6C( Work *work )
{
    AsiatoPos( work->modetime[ 4 ], &work->target_pos );
    work->target_addr = HZD_GetAddress( work->control.map->hzd, &work->target_pos, -1 );
    work->target_map = work->control.map->index;
}

/* 0x800D3CCC */
void s19a_800D3CCC( Work *work )
{
    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->count3 = 0;
    *(short *)&work->padB4C[ 0 ] = 0;
}

/* 0x800D3CE4 */
void s19a_800D3CE4( Work *work )
{
    work->think2 = 7;
    work->think3 = 11;
    work->count3 = 0;
}

/* 0x800D3CFC */
void s19a_800D3CFC( Work *work )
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

/* 0x800D3D6C */
void s19a_800D3D6C( Work *work )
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

/* 0x800D3DD8 */
void s19a_800D3DD8( Work *work )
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

/* 0x800D3E9C */
void s19a_800D3E9C( Work *work )
{
    work->think2 = 4;
    work->think3 = 4;
    work->count3 = 0;
    work->modetime[ 2 ] = 0;
}

/* 0x800D3EB4 */
void s19a_800D3EB4( Work *work )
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
        s19a_800D6620();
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

/* 0x800D3F70 */
void s19a_800D3F70( Work *work )
{
    work->think2 = 2;
    work->think3 = 5;
    work->count3 = 0;
}

/* 0x800D3F88 */
void s19a_800D3F88( Work *work )
{
    work->think2 = 5;
    work->think3 = 5;
    work->modetime[ 4 ] = NearAsiato();
    work->count3 = 0;
}

/* 0x800D3FC0 -- pattern driven pad taps. */
int s19a_800D3FC0( Work *work )
{
    int count;
    int v1;

    count = work->count3;
    v1 = count / 30;
    v1 = v1 + work->param.index;

    if ( v1 == 1 || v1 == 4 )
    {
        work->pad.press |= 0x2;
    }
    else if ( v1 == 2 || v1 == 5 )
    {
        work->pad.press |= 0x1;
    }

    if ( count > 90 )
    {
        return 1;
    }

    work->count3++;
    return 0;
}

/* 0x800D4060 -- random pad direction, refreshed every 32 frames. */
int s19a_800D4060( Work *work )
{
    int count3 = work->count3;

    if ( count3 & 31 )
    {
        if ( count3 > 64 )
        {
            return 1;
        }
    }
    else
    {
        work->field_B58 = GV_RandU( 8 ) << 9;
    }

    work->pad.dir = work->field_B58;
    work->count3++;
    return 0;
}

/* 0x800D40CC -- pad direction follows the recorded heading. */
int s19a_800D40CC( Work *work )
{
    work->count3++;
    work->pad.dir = work->sn_dir;
    return 0;
}

/* 0x800D40E8 */
int s19a_800D40E8( Work *work )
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
