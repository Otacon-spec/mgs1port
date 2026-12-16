#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

#include <stdio.h>

/*
 * s19a_800CFE30.s (0x800CFE30..0x800D0834) -- 5 callables, one stub.
 *
 * Direct ports of the verified zako14 siblings (source/animal/zako14/
 * zako14com.c + source/overlays/s14e/animal/zako14/zako14_data.c):
 *   0x800CFE30  ~ s14e_800C8AD8   (action re-pick on field_14 / field_B5A)
 *   0x800CFF34  ~ s14e_800C8BE8   (attack entry)
 *   0x800D0048  ~ s14e_800C8CF8   (field_14 state machine, 2 jump tables)
 *   0x800D055C  ~ s14e_800C8898   (motion1 >= 0x27 idle branch)
 *   0x800D073C  ~ s14e_800C94A8   (death/fall mode)
 */

extern short    s19a_dword_800C35B4[];
extern SVECTOR  DG_ZeroVector;

/* sibling overlay entry points, already matched */
extern void s14e_800CA2E4( Work *work, int a1, int a2 );  /* 0x800D1564 */
extern void s14e_800CA354( Work *work );                  /* 0x800D15D4 */
extern void s14e_800C712C( Work *work );                  /* 0x800CE4E4 */
extern int  s10a_800CA358( Work *work );                  /* 0x800CDF9C */
extern void s10a_800CA640( Work *work, int time );        /* 0x800CE750 */
extern void s14e_800C8898( Work *work, int time );        /* 0x800CFBF0 */
extern void s14e_800C95B8( Work *work, int time );        /* 0x800D0838 */
void        s19a_800D055C( Work *work, int time );
void        s19a_800D073C( Work *work, int time );

/*
 * SetModeZ14 (zako.h): turn.vz first, then turn.vx, then the motion adjust.
 * Retail stores 0x70 (vz) before 0x6C (vx) and puts the vx store in the
 * GM_ConfigMotionAdjust delay slot.
 */
static inline void SetModeZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_ConfigMotionAdjust( &work->body, NULL );
}

static inline void SetActionZ14( Work *work, int action, int interp )
{
    work->act.motion1 = action;
    GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ action ], 0, interp );
}

/* 0x800CFE30 : 65 insns */
void s19a_800CFE30( Work *work, int time )
{
    work->act.field_1E = 0;
    work->act_status |= 0x8;

    if ( time == 0 )
    {
        if ( work->act.field_14 < 3 )
        {
            if ( work->field_B5A >= 150 )
            {
                work->act.motion1 = 44;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 44 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 42;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 42 ], 0, 4 );
            }
        }
        else
        {
            if ( work->field_B5A >= 150 )
            {
                work->act.motion1 = 45;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 45 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 43;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 43 ], 0, 4 );
            }
        }
    }

    if ( work->body.is_end != 0 )
    {
        SetModeZ14( work, s10a_800CA640 );
    }
}

/* 0x800CFF34 : 69 insns */
void s19a_800CFF34( Work *work, int time )
{
    CONTROL *ctrl;
    TARGET  *target;

    work->act.field_1E = 0;
    work->target->class |= TARGET_FLAG;
    work->vision.length = *(u_short *)&ZAKO14_EYE_LENGTH;   /* lhu 0x800C3794 */
    work->act_status |= 0x8;

    if ( s10a_800CA358( work ) != 0 )
    {
        return;
    }

    target = work->target;
    if ( time == 0 )
    {
        work->act.motion1 = 15;
        GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 15 ], 0, 4 );

        ctrl = &work->control;
        GM_SeSetMode( &ctrl->mov, 0x8D, GM_SEMODE_BOMB );

        if ( target->a_mode == 3 )
        {
            GM_SeSet( &ctrl->mov, 0x34 );
            s14e_800CA354( work );
        }
        else
        {
            s14e_800CA2E4( work, 5, 0 );
        }
    }

    if ( work->body.is_end != 0 )
    {
        SetModeZ14( work, s10a_800CA640 );
    }
}

/* 0x800D0048 : 325 insns, two 6-entry jump tables (rdata 0x800E005C/0074) */
void s19a_800D0048( Work *work, int time )
{
    ACT     *act;
    CONTROL *control;

    work->act.field_1E = 0;
    work->act_status |= 0x8;

    act = &work->act;
    control = &work->control;
    control->step = work->target->force;

    if ( time == 0 )
    {
        switch ( act->field_14 )
        {
        case 0:
            GM_SeSet( &control->mov, 0x34 );
            work->act.motion1 = 34;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 34 ], 0, 4 );
            GM_SeSetMode( &control->mov, 0x8E, GM_SEMODE_BOMB );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 17;
            break;

        case 1:
            work->act.motion1 = 37;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 37 ], 0, 4 );

            if ( work->target->vital <= 0 )
            {
                if ( GM_Weapon == 9 )
                {
                    s14e_800CA2E4( work, 6, 2 );
                }
                else
                {
                    s14e_800CA2E4( work, 6, 1 );
                }
                GM_SeSetMode( &control->mov, 0x91, GM_SEMODE_BOMB );
            }
            else
            {
                s14e_800CA2E4( work, 5, 0 );
                GM_SeSetMode( &control->mov, 0x8E, GM_SEMODE_BOMB );
            }

            work->field_B5A = 46;
            break;

        case 3:
            GM_SeSetMode( &control->mov, 0x8E, GM_SEMODE_BOMB );
            work->act.motion1 = 35;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 35 ], 0, 4 );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 17;
            break;

        case 2:
            GM_SeSetMode( &control->mov, 0x8E, GM_SEMODE_BOMB );
            work->act.motion1 = 36;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 36 ], 0, 4 );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 37;
            break;

        case 4:
            GM_SeSet( &control->mov, 0x90 );
            work->act.motion1 = 29;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 29 ], 0, 4 );
            work->field_B5A = 67;
            break;

        case 5:
            work->act.motion1 = 30;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 30 ], 0, 4 );
            work->field_B5A = 15;
            break;
        }
    }

    switch ( act->field_14 )
    {
    case 0:
        if ( time < 12 )
        {
            control->turn.vy += 170;
        }

        if ( time > 6 && time < 30 )
        {
            s14e_800C712C( work );
        }

        if ( time < 20 )
        {
            work->control.hzd_height = -32767;
        }
        break;

    case 1:
        if ( time == 24 )
        {
            GM_SeSet( &control->mov, 0x51 );
        }
        break;

    case 3:
        if ( time > 6 && time < 30 )
        {
            s14e_800C712C( work );
        }

        if ( time < 15 )
        {
            control->hzd_height = -32767;
        }
        break;

    case 2:
        if ( time > 6 && time < 30 )
        {
            s14e_800C712C( work );
        }

        if ( time < 20 )
        {
            control->hzd_height = -32767;
        }
        break;

    case 4:
    case 5:
        work->act_status |= 0x4;
        break;
    }

    if ( time > 16 && control->grounded != 0 )
    {
        control->step = DG_ZeroVector;
    }

    if ( time == work->field_B5A )
    {
        if ( ( control->mov.vy - control->levels[ 0 ] ) < 2000 )
        {
            GM_SeSet( &control->mov, 0x33 );
            GM_SetNoise( 100, 4, &control->mov );
            s14e_800CA2E4( work, 6, 0 );
        }
        else if ( ( control->mov.vy - control->levels[ 0 ] ) > 3000 )
        {
            work->target->vital = 0;
            SetModeZ14( work, s19a_800D055C );
            return;
        }
    }

    if ( work->body.is_end )
    {
        work->act.field_1E = 1;
        work->target->force = DG_ZeroVector;

        if ( work->target->vital <= 0 )
        {
            SetModeZ14( work, s19a_800D073C );
        }
        else
        {
            SetModeZ14( work, s14e_800C8898 );
        }
    }
}

/* 0x800D055C : 120 insns */
void s19a_800D055C( Work *work, int time )
{
    CONTROL *control;

    work->act.field_1E = 0;
    work->act_status |= 0x8;

    control = &work->control;
    control->step = work->target->force;

    if ( time == 0 && work->act.field_14 != 2 )
    {
        GM_SeSet( &control->mov, 0x8E );
    }

    if ( time >= 17 && control->grounded != 0 )
    {
        control->step = DG_ZeroVector;
    }

    if ( work->act.motion1 < 0x27 )
    {
        if ( work->body.is_end != 0 )
        {
            if ( work->act.field_14 < 3 )
            {
                if ( work->act.field_14 == 1 )
                {
                    work->act.motion1 = 41;
                    GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 41 ], 0, 4 );
                }
                else
                {
                    work->act.motion1 = 39;
                    GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 39 ], 0, 4 );
                }
            }
            else
            {
                work->act.motion1 = 40;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 40 ], 0, 4 );
            }
        }
    }
    else if ( control->grounded )
    {
        work->act.field_1E = 1;
        work->target->force = DG_ZeroVector;
        GM_SeSet( &control->mov, 0x33 );
        s14e_800CA2E4( work, 6, 1 );
        SetModeZ14( work, s19a_800D073C );
    }
}

/* 0x800D073C : 63 insns */
void s19a_800D073C( Work *work, int time )
{
    work->act_status |= 0x40;

    if ( time == 0 )
    {
        if ( work->act.field_14 < 3 )
        {
            if ( work->act.field_14 == 1 )
            {
                work->act.motion1 = 51;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 51 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 49;
                GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 49 ], 0, 4 );
            }
        }
        else
        {
            work->act.motion1 = 50;
            GM_ConfigObjectAction( &work->body, s19a_dword_800C35B4[ 50 ], 0, 4 );
        }

        GM_ConfigControlAttribute( &work->control, 0 );
        work->alert_level = 0;                  /* sw 0xB94 */
    }

    if ( time & 2 )
    {
        work->field_9E4 = 0;
    }
    else
    {
        work->field_9E4 = 1;
    }

    if ( time >= 9 )
    {
        SetModeZ14( work, s14e_800C95B8 );
    }
}
