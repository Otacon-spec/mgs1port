#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

#include <stdio.h>

/*
 * s19a_800D4580.s  (0x800D4580..0x800D48EF) -- 8 callables in one stub.
 *
 * Work offsets used here follow the s19a/s10a/s11a Work revision, which is
 * 4 bytes shorter than the zako14 comments between PARAM and alert_level:
 *   param      @0xB74 (14 bytes, ZAKO10_WORK)
 *   vision     @0xB88 (length @0xB8C)
 *   field_B94  @0xB90 / field_B96 @0xB92
 *   alert_level@0xB94 (int)   modetime[] @0xB98 (signed char[8])
 *   sn_dis     @0xC28         sn_dir     @0xC2C
 * Including zako10.h reproduces exactly those offsets.
 */

extern short  ActionTable[];
extern void   s14e_800CA49C( Work *work, int flag );   /* 0x800D17B4 */
extern int    s19a_800D3FC0( Work *work );             /* 0x800D3FC0 */

static inline void SetActionZ19( Work *work, int action, int interp )
{
    work->act.motion1 = action;
    GM_ConfigObjectAction( &work->body, ActionTable[ action ], 0, interp );
}

/* 0x800D4580 : sound/animation tick, reports alert mode byte */
int s19a_800D4580( Work *work, int flag )
{
    if ( work->count3 == 0 )
    {
        fprintf( 1, " watch act time = %d \n ", work->modetime[ 0 ] );   /* 0xB98 */

        if ( work->modetime[ 0 ] < 2 )
        {
            work->pad.sound = 0x88;
        }

        if ( work->modetime[ 0 ] == 0 )
        {
            s14e_800CA49C( work, 5 );
        }

        work->pad.dir = *(u_short *)&work->sn_dir;               /* 0xC2C */
    }
    else
    {
        work->pad.dir = -1;
    }

    switch ( work->modetime[ 0 ] )
    {
    case 0:
        if ( (u_int)work->count3 >= 16 )
        {
            work->pad.sound = 0xF1;
            return 1;
        }
        break;

    case 1:
        if ( (u_int)work->count3 >= 48 )
        {
            return 1;
        }
        break;

    case 2:
        if ( (u_int)work->count3 >= 48 )
        {
            work->pad.field_4 = 1;
            return 1;
        }
        break;

    case 3:
        work->alert_level = 0xFF;
        return 1;
    }

    work->count3++;
    return 0;
}

/* 0x800D46B8 : face the player, latch the "press" flag for one frame */
int s19a_800D46B8( Work *work )
{
    SVECTOR diff;

    GV_SubVec3( &GM_NoisePosition, &work->control.mov, &diff );
    work->pad.dir = GV_VecDir2( &diff );
    work->pad.press |= 0x20;

    if ( !( work->modetime[ 6 ] & 1 ) ) /* 0xB9E */
    {
        return 1;
    }

    work->count3++;
    return 0;
}

/* 0x800D4728 */
int s19a_800D4728( Work *work )
{
    if ( work->count3 == 0 )
    {
        work->pad.sound = 0x88;
        s14e_800CA49C( work, 5 );
        work->pad.dir = *(u_short *)&work->sn_dir;
    }
    else
    {
        work->pad.dir = -1;
    }

    if ( (u_int)work->count3 >= 16 )
    {
        return 1;
    }

    work->count3++;
    return 0;
}

/* 0x800D479C : leaf, waits out modetime[2] while the motion is idle */
int s19a_800D479C( Work *work )
{
    if ( work->act.motion1 == 0 )
    {
        if ( work->modetime[ 2 ] == 0 )
        {
            work->pad.dir = *(u_short *)&work->sn_dir;
        }

        work->modetime[ 2 ]++;

        if ( work->modetime[ 2 ] >= 0x1F )
        {
            return 1;
        }
    }
    else
    {
        work->modetime[ 2 ] = 0;
    }

    work->count3++;
    return 0;
}

/* 0x800D480C : immediate visibility test, no hold */
int s19a_800D480C( Work *work )
{
    if ( work->count3 == 0 )
    {
        work->pad.sound = 0x88;
        s14e_800CA49C( work, 5 );
    }

    return s19a_800D3FC0( work ) != 0;
}

/* 0x800D4854 : same as s19a_800D4728 but with mark flag 4 and an F3 tail */
int s19a_800D4854( Work *work )
{
    if ( work->count3 == 0 )
    {
        work->pad.sound = 0x88;
        s14e_800CA49C( work, 4 );
        work->pad.dir = *(u_short *)&work->sn_dir;
    }
    else
    {
        work->pad.dir = -1;
    }

    if ( (u_int)work->count3 >= 16 )
    {
        work->pad.sound = 0xF3;
        return 1;
    }

    work->count3++;
    return 0;
}

/*
 * 0x800D48D0 / 0x800D48E0 : two identical 4-insn stubs, `return 1`.
 * Retail keeps a 0x10 stack frame on both (a local whose address escapes was
 * removed by an #if), which plain `return 1;` will not reproduce.
 */
int s19a_800D48D0( void )
{
    SVECTOR svec[ 2 ];
    (void)&svec;
    return 1;
}

int s19a_800D48E0( void )
{
    SVECTOR svec[ 2 ];
    (void)&svec;
    return 1;
}
