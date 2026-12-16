#include "game/game.h"
#include "zako10.h"

extern COMMANDER ZAKO14Command;
extern short     ActionTable[];

extern int  s10a_800CA358( Work *work );
extern int  s10a_800CA43C( Work *work );
extern int  s10a_800CA360( int from, int to );
extern void s10a_800CA7E8( Work *work, int time );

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

static inline void UnsetModeZ14( Work *work )
{
    work->act.motion2 = 0;
    GM_ConfigObjectOverride( &work->body, ActionTable[ -4 ], 0, 4, 0 );
    work->action2 = NULL;
    work->time2 = 0;
    work->act.motion2 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

void s10a_800CA640( Work *work, int time )
{
    work->target->class |= TARGET_FLAG;
    work->act_status |= 0x1;
    if ( ZAKO14Command.alert_mode == 0 ) work->target->class |= TARGET_C4;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 ) SetActionZ14( work, 0, 4 );

    if ( s10a_800CA358( work ) || s10a_800CA43C( work ) )
    {
        UnsetModeZ14( work );
        return;
    }

    if ( work->pad.dir >= 0 )
    {
        if ( GV_DiffDirAbs( work->control.rot.vy, work->pad.dir ) < 256 )
        {
            if ( work->pad.field_4 & 1 )
            {
                SetActionZ14( work, 2, 4 );
            }
            else
            {
                SetActionZ14( work, 1, 4 );
            }

            SetModeZ14( work, s10a_800CA7E8 );
        }
        else
        {
            work->control.turn.vy = work->pad.dir;
        }
    }

    work->vision.facedir = work->control.rot.vy;
}

/* 0x800CA7E8 : 166 insns */
void s10a_800CA7E8( Work *work, int time )
{
    CONTROL *ctrl;
    SVECTOR *vecs;
    int      dir, motion, touches, touch, touch2, size;

    work->target->class |= TARGET_FLAG;
    if ( ZAKO14Command.alert_mode == 0 ) work->target->class |= TARGET_C4;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( s10a_800CA358( work ) )
    {
        UnsetModeZ14( work );
        return;
    }

    if ( s10a_800CA43C( work ) )
    {
        UnsetModeZ14( work );
        return;
    }

    ctrl = &work->control;
    vecs = ctrl->vecs;
    dir = work->pad.dir;
    motion = work->act.motion1;
    touch = -1;

    if ( ( work->pad.field_4 & 1 ) && motion != 2 )
    {
        SetActionZ14( work, 2, 4 );
    }

    if ( dir < 0 )
    {
        SetModeZ14( work, s10a_800CA640 );
        UnsetModeZ14( work );
        return;
    }

    touches = ctrl->n_touches;

    if ( touches > 0 )
    {
        touch = GV_VecDir2( vecs );
        if ( touches > 1 )
        {
            touch2 = GV_VecDir2( &ctrl->vecs[ 1 ] );
            if ( GV_DiffDirAbs( dir, touch2 ) < GV_DiffDirAbs( dir, touch ) )
            {
                touch = touch2;
            }
        }
    }

    if ( dir < 0 )
    {
        SetModeZ14( work, s10a_800CA640 );
        UnsetModeZ14( work );
        return;
    }

    switch ( s10a_800CA360( dir, touch ) )
    {
    case 1:
        dir = ( touch - 1024 ) & 4095;
        break;
    case 2:
        dir = ( touch + 1024 ) & 4095;
        break;
    }

    if ( work->body.objs->bound_mode == 0 ) ctrl->rot.vy = dir;

    /* The do/while(0) wrapper is load-bearing: it raises the loop depth of
       ctrl's uses, which pushes ctrl's global-alloc priority above the
       touch2 allocno and reproduces the retail s3/s4/s5 assignment
       (ctrl=s3, vecs=s4, touch=s5).  Removing it rotates the three
       callee-saved registers and breaks the byte match. */
    do
    {
        ctrl->turn.vy = dir;
    }
    while ( 0 );

    size = 0;
    if ( motion == 1 )
    {
        size = 50;
    }
    else if ( motion == 2 )
    {
        size = 100;
    }

    ctrl->step.vx = size * rsin( dir ) / 4096;
    ctrl->step.vz = size * rcos( dir ) / 4096;
    work->vision.facedir = work->control.rot.vy;
}

/* 0x800CAA80 : 2 insns (empty callback) */
void s10a_800CAA80( Work *work, int time )
{
}
