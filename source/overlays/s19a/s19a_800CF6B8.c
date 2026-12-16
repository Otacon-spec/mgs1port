#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"

extern short s19a_dword_800C35B4[];
extern u_char s19a_dword_800C3620[];
extern u_char s19a_dword_800C3624[];

extern void  s14e_800C82D0( Work *work );
extern void  s14e_800CA2E4( Work *work, int a, int b );
extern void  s19a_800D0048( Work *work, int time );
extern void *NewPadVibration( unsigned char *data, int time );

static inline void SetModeZ14( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_ConfigMotionAdjust( &work->body, NULL );
}

void s19a_800CF6B8( Work *work, int time )
{
    TARGET *target;
    int     motion;

    target = work->target;
    motion = work->act.motion1;

    work->act.field_1E = 0;
    work->act_status |= 0xC;

    if ( time == 0 )
    {
        work->field_B5A = target->faint;
        GM_SeSet( &work->control.mov, 143 );
    }

    if ( work->field_B5A != target->faint )
    {
        GM_SeSet( &work->control.mov, 143 );
        work->field_B5A = target->faint;
    }

    if ( target->damaged & TARGET_POWER )
    {
        s14e_800CA2E4( work, 5, 0 );
        GM_SeSet( &work->control.mov, 143 );

        target->force = DG_ZeroVector;
        target->damage = 0;
        target->damaged = 0;

        if ( target->vital <= 0 )
        {
            if ( target->a_mode == 1 )
            {
                ((short *)work)[ 0xC3C / 2 ] = 1;
            }

            work->act.field_14 = 5;
            target->side = ENEMY_SIDE;
            SetModeZ14( work, s19a_800D0048 );
            target->captured = 0;
        }
    }

    switch ( GM_PlayerAction )
    {
    case 7:
    case 13:
        if ( motion != 27 && motion != 48 )
        {
            target->side = PLAYER_SIDE;
            work->act.motion1 = 27;
            GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 27 ], 0, 4 );
            work->field_B5C = 0;
        }

        if ( work->field_B5C == 50 && target->faint > 0 )
        {
            work->act.motion1 = 48;
            GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 48 ], 0, 4 );
        }

        if ( motion == 48 && !( work->field_B5C & 7 ) )
        {
            NewPadVibration( s19a_dword_800C3620, 1 );
            NewPadVibration( s19a_dword_800C3624, 2 );
        }

        work->control.turn = GM_PlayerControl->rot;
        s14e_800C82D0( work );
        work->field_B5C++;
        break;
    case 38:
        if ( motion != 28 )
        {
            target->side = PLAYER_SIDE;
            work->act.motion1 = 28;
            GM_ConfigObjectAction( &work->body, ((short *)&s19a_dword_800C35B4)[ 28 ], 0, 4 );
        }

        work->control.turn = GM_PlayerControl->rot;
        s14e_800C82D0( work );
        break;
    case 39:
        work->act.field_14 = 4;
        target->side = ENEMY_SIDE;
        target->vital = 0;
        SetModeZ14( work, s19a_800D0048 );
        return;
    default:
        work->act.field_14 = 5;
        target->side = ENEMY_SIDE;
        SetModeZ14( work, s19a_800D0048 );
        return;
    }

    if ( work->sn_dis > 800 )
    {
        target->captured = 0;
    }

    work->target->class |= ( TARGET_POWER | TARGET_SEEK );
    work->vision.facedir = work->control.rot.vy;
}
