#include "game/game.h"
#include "zako10.h"

extern short ActionTable[];

extern void s10a_800CA3B4( Work *work );
extern int  s10a_800CA358( Work *work );
extern void s10a_800CA640( Work *work, int time );
extern void s10a_800CACFC( Work *work, int time );
extern void s10a_800CADAC( Work *work, int time );
extern void s10a_800CADB4( Work *work, int time );
extern void s10a_800CADBC( Work *work, int time );

static inline void SetActionZ14( Work *work, int action, int interp )
{
    work->act.motion1 = action;
    GM_ConfigObjectAction( &work->body, ActionTable[ action - 4 ], 0, interp );
}

static inline void SetModeZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust( &work->body, NULL );
}

static inline void SetModeNoAdjustZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

void s10a_800CAB70( Work *work, int time )
{
}

void s10a_800CAB78( Work *work, int time )
{
    int press;

    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    press = work->pad.press;

    if ( time == 0 )
    {
        if ( press & 0x10000 )
        {
            SetActionZ14( work, 3, 4 );
        }
        else
        {
            SetActionZ14( work, 5, 4 );
        }

        GM_ConfigMotionAdjust( &work->body, work->adjust );
        GM_SeSetMode( &work->control.mov, 0xB2, GM_SEMODE_BOMB );
    }

    s10a_800CA3B4( work );
    if ( s10a_800CA358( work ) ) return;

    if ( !( press & 0x30000 ) )
    {
        SetModeZ14( work, s10a_800CA640 );
        return;
    }

    if ( press & 0x40000 )
    {
        SetModeNoAdjustZ14( work, s10a_800CACFC );
        return;
    }

    if ( press & 0x80000 )
    {
        SetModeZ14( work, s10a_800CADAC );
        return;
    }

    if ( press & 0x100000 )
    {
        SetModeNoAdjustZ14( work, s10a_800CADB4 );
        return;
    }

    if ( press & 0x200000 )
    {
        SetModeNoAdjustZ14( work, s10a_800CADBC );
        return;
    }

    work->control.turn.vy = work->pad.dir;
    work->vision.facedir = work->control.rot.vy;
}
