#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

extern COMMANDER ZAKO14Command;

/*
 * Motion table.  The zako11a-style code here indexes it from
 * s19a_dword_800C35B4; the zako10 objects linked into s19a index it as
 * ActionTable[ action - 4 ], so ActionTable starts four entries in.
 */
short s19a_dword_800C35B4[] = {
    19, 20, 10, 22,
};
short ActionTable[] = {
                     9, 34, 35, 36,
    45, 13, 12, 26, 15, 14, 16, 27,
     8, 46, 19, 21, 30, 31, 32, 33,
    37, 19, 19, 25,  5,  2, 42,  4,
    39, 40,  6,  7, 38,  3, 41, 17,
    18, 43, 23, 24, 28, 29,  0,  1,
    51, 17, 18, 43, 22
};

u_char  s19a_dword_800C3620[] = { 1, 4, 0, 0 };
u_char  s19a_dword_800C3624[] = { 255, 4, 0, 0 };
SVECTOR s19a_dword_800C3628 = { -150, 0, 300 };

extern int  s10a_800CA358( Work *work );             /* 0x800CDF9C */
extern int  s14e_800C7194( Work *work );             /* 0x800CE54C */
extern int  s14e_800C6F40( int dir, int touch );     /* 0x800CE2F8 */

void s10a_800CA640( Work *work, int time );
void s10a_800CA7E8( Work *work, int time );

static inline void SetActionZ14( Work *work, int action, int interp )
{
    work->act.motion1 = action;
    GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ action ], 0, interp );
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
    GM_ConfigObjectOverride( &work->body, s19a_dword_800C35B4[ 0 ], 0, 4, 0 );
    work->action2 = NULL;
    work->time2 = 0;
    work->act.motion2 = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
}

/* 0x800CE750 : 106 insns */
void s10a_800CA640( Work *work, int time )
{
    work->target->class |= TARGET_FLAG;
    work->act_status |= 0x1;
    if ( ZAKO14Command.alert_mode == 0 ) work->target->class |= TARGET_C4;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 ) SetActionZ14( work, 0, 4 );

    if ( s10a_800CA358( work ) || s14e_800C7194( work ) )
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

/* 0x800CE8F8 : 166 insns */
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

    if ( s14e_800C7194( work ) )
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

    switch ( s14e_800C6F40( dir, touch ) )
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
