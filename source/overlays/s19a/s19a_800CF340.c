#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

extern short s19a_dword_800C35B4[];

extern void s14e_800C712C( Work *work );
extern void s14e_800CA2E4( Work *work, int a, int b );
extern void s14e_800C8898( Work *work, int time );
extern void s19a_800D073C( Work *work, int time );

static inline void SetModeZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_ConfigMotionAdjust( &work->body, NULL );
}

void s19a_800CF340( Work *work, int time )
{
    TARGET  *target;
    CONTROL *control;

    target = work->target;
    control = &work->control;

    work->act.field_1E = 0;
    work->act_status |= 0x8;

    if ( time == 0 )
    {
        work->act.field_14 = 6;
        work->act.motion1 = 31;
        GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 31 ], 0, 4 );
    }

    if ( time > 7 && time < 20 )
    {
        s14e_800C712C( work );
    }

    if ( work->act.motion1 == 31 )
    {
        if ( time == 22 )
        {
            if ( ( control->mov.vy - control->levels[ 0 ] ) < 2000 )
            {
                GM_SeSetMode( &control->mov, 142, GM_SEMODE_BOMB );
                GM_SeSetMode( &control->mov, 51, GM_SEMODE_BOMB );
                s14e_800CA2E4( work, 6, 0 );
                GM_SetNoise( 100, 4, &control->mov );
            }
            else if ( ( control->mov.vy - control->levels[ 0 ] ) > 3000 )
            {
                work->target->vital = 0;
                GM_SeSetMode( &control->mov, 142, GM_SEMODE_BOMB );
            }
        }

        if ( work->body.is_end )
        {
            if ( control->grounded == 0 )
            {
                work->act.motion1 = 40;
                GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 40 ], 0, 4 );
            }
            else
            {
                SetModeZ14( work, s14e_800C8898 );
            }
        }
    }
    else if ( control->grounded != 0 )
    {
        GM_SeSetMode( &control->mov, 142, GM_SEMODE_BOMB );
        GM_SeSetMode( &control->mov, 51, GM_SEMODE_BOMB );
        GM_SetNoise( 100, 4, &control->mov );
        s14e_800CA2E4( work, 6, 1 );

        if ( work->target->vital <= 0 )
        {
            SetModeZ14( work, s19a_800D073C );
        }
        else
        {
            SetModeZ14( work, s14e_800C8898 );
        }
    }

    if ( time < 24 )
    {
        control->turn = *target->field_1C;
    }

    if ( time < 22 )
    {
        work->control.hzd_height = -32767;
    }
}
