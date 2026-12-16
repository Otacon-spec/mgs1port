#include "game/game.h"
#include "animal/zako14/zako.h"
#include "game/item.h"
#include "include/linkvar.h"
#include "enemy/asiato.h"

#ifdef MGS_PC_PORT
void s14e_800CA2E4( Work *work, int blood, int arg );
#endif

extern void *NewLSight( SVECTOR *from, SVECTOR *to, int color );
extern COMMANDER ZAKO14Command;
extern void   *AN_Unknown_800CA1EC( MATRIX *world, int mark );
extern void   *NewItemPut( SVECTOR *pos, SVECTOR *step, Item_Info *info );
extern CONTROL *GM_WhereList[ 96 ];

short ActionTable[] = {
    19, 20, 10, 22, 9, 34, 35, 36,
    45, 13, 12, 26, 15, 14, 16, 27,
    8, 46, 19, 21, 30, 31, 32, 33,
    37, 19, 19, 25, 5, 2, 42, 4,
    39, 40, 6, 7, 38, 3, 41, 17,
    18, 43, 23, 24, 28, 29, 0, 1,
};

int s14e_dword_800C33B0 = 0x00110033;
int s14e_dword_800C33B4 = 0x002B0012;
int s14e_dword_800C33B8 = 0x00000016;
int s14e_dword_800C33BC = 0x00000401;
int s14e_dword_800C33C0 = 0x000004FF;
int s14e_dword_800C33C4 = 0x0000FF6A;
int s14e_dword_800C33C8 = 0x0000012C;
SVECTOR s14e_dword_800C33CC = { 0, -700, 900, 0 };
int s14e_dword_800C33D4 = 0x00000000;
int s14e_dword_800C33D8 = 0x00000064;
int s14e_dword_800C33DC = 0x0000FC00;
int s14e_dword_800C33E0 = 0x00000000;
SVECTOR s14e_dword_800C33E4 = { 0, 0, 100, 0 };
SVECTOR s14e_dword_800C33EC = { -1024, 0, 0, 0 };
int s14e_dword_800C33F4 = 0x800DCA58;
int s14e_dword_800C33F8 = 0x800DCA44;
int s14e_dword_800C33FC = 0x800DCA30;
int s14e_dword_800C3400 = 0x800CA538;
int s14e_dword_800C3404 = 0x800CA5D0;
int s14e_dword_800C3408 = 0x800CA718;
int s14e_dword_800C340C = 0x800CA754;
int s14e_dword_800C3410 = 0xFE0C0005;
int s14e_dword_800C3414 = 0x00000050;


void s14e_800C7FA8( Work *work, int time );
void s14e_800C8350( Work *work, int time );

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

int s14e_800C6A34( Work *work )
{
    TARGET *target;

    target = work->target;
    if ( target->damaged & TARGET_CAPTURE )
    {
        if ( target->a_mode == 36 )
        {
            SetModeZ14( work, s14e_800C7FA8 );
        }
        else
        {
            SetModeZ14( work, s14e_800C8350 );
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}

int s14e_800C6AC0( Work *work )
{
    if ( work->target->damaged & TARGET_DOWN )
    {
        return 1;
    }

    return 0;
}
int s14e_800C6ADC( SVECTOR *vec )
{
    return ABS( vec->vx ) + ABS( vec->vy ) + ABS( vec->vz );
}
void s14e_800C8CF8( Work *work, int time );
void s14e_800C8BE8( Work *work, int time );
void s14e_800C86D4( Work *work, int time );

void s14e_800C8748( Work *work, int arg );

int s14e_800C6B18( Work *work )
{
    TARGET *target;

    target = work->target;
    if ( !( target->damaged & TARGET_POWER ) )
    {
        return 0;
    }

    switch ( target->a_mode )
    {
    case 3:
        target->force = DG_ZeroVector;
        if ( target->faint <= 0 )
        {
            work->act.field_14 = 1;
            SetModeZ14( work, s14e_800C8CF8 );
        }
        else
        {
            SetModeZ14( work, s14e_800C8BE8 );
        }
        break;
    case 4:
        work->act.field_14 = 0;
        SetModeZ14( work, s14e_800C8CF8 );
        break;
    case 1:
        target->force = DG_ZeroVector;
        if ( target->vital <= 0 )
        {
            goto set_a;
        }
        if ( work->param.unknown - target->vital < 192 )
        {
            goto set_b;
        }
    set_a:
        work->act.field_14 = 1;
        SetModeZ14( work, s14e_800C8CF8 );
        break;
    set_b:
        SetModeZ14( work, s14e_800C8BE8 );
        break;
    case 2:
        if ( s14e_800C6ADC( &target->force ) < 100 )
        {
            work->act.field_14 = 3;
        }
        else
        {
            work->act.field_14 = 2;
        }
        SetModeZ14( work, s14e_800C8CF8 );
        break;
    case 5:
        work->act.field_14 = 3;
        SetModeZ14( work, s14e_800C8CF8 );
        break;
    case 8:
        SetModeZ14( work, s14e_800C86D4 );
        break;
    case 9:
        SetModeZ14( work, s14e_800C8748 );
        break;
    }

    target->damage = 0;
    target->damaged = 0;
    return 1;
}

const SVECTOR s14e_dword_800DC9CC = { -200, 1000, 600, 0 };
const SVECTOR s14e_dword_800DC9D4 = { 5, 0, 100, 0 };
const SVECTOR s14e_dword_800DC9DC = { 400, 1000, 400, 0 };
const char s14e_dword_800DC9E4[] = " vx=%d vy=%d vz=%d \n";
const char s14e_dword_800DC9FC[] = {0x0, 0x0, 0x0, 0x0};

void s14e_800C8748( Work *work, int arg );
void s14e_800C924C( Work *work, int time );

int s14e_800C6D20( Work *work )
{
    if ( work->control.levels[ 0 ] != 0 )
    {
        work->target->vital = 0;
        work->act.motion1 = 39;
        GM_ConfigObjectAction( &work->body, ActionTable[ 39 ], 0, 4 );
        work->action = s14e_800C924C;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        return 1;
    }
    return 0;
}
void s14e_800C8748( Work *work, int arg );

int s14e_800C6DB0( Work *work )
{
    if ( GM_GameStatus & 2 )
    {
        work->action = s14e_800C8748;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        return 1;
    }
    return 0;
}
void s14e_800C8748( Work *work, int arg );

int s14e_800C6B18( Work *work );
int s14e_800C6A34( Work *work );

int s14e_800C6E08( Work *work )
{
    int ret;

    if ( s14e_800C6B18( work ) == 0 )
    {
        ret = s14e_800C6A34( work ) | s14e_800C6DB0( work );
        if ( ret == 0 )
        {
            return 0;
        }
    }

    work->target->class = TARGET_AVAIL;
    return 1;
}

void s14e_800C6E6C( Work *work )
{
    SVECTOR *mov;

    mov = &work->control.mov;
    setVector( mov, 30000, 30000, 30000 );
    work->param.item = 1;
    work->think3 = 1;
    work->field_9E4 = 0;
    work->think1 = 0;
    work->think2 = 0;
    work->think4 = 0;
    work->count3 = 0;
    work->next_node = work->n_nodes - 1;
    work->target_addr = work->field_BE8;
    work->target_pos = work->start_pos;
    work->vision.range = 512;
    work->vision.length = ZAKO14_EYE_LENGTH;
    work->alert_level = 0;
    work->vision.facedir = 0;
    work->pad.sound = 0;
    work->pad.field_4 = 1;
    work->field_C44 = 0;
    work->target_map = work->start_map;
    work->next_pos = work->start_pos;
    work->last_addr = work->next_addr = work->field_BE8;
}
int s14e_800C6F40( int from, int to )
{
    int diff;

    if ( to < 0 )
    {
        return 0;
    }
    if ( from < 0 )
    {
        return 0;
    }

    diff = GV_DiffDirS( from, to );

    if ( !( -0x380 <= diff && diff <= 0x380 ) )
    {
        return 0;
    }

    if ( diff >= 0 )
    {
        return 1;
    }
    return 2;
}
extern int GV_NearExp8( int from, int to );

void s14e_800C6F94( Work *work )
{
    int h1, h2, ang, rotx;

    h1 = GM_PlayerBody->objs->objs[ 6 ].world.t[ 1 ];
    h2 = work->body.objs->objs[ 6 ].world.t[ 1 ];
    ang = ratan2( work->sn_dis, h1 - h2 ) & 4095;
    rotx = GV_NearExp8( work->adjust[ 2 ].vx, ang - 1024 );
    work->adjust[ 2 ].vx = rotx;
    work->adjust[ 6 ].vx = rotx;

    if ( rotx < 0 )
    {
        work->adjust[ 7 ].vx = rotx * 3;
    }
    else
    {
        work->adjust[ 7 ].vx = rotx * 3 / 2;
    }
}

int s14e_800C701C( Work *work )
{
    SVECTOR svec;
    SVECTOR rp_shift = s14e_dword_800DC9CC;
    SVECTOR force = s14e_dword_800DC9D4;
    SVECTOR size = s14e_dword_800DC9DC;
    TARGET *target;

    target = &work->punch;
    GM_SetTarget( target, TARGET_POWER, ENEMY_SIDE, &size );

    DG_SetPos2( &work->control.mov, &work->control.rot );
    DG_RotVector( &force, &svec, 1 );
    GM_SetPowerTarget( target, POWER_ONCE, 2, 32, 1, &svec );

    DG_PutVector( &rp_shift, &target->center, 1 );
    return GM_PowerTarget( target );
}

void s14e_800C712C( Work *work )
{
    TARGET *target;

    target = &work->attack;
    GM_SetPowerTarget( target, POWER_CONST | POWER_EXPLODE, 5, 0, 3, &ZAKO14_ATTACK_FORCE );
    GM_MoveTarget( target, &work->control.mov );
    GM_PowerTarget( target );
}
void s14e_800C9838( Work *work, int time );
void s14e_800C9904( Work *work, int time );
void s14e_800C94A8( Work *work, int time );
void s14e_800C95B8( Work *work, int time );
void s14e_800C99D0( Work *work, int time );
void s14e_800C9A68( Work *work, int time );
void s14e_800C9B00( Work *work, int time );
void s14e_800C9BB4( Work *work, int time );
void s14e_800C9C7C( Work *work, int time );
void s14e_800C9D20( Work *work, int time );
void s14e_800C9DE8( Work *work, int time );
void s14e_800CA000( Work *work, int time );
void s14e_800CA148( Work *work, int time );
void s14e_800C77F8( Work *work, int time );
void s14e_800C7888( Work *work, int time );
void s14e_800C7970( Work *work, int time );
void s14e_800C7978( Work *work, int time );

int s14e_800C7194( Work *work )
{
    ACTION action;
    ACTION x;
    int press;

    press = work->pad.press;

    if ( press & 0x1 )
    {
        x = work->action2;
        action = s14e_800C9838;
        goto setmode2;
    }
    if ( press & 0x2 )
    {
        x = work->action2;
        action = s14e_800C9904;
        goto setmode2;
    }
    if ( press & 0x4 )
    {
        x = work->action2;
        action = s14e_800C99D0;
        goto setmode2;
    }
    if ( press & 0x2000 )
    {
        x = work->action2;
        action = s14e_800C9A68;
        goto setmode2;
    }
    if ( press & 0x40 )
    {
        x = work->action2;
        action = s14e_800C9B00;
        goto setmode2;
    }
    if ( press & 0x80 )
    {
        x = work->action2;
        action = s14e_800C9BB4;
        goto setmode2;
    }
    if ( press & 0x400 )
    {
        x = work->action2;
        action = s14e_800C9C7C;
        goto setmode2;
    }
    if ( press & 0x800 )
    {
        x = work->action2;
        action = s14e_800C9D20;
        goto setmode2;
    }
    if ( press & 0x200 )
    {
        x = work->action2;
        action = s14e_800C9DE8;
        goto setmode2;
    }
    if ( press & 0x800000 )
    {
        x = work->action2;
        action = s14e_800CA000;
        goto setmode2;
    }
    if ( press & 0x1000000 )
    {
        x = work->action2;
        action = s14e_800CA148;
        goto setmode2;
    }
    goto next;

setmode2:
    if ( x == NULL )
    {
        work->action2 = action;
        work->time2 = 0;
    }
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust( &work->body, 0 );
    return 0;

next:
    if ( press & 0x100 )
    {
        work->action = s14e_800C77F8;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        return 1;
    }
    if ( press & 0x20 )
    {
        work->action = s14e_800C7888;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        return 1;
    }
    if ( press & 0x400000 )
    {
        work->action = s14e_800C7970;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        return 1;
    }
    if ( press & 0x30000 )
    {
        work->action = s14e_800C7978;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        work->adjust[ 2 ].vx = 0;
        return 1;
    }
    return 0;
}
int  s14e_800C6E08( Work *work );
int  s14e_800C6D20( Work *work );
void s14e_800C7550( Work *work, int time );

void s14e_800C7398( Work *work, int time )
{
    work->target->class |= TARGET_FLAG;
    work->act_status |= 0x1;
    if ( ZAKO14Command.alert_mode == 0 )
    {
        work->target->class |= TARGET_C4;
    }
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 0;
        GM_ConfigObjectAction( &work->body, ActionTable[ 0 ], 0, 4 );
    }

    if ( s14e_800C6E08( work ) || s14e_800C6D20( work ) || s14e_800C7194( work ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = NULL;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        return;
    }

    if ( work->pad.dir >= 0 )
    {
        if ( GV_DiffDirAbs( work->control.rot.vy, work->pad.dir ) < 256 )
        {
            if ( work->pad.field_4 & 1 )
            {
                work->act.motion1 = 2;
                GM_ConfigObjectAction( &work->body, ActionTable[ 2 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 1;
                GM_ConfigObjectAction( &work->body, ActionTable[ 1 ], 0, 4 );
            }
            work->action = s14e_800C7550;
            work->time = 0;
            work->control.turn.vx = work->control.turn.vz = 0;
            GM_ConfigMotionAdjust( &work->body, 0 );
        }
        else
        {
            work->control.turn.vy = work->pad.dir;
        }
    }

    work->vision.facedir = work->control.rot.vy;
}
void s14e_800C7398( Work *work, int time );

void s14e_800C7550( Work *work, int time )
{
    register CONTROL *ctrl asm( "s3" );
    register SVECTOR *vecs asm( "s4" );
    int dir, motion, touches, touch, touch2, size;

    work->target->class |= TARGET_FLAG;
    if ( ZAKO14Command.alert_mode == 0 )
    {
        work->target->class |= TARGET_C4;
    }
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( s14e_800C6E08( work ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = NULL;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        return;
    }
    if ( s14e_800C6D20( work ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = NULL;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        return;
    }
    if ( s14e_800C7194( work ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = NULL;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        return;
    }

    dir = work->pad.dir;
    ctrl = &work->control;
    motion = work->act.motion1;
    vecs = ctrl->vecs;
    touch = -1;

    if ( ( work->pad.field_4 & 1 ) && motion != 2 )
    {
        work->act.motion1 = 2;
        GM_ConfigObjectAction( &work->body, ActionTable[ 2 ], 0, 4 );
    }

    if ( dir < 0 )
    {
        work->action = s14e_800C7398;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );

        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = NULL;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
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
        work->action = s14e_800C7398;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );

        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = NULL;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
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

    if ( work->body.objs->bound_mode == 0 )
    {
        ctrl->rot.vy = dir;
    }
    ctrl->turn.vy = dir;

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
void s14e_800C8898( Work *work, int time );

void s14e_800C77F8( Work *work, int time )
{
    if ( time == 0 )
    {
        work->act.field_14 = 3;
        work->act.motion1 = 35;
        GM_ConfigObjectAction( &work->body, ActionTable[ 35 ], 0, 4 );
    }
    if ( s14e_800C6E08( work ) == 0 )
    {
        if ( work->body.is_end == 0 )
        {
            goto end;
        }
        work->pad.field_8 = 0;
        work->action = s14e_800C8898;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
    }
end:
    return;
}
void s14e_800C7888( Work *work, int time )
{
    CONTROL *ctrl = &work->control;
    unsigned short usdir;

    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 16;
        GM_ConfigObjectAction( &work->body, ActionTable[ 16 ], 0, 4 );
    }

    if ( s14e_800C6E08( work ) == 0 )
    {
        if ( work->body.is_end != 0 )
        {
            goto setmode;
        }
        if ( work->pad.press & 0x20 )
        {
            goto sn;
        }
    setmode:
        work->action = s14e_800C7398;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        goto end;
    sn:
        usdir = work->sn_dir;
        ctrl->step.vx = 0;
        ctrl->step.vz = 0;
        ctrl->turn.vy = usdir;
        work->vision.facedir = work->control.rot.vy;
    end:
        ;
    }
}

void s14e_800C7970( Work *work, int time )
{
}

void s14e_800C7AEC( Work *work, int time );
void s14e_800C7B9C( Work *work, int time );
void s14e_800C7CD0( Work *work, int time );
void s14e_800C7E28( Work *work, int time );

void s14e_800C7978( Work *work, int time )
{
    int press;

    work->target->class |= TARGET_FLAG;
    press = work->pad.press;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        if ( press & 0x10000 )
        {
            work->act.motion1 = 3;
            GM_ConfigObjectAction( &work->body, ActionTable[ 3 ], 0, 4 );
        }
        else
        {
            work->act.motion1 = 5;
            GM_ConfigObjectAction( &work->body, ActionTable[ 5 ], 0, 4 );
        }
        GM_ConfigMotionAdjust( &work->body, work->adjust );
    }

    s14e_800C6F94( work );

    if ( s14e_800C6E08( work ) != 0 )
    {
        return;
    }

    if ( !( press & 0x30000 ) )
    {
        SetModeZ14( work, s14e_800C7398 );
        return;
    }
    if ( press & 0x40000 )
    {
        SetModeNoAdjustZ14( work, s14e_800C7AEC );
        return;
    }
    if ( press & 0x80000 )
    {
        SetModeZ14( work, s14e_800C7B9C );
        return;
    }
    if ( press & 0x100000 )
    {
        SetModeNoAdjustZ14( work, s14e_800C7CD0 );
        return;
    }
    if ( press & 0x200000 )
    {
        SetModeNoAdjustZ14( work, s14e_800C7E28 );
        return;
    }

    work->control.turn.vy = work->pad.dir;
    work->vision.facedir = work->control.rot.vy;
}
void s14e_800C6F94( Work *work );
int  s14e_800CA890( Work *work, int index );
void *NewGrenadeEnemy( CONTROL *control, OBJECT *parent, int num_parent, u_long *flags, SVECTOR *pos, int side );

void s14e_800C7AEC( Work *work, int time )
{
    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 4;
        GM_ConfigObjectAction( &work->body, ActionTable[ 4 ], 0, 0 );
        s14e_800CA890( work, 3 );
        GM_ConfigMotionAdjust( &work->body, work->adjust );
    }

    s14e_800C6F94( work );
    if ( s14e_800C6E08( work ) == 0 )
    {
        SetModeNoAdjustZ14( work, s14e_800C7978 );
    }
}

void s14e_800C7B9C( Work *work, int time )
{
    SVECTOR *rot;

    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 5;
        GM_ConfigObjectAction( &work->body, ActionTable[ 5 ], 0, 4 );
        work->control.turn.vy = work->pad.dir;
    }

    if ( s14e_800C6E08( work ) != 0 )
    {
        return;
    }
    if ( time < 16 )
    {
        return;
    }

    rot = &work->control.rot;
    if ( time < 31 )
    {
        rot->vy = ( rot->vy - 32 ) & 4095;
    }
    else if ( time < 61 )
    {
        rot->vy = ( rot->vy + 32 ) & 4095;
    }
    else if ( time < 76 )
    {
        rot->vy = ( rot->vy - 32 ) & 4095;
    }

    if ( ( time & 1 ) == 0 )
    {
        GM_SeSet( &work->control.mov, 46 );
        s14e_800CA890( work, 3 );
    }

    if ( time >= 77 )
    {
        SetModeZ14( work, s14e_800C7978 );
    }

    work->control.turn.vy = rot->vy;
}
void s14e_800C7CD0( Work *work, int time )
{
    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 7;
        GM_ConfigObjectAction( &work->body, ActionTable[ 7 ], 0, 4 );
        work->subweapon = NewGrenadeEnemy( &work->control, &work->body, 9,
                                           &work->trigger, &GM_PlayerPosition, 2 );
    }

    if ( time >= 5 )
    {
        work->trigger |= 1;
    }
    if ( time == 17 )
    {
        GM_SeSet( &work->control.mov, 44 );
    }
    if ( time == 45 )
    {
        work->trigger |= 4;
    }

    if ( s14e_800C6E08( work ) != 0 )
    {
        GV_DestroyActor( work->subweapon );
        return;
    }

    if ( work->body.is_end != 0 )
    {
        GV_DestroyActor( work->subweapon );
        work->action = s14e_800C7978;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
    }
}
int s14e_800C701C( Work *work );

void s14e_800C7E28( Work *work, int time )
{
    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 8;
        GM_ConfigObjectAction( &work->body, ActionTable[ 8 ], 0, 0 );
    }

    if ( time == 3 )
    {
        if ( s14e_800C701C( work ) )
        {
            GM_SeSet( &work->control.mov, 37 );
        }
    }

    work->control.turn.vy = work->sn_dir;
    if ( s14e_800C6E08( work ) == 0 && work->body.is_end != 0 )
    {
        work->action = s14e_800C7978;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
    }
}
void s14e_800C7F00( Work *work, int time )
{
    work->vision.length = 0;
    if ( time == 0 )
    {
        work->act.motion1 = 21;
        GM_ConfigObjectAction( &work->body, ActionTable[ 21 ], 0, 4 );
    }

    if ( s14e_800C6E08( work ) == 0 )
    {
        work->target->class |= TARGET_FLAG;
        if ( work->body.is_end != 0 )
        {
            work->field_8FC = 1;
            work->action = s14e_800C7398;
            work->time = 0;
            work->control.turn.vx = work->control.turn.vz = 0;
            GM_ConfigMotionAdjust( &work->body, 0 );
        }
    }
}
void s14e_800C7FA8( Work *work, int time )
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
        GM_ConfigObjectAction( &work->body, ActionTable[ 31 ], 0, 4 );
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
                GM_SeSet( &control->mov, 141 );
                GM_SeSet( &control->mov, 51 );
                s14e_800CA2E4( work, 6, 0 );
                GM_SetNoise( 100, 4, &control->mov );
            }
            else if ( ( control->mov.vy - control->levels[ 0 ] ) > 3000 ||
                      control->levels[ 0 ] < 0 ||
                      control->mov.vz > 2000 ||
                      work->control.mov.vx < -4000 ||
                      work->control.mov.vx > 4000 )
            {
                work->target->vital = 0;
                GM_SeSet( &control->mov, 142 );
            }
        }

        if ( work->body.is_end )
        {
            if ( control->grounded == 0 )
            {
                work->act.motion1 = 40;
                GM_ConfigObjectAction( &work->body, ActionTable[ 40 ], 0, 4 );
            }
            else
            {
                SetModeZ14( work, s14e_800C8898 );
            }
        }
    }
    else if ( control->grounded != 0 )
    {
        GM_SeSet( &control->mov, 141 );
        GM_SeSet( &control->mov, 51 );
        GM_SetNoise( 100, 4, &control->mov );
        s14e_800CA2E4( work, 6, 1 );

        if ( work->target->vital <= 0 )
        {
            SetModeZ14( work, s14e_800C94A8 );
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
void s14e_800C82D0( Work *work )
{
    SVECTOR pos;

    work->control.turn = GM_PlayerControl->rot;
    DG_SetPos2( &GM_PlayerPosition, &GM_PlayerControl->rot );
    DG_PutVector( (SVECTOR *)&s14e_dword_800C33C4, &pos, 1 );
    GV_SubVec3( &pos, &work->control.mov, &work->control.step );
}
void s14e_800C82D0( Work *work );
void s14e_800CA2E4( Work *work, int blood, int arg );
void *NewPadVibration( unsigned char *data, int time );

void s14e_800C8350( Work *work, int time )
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
                work->field_C44 = 1;
            }

            work->act.field_14 = 5;
            target->side = ENEMY_SIDE;
            SetModeZ14( work, s14e_800C8CF8 );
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
            GM_ConfigObjectAction( &work->body, ActionTable[ 27 ], 0, 4 );
            work->field_B5C = 0;
        }

        if ( work->field_B5C == 15 && target->faint > 0 )
        {
            work->act.motion1 = 48;
            GM_ConfigObjectAction( &work->body, ActionTable[ 48 ], 0, 4 );
        }

        if ( motion == 48 && !( work->field_B5C & 7 ) )
        {
            NewPadVibration( (unsigned char *)&s14e_dword_800C33BC, 1 );
            NewPadVibration( (unsigned char *)&s14e_dword_800C33C0, 2 );
        }

        if ( work->field_B5C >= 31 )
        {
            target->captured = 0;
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
            GM_ConfigObjectAction( &work->body, ActionTable[ 28 ], 0, 4 );
        }

        work->control.turn = GM_PlayerControl->rot;
        s14e_800C82D0( work );
        break;
    case 39:
        work->act.field_14 = 4;
        target->side = ENEMY_SIDE;
        target->vital = 0;
        SetModeZ14( work, s14e_800C8CF8 );
        return;
    default:
        work->act.field_14 = 5;
        target->side = ENEMY_SIDE;
        SetModeZ14( work, s14e_800C8CF8 );
        return;
    }

    if ( work->sn_dis > 800 )
    {
        target->captured = 0;
    }

    work->target->class |= ( TARGET_POWER | TARGET_SEEK );
    work->vision.facedir = work->control.rot.vy;
}
void s14e_800C94A8( Work *work, int time );

void s14e_800C86D4( Work *work, int time )
{
    if ( time == 0 )
    {
        work->act.motion1 = 38;
        GM_ConfigObjectAction( &work->body, ActionTable[ 38 ], 0, 4 );
    }
    if ( work->body.is_end != 0 )
    {
        SetModeZ14( work, s14e_800C94A8 );
    }
}

void s14e_800C8748( Work *work, int time )
{
    CONTROL *ctrl;
    int      base;

    ctrl = &work->control;
    work->act.field_1E = 0;
    work->vision.length = 0;
    work->act_status |= 8;

    if ( time == 0 )
    {
        work->act.motion1 = 32;
        GM_ConfigObjectAction( &work->body, ActionTable[ 32 ], 0, 4 );
        work->target->faint = 0;
    }

    if ( s14e_800C6E08( work ) != 0 )
    {
        return;
    }

    base = 10;
    if ( time == base )
    {
        work->act.field_14 = 1;
        work->act.motion1 = 37;
        GM_ConfigObjectAction( &work->body, ActionTable[ 37 ], 0, 4 );
    }
    else
    {
        work->target->class |= TARGET_FLAG;
    }

    if ( time == base + 24 )
    {
        GM_SeSet( &ctrl->mov, 81 );
    }
    if ( time == base + 46 )
    {
        GM_SeSet( &ctrl->mov, 51 );
    }
    if ( time < base + 50 )
    {
        return;
    }
    if ( work->body.is_end != 0 )
    {
        SetModeZ14( work, s14e_800C8898 );
    }
}
void s14e_800C8A10( Work *work, int time );
void s14e_800C8AD8( Work *work, int time );

void s14e_800C8898( Work *work, int time )
{
    int x;

    work->act_status |= 0x20;

    if ( time == 0 )
    {
        if ( work->act.field_14 < 3 )
        {
            if ( work->act.field_14 == 1 )
            {
                work->act.motion1 = 41;
                GM_ConfigObjectAction( &work->body, ActionTable[ 41 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 39;
                GM_ConfigObjectAction( &work->body, ActionTable[ 39 ], 0, 4 );
            }
        }
        else
        {
            work->act.motion1 = 40;
            GM_ConfigObjectAction( &work->body, ActionTable[ 40 ], 0, 4 );
        }

        x = work->control.mov.vx % 30;
        if ( x < 0 ) x = -x;
        work->field_B5A = x + 10;
    }

    if ( s14e_800C6AC0( work ) )
    {
        SetModeZ14( work, s14e_800C8A10 );
    }
    else if ( work->field_B5A < time )
    {
        if ( work->target->faint <= 0 )
        {
            work->target->faint = work->param.faint;
        }
        SetModeZ14( work, s14e_800C8AD8 );
    }
}

void s14e_800CA3B8( Work *work );

void s14e_800C8A10( Work *work, int time )
{
    if ( time == 0 )
    {
        if ( work->act.field_14 < 3 )
        {
            work->act.motion1 = 46;
            GM_ConfigObjectAction( &work->body, ActionTable[ 46 ], 0, 4 );
        }
        else
        {
            work->act.motion1 = 47;
            GM_ConfigObjectAction( &work->body, ActionTable[ 47 ], 0, 4 );
        }

        GM_SeSet( &work->control.mov, 54 );
    }

    if ( time == 4 )
    {
        s14e_800CA3B8( work );
    }

    if ( work->body.is_end != 0 )
    {
        SetModeZ14( work, s14e_800C94A8 );
    }
}
void s14e_800C8AD8( Work *work, int time )
{
    unsigned short v;
    work->act.field_1E = 0;
    work->act_status |= 0x8;

    if ( time == 0 )
    {
        if ( work->act.field_14 < 3 )
        {
            if ( work->field_B5A >= 150 )
            {
                work->act.motion1 = 44;
                GM_ConfigObjectAction( &work->body, ActionTable[ 44 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 42;
                GM_ConfigObjectAction( &work->body, ActionTable[ 42 ], 0, 4 );
            }
        }
        else
        {
            if ( work->field_B5A >= 150 )
            {
                work->act.motion1 = 45;
                GM_ConfigObjectAction( &work->body, ActionTable[ 45 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 43;
                GM_ConfigObjectAction( &work->body, ActionTable[ 43 ], 0, 4 );
            }
        }
    }

    if ( work->body.is_end != 0 )
    {
        v = work->target->vital;
        work->action = s14e_800C7398;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        work->param.unknown = v;
        GM_ConfigMotionAdjust( &work->body, 0 );
    }
}
void s14e_800CA354( Work *work );
void s14e_800CA2E4( Work *work, int a1, int a2 );

void s14e_800C8BE8( Work *work, int time )
{
    CONTROL *ctrl;
    TARGET  *target;

    work->act.field_1E = 0;
    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;
    work->act_status |= 0x8;

    if ( s14e_800C6E08( work ) != 0 )
    {
        return;
    }

    target = work->target;
    if ( time == 0 )
    {
        work->act.motion1 = 15;
        GM_ConfigObjectAction( &work->body, ActionTable[ 15 ], 0, 4 );

        ctrl = &work->control;
        GM_SeSet( &ctrl->mov, 141 );

        if ( target->a_mode == 3 )
        {
            GM_SeSet( &ctrl->mov, 52 );
            s14e_800CA354( work );
        }
        else
        {
            s14e_800CA2E4( work, 5, 0 );
        }
    }

    if ( work->body.is_end != 0 )
    {
        SetModeZ14( work, s14e_800C7398 );
    }
}
void s14e_800C8CF8( Work *work, int time )
{
    ACT     *act;
    CONTROL *control;

    work->act.field_1E = 0;
    work->act_status |= 0x8;

    act = &work->act;
    control = &work->control;
    control->step = work->target->force;

    printf( s14e_dword_800DC9E4, control->step.vx, control->step.vy, control->step.vz );

    if ( time == 0 )
    {
        switch ( act->field_14 )
        {
        case 0:
            GM_SeSet( &control->mov, 52 );
            work->act.motion1 = 34;
            GM_ConfigObjectAction( &work->body, ActionTable[ 34 ], 0, 4 );
            GM_SeSet( &control->mov, 141 );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 17;
            break;
        case 1:
            work->act.motion1 = 37;
            GM_ConfigObjectAction( &work->body, ActionTable[ 37 ], 0, 4 );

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
            }
            else
            {
                s14e_800CA2E4( work, 5, 0 );
            }

            GM_SeSet( &control->mov, 141 );
            work->field_B5A = 46;
            break;
        case 3:
            GM_SeSet( &control->mov, 38 );
            work->act.motion1 = 35;
            GM_ConfigObjectAction( &work->body, ActionTable[ 35 ], 0, 4 );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 17;
            break;
        case 2:
            GM_SeSet( &control->mov, 142 );
            work->act.motion1 = 36;
            GM_ConfigObjectAction( &work->body, ActionTable[ 36 ], 0, 4 );
            s14e_800CA2E4( work, 5, 0 );
            work->field_B5A = 22;
            break;
        case 4:
            GM_SeSet( &control->mov, 144 );
            work->act.motion1 = 29;
            GM_ConfigObjectAction( &work->body, ActionTable[ 29 ], 0, 4 );
            work->field_B5A = 67;
            break;
        case 5:
            work->act.motion1 = 30;
            GM_ConfigObjectAction( &work->body, ActionTable[ 30 ], 0, 4 );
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
            GM_SeSet( &control->mov, 81 );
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
            GM_SeSet( &control->mov, 51 );
            GM_SetNoise( 100, 4, &control->mov );
            s14e_800CA2E4( work, 6, 0 );
        }
        else if ( ( control->mov.vy - control->levels[ 0 ] ) > 3000 ||
                  control->levels[ 0 ] < 0 ||
                  control->mov.vz > 2000 ||
                  control->mov.vx < -4000 ||
                  control->mov.vx > 4000 )
        {
            work->target->vital = 0;
            SetModeZ14( work, s14e_800C924C );
            return;
        }
    }

    if ( work->body.is_end )
    {
        work->act.field_1E = 1;
        work->target->force = DG_ZeroVector;

        if ( work->target->vital <= 0 )
        {
            SetModeZ14( work, s14e_800C94A8 );
        }
        else
        {
            SetModeZ14( work, s14e_800C8898 );
        }
    }
}

const char s14e_dword_800DCA30[] = "FA-MAS/BULLET * 25";
const char s14e_dword_800DCA44[] = "SOCOM/BULLET * 12";
const char s14e_dword_800DCA58[] = "RATION";

void s14e_800C924C( Work *work, int time )
{
    CONTROL *control;

    work->act.field_1E = 0;
    work->act_status |= 0x8;

    control = &work->control;
    control->step = work->target->force;

    if ( time == 0 && work->act.field_14 != 2 ) GM_SeSet( &control->mov, 142 );
    if ( time > 16 && control->grounded ) control->step = DG_ZeroVector;

    if ( work->act.motion1 < 39 )
    {
        if ( work->body.is_end )
        {
            if ( work->act.field_14 < 3 )
            {
                if ( work->act.field_14 == 1 )
                {
                    work->act.motion1 = 41;
                    GM_ConfigObjectAction( &work->body, ActionTable[ 41 ], 0, 4 );
                }
                else
                {
                    work->act.motion1 = 39;
                    GM_ConfigObjectAction( &work->body, ActionTable[ 39 ], 0, 4 );
                }
            }
            else
            {
                work->act.motion1 = 40;
                GM_ConfigObjectAction( &work->body, ActionTable[ 40 ], 0, 4 );
            }
        }
    }
    else if ( control->grounded )
    {
        work->act.field_1E = 1;
        work->target->force = DG_ZeroVector;
        GM_SeSet( &control->mov, 51 );
        s14e_800CA2E4( work, 6, 1 );
        SetModeZ14( work, s14e_800C94A8 );
    }

    if ( time >= 91 )
    {
        work->act.field_1E = 1;
        work->target->force = DG_ZeroVector;
        GM_SeSet( &control->mov, 51 );
        s14e_800CA2E4( work, 6, 1 );
        SetModeZ14( work, s14e_800C94A8 );
    }
}
void s14e_800C94A8( Work *work, int time )
{
    work->act_status |= 0x40;

    if ( time == 0 )
    {
        if ( work->act.field_14 < 3 )
        {
            if ( work->act.field_14 == 1 )
            {
                work->act.motion1 = 51;
                GM_ConfigObjectAction( &work->body, ActionTable[ 51 ], 0, 4 );
            }
            else
            {
                work->act.motion1 = 49;
                GM_ConfigObjectAction( &work->body, ActionTable[ 49 ], 0, 4 );
            }
        }
        else
        {
            work->act.motion1 = 50;
            GM_ConfigObjectAction( &work->body, ActionTable[ 50 ], 0, 4 );
        }
        GM_ConfigControlAttribute( &work->control, 0 );
        work->alert_level = 0;
    }

    if ( time == 4 ) s14e_800CA3B8( work );

    if ( time & 2 ) work->field_9E4 = 0;
    else            work->field_9E4 = 1;

    if ( time > 8 ) SetModeZ14( work, s14e_800C95B8 );
}
void s14e_800C95B8( Work *work, int time )
{
    work->act_status |= 0x40;

    if ( time == 0 )
    {
        work->field_9E4 = 0;
        work->control.mov = ZAKO14_NO_POINT;
        ZAKO14Command.watchers[ work->param.index ].field_4 = 1;
        if ( work->field_C44 == 0 ) GM_EnemyKillCount++;
    }

    if ( ZAKO14Command.watchers[ work->param.index ].field_4 == 2 )
    {
        s14e_800C6E6C( work );
        SetModeZ14( work, s14e_800C7398 );
    }
}
void s14e_800C96AC( Work *work )
{
    ACT     *act;
    CONTROL *control;
    ACTION   action;
    int      time;

    act = &work->act;
    control = &work->control;

    work->trigger = 0;
    work->vision.length = 0;
    work->target->class = TARGET_AVAIL;
    work->field_8FC = 0;
    work->act_status = 0;
    work->field_C38 = 0;

    action = work->action;

    control->height = ( work->body.height * work->scale ) / 4096;
    control->hzd_height = control->levels[ 0 ] + 750;

    time = work->time++;

    if ( action == NULL )
    {
        action = s14e_800C7398;
        work->action = s14e_800C7398;
    }

    action( work, time );

    action = work->action2;
    if ( work->action2 != NULL )
    {
        time = work->time2++;
        action( work, time );
    }

    if ( act->field_1E == 0 )
    {
        control->r_sphere = GV_NearExp2( control->r_sphere, act->field_1C );
    }
    else
    {
        control->r_sphere = -1;
    }

    if ( work->target->class & TARGET_POWER )
    {
        work->hom->flag = 1;
    }
    else
    {
        work->hom->flag = 0;
    }

    if ( act->field_04 < 0 && control->grounded ) act->field_04 = 0;

    act->field_04 -= 16;
    control->step.vy = act->field_04;

    if ( work->mark_time > 0 ) work->mark_time--;
}
void s14e_800C9838( Work *work, int time )
{
    if ( time == 0 )
    {
        work->act.motion2 = 9;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 9 ], 0, 4, 1022 );
    }
    if ( !( work->pad.press & 1 ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else if ( time < 4 )
    {
        work->vision.facedir = ( work->control.rot.vy - time * 256 ) & 4095;
    }
    else
    {
        work->vision.facedir = ( work->control.rot.vy - 1024 ) & 4095;
    }
}
void s14e_800C9904( Work *work, int time )
{
    if ( time == 0 )
    {
        work->act.motion2 = 10;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 10 ], 0, 4, 1022 );
    }
    if ( !( work->pad.press & 2 ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else if ( time < 4 )
    {
        work->vision.facedir = ( work->control.rot.vy + time * 256 ) & 4095;
    }
    else
    {
        work->vision.facedir = ( work->control.rot.vy + 1024 ) & 4095;
    }
}
void s14e_800C99D0( Work *work, int time )
{
    work->vision.length = 3000;
    if ( time == 0 )
    {
        work->act.motion2 = 11;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 11 ], 0, 4, 1022 );
    }
    if ( !( work->pad.press & 4 ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s14e_800C9A68( Work *work, int time )
{
    work->vision.length = 3000;
    if ( time == 0 )
    {
        work->act.motion2 = 14;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 14 ], 0, 4, 1022 );
    }
    if ( !( work->pad.press & 0x2000 ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s14e_800C9B00( Work *work, int time )
{
    work->vision.length = 0;
    if ( time == 0 )
    {
        work->act.motion2 = 24;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 24 ], 0, 4, 1022 );
        GM_SeSet( &work->control, 148 );
    }
    if ( work->body.time2 != 0 || !( work->pad.press & 0x40 ) )
    {
        work->pad.time = 0;
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s14e_800C9BB4( Work *work, int time )
{
    work->vision.length = 0;
    if ( time == 0 )
    {
        work->act.motion2 = 22;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 22 ], 0, 4, 1022 );
    }
    if ( time == 60 )
    {
        GM_SeSet( &work->control, 146 );
    }
    if ( work->body.time2 != 0 || !( work->pad.press & 0x80 ) )
    {
        work->pad.time = 0;
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s14e_800C9C7C( Work *work, int time )
{
    if ( time == 0 )
    {
        work->act.motion2 = 23;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 23 ], 0, 4, 1022 );
    }
    if ( work->body.time2 != 0 || !( work->pad.press & 0x400 ) )
    {
        work->pad.time = 0;
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s14e_800C9D20( Work *work, int time )
{
    work->vision.length = 0;
    if ( time == 0 )
    {
        work->act.motion2 = 19;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 19 ], 0, 4, 1022 );
    }
    if ( time == 90 )
    {
        GM_SeSet( &work->control, 146 );
    }
    if ( work->body.time2 != 0 || !( work->pad.press & 0x800 ) )
    {
        work->pad.time = 0;
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void AN_Sleep( SVECTOR *pos );

void s14e_800C9DE8( Work *work, int time )
{
    SVECTOR pos;

    work->vision.length = 0;

    if ( time == 0 )
    {
        work->act.motion2 = 19;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 19 ], 0, 4, 1022 );
    }
    if ( time == 90 )
    {
        GM_SeSet( &work->control, 146 );
    }
    if ( time == 110 )
    {
        work->act.motion2 = 20;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 20 ], 0, 4, 1022 );
    }

    if ( time > 110 )
    {
        work->act_status |= 0x10;

        if ( work->m_ctrl.info2.frame == 30 )
        {
            pos = work->control.mov;
            pos.vy += 500;
            AN_Sleep( &pos );
            GM_SeSet( &work->control, 147 );

            if ( work->sn_dis < 1000 &&
                 ( GM_PlayerStatus & 1 ) &&
                 GV_RandU( 12 ) > 10 )
            {
                work->pad.sound = 240;
            }
        }

        if ( work->pad.press & 0x1000 )
        {
            SetModeZ14( work, s14e_800C7F00 );
            work->act.motion2 = 0;
            GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
            work->action2 = 0;
            work->time2 = 0;
            work->act.motion2 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }
    }

    if ( !( work->pad.press & 0x200 ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
extern void AN_Unknown_800C3B7C( MATRIX *matrix );

void s14e_800C9FC0( Work *work )
{
    MATRIX rot;

    DG_SetPos( &work->body.objs->objs[ 6 ].world );
    DG_MovePos( &s14e_dword_800C33CC );
    ReadRotMatrix( &rot );

    AN_Unknown_800C3B7C( &rot );
}
void s14e_800CA000( Work *work, int time )
{
    int cont;

    work->vision.length = 3000;
    work->act_status |= 0x80;

    if ( time == 0 )
    {
        work->act.motion2 = 25;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 25 ], 0, 4, 1022 );
    }

    if ( time >= 1000 && time <= 1209 )
    {
        cont = time - 1000;
        if ( cont == 0  || cont == 4  || cont == 8  || cont == 12 ||
             cont == 20 || cont == 28 || cont == 36 || cont == 48 ||
             cont == 60 )
        {
            GM_SeSet( &work->control.mov, 30 );
            s14e_800C9FC0( work );
        }
    }
    else if ( time > 30 && ( time & 0x1 ) )
    {
        GM_SeSet( &work->control.mov, 30 );
        if ( time > 45 ) s14e_800C9FC0( work );
    }

    if ( !( work->pad.press & 0x800000 ) )
    {
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s14e_800CA148( Work *work, int time )
{
    work->vision.length = 3000;

    if ( time == 0 )
    {
        work->act.motion2 = 25;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 25 ], 0, 4, 1022 );
    }
    if ( time == 186 )
    {
        work->act.motion2 = 26;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 26 ], 0, 4, 0xFFFF );
    }

    if ( time == 0   || time == 4   || time == 8   || time == 12  ||
         time == 20  || time == 28  || time == 36  || time == 48  ||
         time == 60  || time == 120 || time == 122 || time == 124 ||
         time == 126 || time == 180 || time == 182 || time == 184 ||
         time == 186 )
    {
        GM_SeSet( &work->control.mov, 30 );
        s14e_800C9FC0( work );
    }

    if ( ( time > 186 && work->body.time2 != 0 ) || !( work->pad.press & 0x1000000 ) )
    {
        work->pad.time = 0;
        work->act.motion2 = 0;
        GM_ConfigObjectOverride( &work->body, ActionTable[ 0 ], 0, 4, 0 );
        work->action2 = 0;
        work->time2 = 0;
        work->act.motion2 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s14e_800CA2E4( Work *work, int unit, int count )
{
    MATRIX world;

    DG_SetPos( &work->body.objs->objs[ unit ].world );
    DG_MovePos( (SVECTOR *)&s14e_dword_800C33D4 );
    DG_RotatePos( (SVECTOR *)&s14e_dword_800C33DC );
    ReadRotMatrix( &world );
    NewBlood( &world, count );
}
void AN_Fog( SVECTOR *svec );

void s14e_800CA354( Work *work )
{
    MATRIX  world;
    SVECTOR pos;

    DG_SetPos( &work->body.objs->objs[ 1 ].world );
    DG_MovePos( &s14e_dword_800C33E4 );
    DG_RotatePos( &s14e_dword_800C33EC );
    ReadRotMatrix( &world );

    pos.vx = world.t[ 0 ];
    pos.vy = world.t[ 1 ];
    pos.vz = world.t[ 2 ];

    AN_Fog( &pos );
}
void s14e_800CA3B8( Work *work )
{
    SVECTOR   step;
    ITEM_INFO info;
    SVECTOR  *pos;

    pos = &work->control.mov;

    step = work->act.field_0C;
    step.vx += GV_RandU( 10 );
    step.vy += 100;
    step.vz += GV_RandU( 10 );
    GV_RandU( 4 );

    if ( GM_Weapons[ WP_Famas ] < 0 )
    {
        info.type = 2;
        info.id = WP_Socom;
        info.message = (char *)s14e_dword_800C33F8;
        info.num = 12;
    }
    else
    {
        info.type = 2;
        info.id = WP_Famas;
        info.message = (char *)s14e_dword_800C33FC;
        info.num = 25;
    }

    info.time = 900;
    NewItemPut( pos, &step, &info );
}
void s14e_800CA49C( Work *work, int mark )
{
    MATRIX *world;

    if ( !( work->control.map->index & GM_PlayerMap ) ) return;
    world = &work->body.objs->objs[ 6 ].world;

    if ( mark == 0 ) GM_SeSet( &work->control.mov, 83 );
    if ( work->mark_time != 0 ) GV_DestroyActor( work->mark );

    work->mark = AN_Unknown_800CA1EC( world, mark );
    work->mark_time = 30;
}
void s14e_800CA538( Work *work )
{
    int action, frame, l, r;

    action = work->act.motion1;
    frame = work->m_ctrl.info1.frame;
    l = 160 + ( work->param.index % 4 ) * 2;
    r = 160 + ( work->param.index % 4 ) * 2 + 1;

    if ( action == 1 )
    {
        if ( frame == 22 )
        {
            GM_SeSet( &work->control.mov, r );
        }
        else if ( frame == 11 )
        {
            GM_SeSet( &work->control.mov, l );
        }
    }
    else if ( action == 2 )
    {
        if ( frame == 16 )
        {
            GM_SeSet( &work->control.mov, r );
        }
        else if ( frame == 8 )
        {
            GM_SeSet( &work->control.mov, l );
        }
    }
}
void AN_Breath( MATRIX *world );

void s14e_800CA5D0( Work *work )
{
    int frame;

    if ( ZAKO14Command.alert_mode == 1 ) return;
    if ( !( work->control.map->index & GM_PlayerMap ) ) return;

    if ( work->act.motion2 == 20 )
    {
        if ( work->m_ctrl.info2.frame == 31 )
        {
            AN_Breath( &work->body.objs->objs[ 6 ].world );
        }
    }
    else if ( work->act.motion2 == 22 )
    {
        frame = work->m_ctrl.info2.frame;
        if ( frame == 15 || frame == 35 || frame == 50 || frame == 60 ||
             frame == 70 || frame == 74 || frame == 78 )
        {
            AN_Breath( &work->body.objs->objs[ 6 ].world );
        }
    }
    else if ( work->act.motion2 == 19 )
    {
        frame = work->m_ctrl.info2.frame;
        if ( frame == 30  || frame == 40 || frame == 50 || frame == 60 ||
             frame == 70  || frame == 80 || frame == 90 || frame == 95 ||
             frame == 100 || frame == 105 )
        {
            AN_Breath( &work->body.objs->objs[ 6 ].world );
        }
    }
    else
    {
        if ( ( GV_Time % 64 ) == ( work->param.index * 16 ) )
        {
            AN_Breath( &work->body.objs->objs[ 6 ].world );
        }
    }
}
void s14e_800CA718( Work *work )
{
    if ( work->vision.pad == 2 )
    {
        NewLSight( &GM_PlayerPosition, &work->control.mov, 0x8F );
    }
}
int s14e_800CA8D8( Work *work, void *func );
void s14e_800CA754( Work *work );
void s14e_800CA754( Work *work )
{
    extern void    AN_BulletSmoke( MATRIX *mtx, int arg );
    extern void   *AN_FamasFlash( MATRIX *mtx );
    extern void   *NewBulletEx( int flag, MATRIX *pos, int side, int arg3,
                                int arg4, int arg5, int damage, int arg7, int arg8 );
    extern void    GM_SeSetMode( SVECTOR *pos, int se, int mode );

    SVECTOR  rot;
    MATRIX   bullet_pos;
    MATRIX  *world;
    int      flag;

    rot = DG_ZeroVector;
    rot.vz = GV_RandU( 128 );

    world = &work->body.objs->objs[ 4 ].world;
    DG_SetPos( world );
    DG_MovePos( &s14e_dword_800C3410 );
    DG_RotatePos( &rot );
    rot.vx = GV_RandS( 16 ) + 1024;
    rot.vz = 0;
    DG_RotatePos( &rot );
    ReadRotMatrix( &bullet_pos );

    if ( GV_Time % 4 )
    {
        flag = 0x100;
        NewBulletEx( flag, &bullet_pos, 2, 1, 0, 10, work->param.damage, 10000, 750 );
    }
    else
    {
        flag = 0x100 | 0x1000;
        NewBulletEx( flag, &bullet_pos, 2, 1, 0, 10, work->param.damage, 10000, 750 );
    }

    GM_SeSetMode( &work->control.mov, 45, 1 );
    AN_BulletSmoke( world, 0 );
    AN_FamasFlash( &bullet_pos );

    s14e_800CA8D8( work, s14e_800CA754 );
}
int s14e_800CA890( Work *work, int index )
{
    int i;

    for ( i = 0; i < 8; i++ )
    {
        if ( work->putchar[ i ] == NULL )
        {
            work->putchar[ i ] = (PUTFUNC)( &s14e_dword_800C3400 )[ index ];
            return 1;
        }
    }

    return 0;
}
int s14e_800CA8D8( Work *work, void *func )
{
    int i;

    for ( i = 0; i < 8; i++ )
    {
        if ( work->putchar[ i ] == func )
        {
            work->putchar[ i ] = NULL;
            return 1;
        }
    }

    return 0;
}
void s14e_800CA90C( Work *work )
{
    int i;
    void ( *func )( Work * );

    for ( i = 0; i < 8; i++ )
    {
        func = work->putchar[ i ];
        if ( func != NULL ) func( work );
    }
}
void s14e_800CA96C( Work *work )
{
    VISION *vision;
    RADAR_SIGHT_PARAM *r_param;

    vision = &work->vision;
    r_param = &work->control.radar_param;

    r_param->dir = vision->facedir;
    r_param->dis = vision->length;
    r_param->range = vision->range * 2;
    r_param->r = 0;
}
void s14e_800CA998( Work *work )
{
    if ( work->modetime[ 7 ] & 0x4 )
    {
        if ( work->target->damaged & ( TARGET_CAPTURE | TARGET_POWER ) )
        {
            work->modetime[ 6 ] |= 0x4;
        }
        else if ( ( work->touch.damaged & TARGET_TOUCH ) &&
                  ( GM_PlayerStatus & ( PLAYER_MOVE | PLAYER_CB_BOX ) ) != PLAYER_CB_BOX )
        {
            work->modetime[ 6 ] |= 0xC;
        }
    }
}
int s14e_800CAA1C( HZD_HDL *hzd, SVECTOR *vec1, SVECTOR *vec2 )
{
    int from, to;

    from = HZD_GetAddress( hzd, vec1, -1 );
    to   = HZD_GetAddress( hzd, vec2, -1 );
    from &= 0xFF;
    to   &= 0xFF;
    return HZD_ZoneDistance( hzd, from, to );
}
void s14e_800CAA7C( Work *work )
{
    CONTROL *control;

    if ( !( work->modetime[ 7 ] & 0x1 ) ) return;
    if ( work->act_status & 0x68 ) return;

    control = &work->control;
    if ( !( control->map->index & GM_PlayerMap ) ) return;
    if ( GM_NoisePower == 0 ) return;

    switch ( GM_NoisePower )
    {
    case 5:
        if ( GV_DiffVec3( &GM_NoisePosition, &control->mov ) < 500 ) work->modetime[ 6 ] |= 0x1;
        break;
    case 200:
        if ( GV_DiffVec3( &GM_NoisePosition, &control->mov ) < 8000 ) work->modetime[ 6 ] |= 0x1;
        break;
    case 100:
        if ( GV_DiffVec3( &GM_NoisePosition, &control->mov ) >= 8000 ) break;
        if ( s14e_800CAA1C( control->map->hzd, &control->mov, &GM_NoisePosition ) >= 300 ) break;
        work->modetime[ 6 ] |= 0x1;
        GM_NoiseLength = 0;
        GM_NoisePower = 0;
        break;
    case 255:
        work->modetime[ 6 ] |= 0x1;
        break;
    }
}
void s14e_800CABFC( Work *work )
{
    if ( !( work->modetime[ 7 ] & 0x2 ) ) return;
    if ( work->vision.pad != 2 ) return;
    if ( !( GM_PlayerStatus & PLAYER_CB_BOX ) ) return;

    if ( GV_DiffVec3( &work->player_pos, &GM_PlayerPosition ) > 50 ||
         work->player_dir != GM_WhereList[ 0 ]->rot.vy )
    {
        if ( ZAKO14Command.alert_mode == 1 ) return;
        work->player_pos = GM_PlayerPosition;
        work->player_dir = GM_WhereList[ 0 ]->rot.vy;
        work->modetime[ 6 ] |= 0x2;
    }
    else if ( GV_DiffVec3( &work->control.mov, &GM_PlayerPosition ) < 1500 )
    {
        work->modetime[ 6 ] |= 0x40;
    }

    work->vision.pad = 0;
    work->modetime[ 6 ] |= 0x80;
}
void s14e_800CAD24( Work *work )
{
    HZD_HDL *hzd;
    SVECTOR *pos;
    VISION  *vis;

    if ( !( work->modetime[ 7 ] & 0x10 ) || work->think2 == 5 ) return;

    hzd = work->control.map->hzd;
    pos = &work->control.mov;
    vis = &work->vision;

    if ( AsiatoCheck( hzd, pos ) &&
         SearchNearAsiato( hzd, pos, vis->facedir, vis->range, vis->length ) >= 0 )
    {
        work->modetime[ 6 ] |= 0x10;
    }
}
extern COMMANDER ZAKO14Command;
void s14e_800CAA7C( Work *work );
void s14e_800CA998( Work *work );
void s14e_800CABFC( Work *work );
void s14e_800CAD24( Work *work );

void s14e_800CADD0( Work *work )
{
    work->modetime[ 6 ] = 0;
    s14e_800CAA7C( work );
    if ( ZAKO14Command.alert_mode != 1 )
    {
        s14e_800CA998( work );
        s14e_800CABFC( work );
        s14e_800CAD24( work );
    }
}
void s14e_800CAE24( Work *work )
{
    switch ( work->vision.pad )
    {
    case 0:
        if ( work->field_B94 != 2 || !( GM_PlayerStatus & PLAYER_INTRUDE ) || work->vision.length == 0 )
        {
            work->field_B94 = 0;
            work->alert_level -= 4;
        }
        break;

    case 1:
        work->field_B94 = 1;
        work->alert_level--;
        break;

    case 2:
        work->field_B94 = 2;
        work->alert_level++;
        break;
    }

    if ( work->alert_level < 0 )
    {
        work->alert_level = 0;
    }
    else if ( work->alert_level > 255 )
    {
        work->alert_level = 255;
    }
}
extern int HZD_OnlineHazardCheck( HZD_HDL *hzd, SVECTOR *a, SVECTOR *b, int chk, int seg );

void s14e_800CAEF4( Work *work )
{
    SVECTOR  tmp;
    CONTROL *control;
    SVECTOR *pos;
    int      dir, dis, height;
    MAP     *map;

    control = &work->control;
    pos = &GM_PlayerPosition;
    GV_SubVec3( pos, &control->mov, &tmp );

    dir = GV_VecDir2( &tmp );
    work->sn_dir = dir;

    dis = GV_VecLen3( &tmp );
    work->sn_dis = dis;

    height = pos->vy - work->control.mov.vy;
    if ( height < 0 ) height = work->control.mov.vy - pos->vy;

    if ( !( work->control.map->index & GM_PlayerMap ) )
    {
        work->vision.pad = 0;
        return;
    }

    if ( GM_PlayerStatus & PLAYER_INTRUDE )
    {
        work->vision.pad = 0;
        return;
    }

    if ( ( ZAKO14Command.time % ZAKO14Command.n_watchers ) != work->param.index )
    {
        return;
    }

    if ( dis > ( ZAKO14_EYE_LENGTH + 2000 ) )
    {
        work->vision.pad = 0;
        return;
    }

    if ( height > 2000 )
    {
        work->vision.pad = 0;
        return;
    }

    if ( dis >= 500 && GV_DiffDirAbs( work->vision.facedir, dir ) >= work->vision.range )
    {
        work->vision.pad = 0;
        return;
    }

    map = work->control.map;
    if ( !HZD_OnlineHazardCheck( map->hzd, pos, &control->mov, 15, 4 ) &&
         !GM_OnlineTargetCheckAny( &control->mov, pos, map->index, &tmp ) )
    {
        if ( dis > work->vision.length )
        {
            work->vision.pad = 1;
        }
        else
        {
            work->vision.pad = 2;
        }
    }
    else
    {
        work->vision.pad = 0;
    }
}
void s14e_800CAEF4( Work *work );
void s14e_800CDC08( Work *work );
void s14e_800C96AC( Work *work );

void s14e_800CB0BC( Work *work )
{
    if ( work->act.motion1 < 49 )
    {
        s14e_800CA96C( work );
        s14e_800CAEF4( work );
        s14e_800CADD0( work );
        s14e_800CAE24( work );
        s14e_800CDC08( work );
        s14e_800CA90C( work );
    }
    s14e_800C96AC( work );
}
void s14e_800CB128( Work *work )
{
    TARGET  *trg;
    int      turn, motion1;
    CONTROL *control;

    trg = work->target;
    turn = 0;

    if ( !( trg->damaged & TARGET_PUSH ) ) return;

    GV_AddVec3( &trg->offset, &work->control.step, &work->control.step );
    trg->damaged &= ~TARGET_PUSH;

    motion1 = work->act.motion1;
    if ( motion1 == 1 || motion1 == 2 )
    {
        if ( trg->offset.pad != 0 )
        {
            if ( GV_Time & 256 )
            {
                if ( work->param.index & 1 )
                {
                    turn = trg->offset.pad * 1024;
                }
                else
                {
                    turn = ( trg->offset.pad + 2 ) * 1024;
                }
            }
            else
            {
                if ( work->param.index & 1 )
                {
                    turn = ( trg->offset.pad + 2 ) * 1024;
                }
                else
                {
                    turn = trg->offset.pad * 1024;
                }
            }

            turn &= 4095;
        }

        control = &work->control;
        control->turn.vy = turn;
        control->r_sphere = GV_NearExp2( control->r_sphere, work->act.field_1C );
    }
}
