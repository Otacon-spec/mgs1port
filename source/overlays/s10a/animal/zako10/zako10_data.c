#include "game/game.h"
#include "zako10.h"
#include "game/item.h"
#include "include/linkvar.h"
#include "enemy/asiato.h"

extern void *NewLSight( SVECTOR *from, SVECTOR *to, int color );
extern void   *AN_Unknown_800CA1EC( MATRIX *world, int mark );
extern void   *NewItemPut( SVECTOR *pos, SVECTOR *step, Item_Info *info );
extern CONTROL *GM_WhereList[ 96 ];
extern COMMANDER ZAKO14Command;

void s10a_800CADC4( Work *work );
void s10a_800CDC74( Work *work );
void s10a_800CAFA8( Work *work, int mark );
void s10a_800CB044( Work *work );
void s10a_800CB0DC( Work *work );
void s10a_800CB224( Work *work );
void s10a_800CB260( Work *work );
int  s10a_800CB3B8( Work *work, void *func );
extern void AN_Breath(MATRIX *matrix);

int s10a_dword_800C3448[8] = {
    0x00000fa0, 0x00000fa0, 0x00001b58, 0x00001f40,
    0x00001f40, 0x00001f40, 0x00001f40, 0x00001f40,
};
int s10a_dword_800C3468[6] = {
    0x000f012c, 0x003c001e, 0x0000005a,
    0x75307d01, 0x00010000, 0x00020001,
};
short ActionTable[48] = { 0 };
int s10a_dword_800C34E0 = 2;

int s10a_dword_800C34E4 = (int)s10a_800CB044;
int s10a_dword_800C34E8 = (int)s10a_800CB0DC;
int s10a_dword_800C34EC = (int)s10a_800CB224;
int s10a_dword_800C34F0 = (int)s10a_800CB260;
int s10a_dword_800C34F4 = 0xFE0C0005;
int s10a_dword_800C34F8 = 0x00000050;

void s10a_800CAFA8( Work *work, int mark )
{
    MATRIX *world;

    if ( !( work->control.map->index & GM_PlayerMap ) ) return;
    world = &work->body.objs->objs[ 6 ].world;

    if ( mark == 0 ) GM_SeSet( &work->control.mov, 83 );
    if ( work->mark_time != 0 ) GV_DestroyActor( work->mark );

    work->mark = AN_Unknown_800CA1EC( world, mark );
    work->mark_time = 30;
}

void s10a_800CB044( Work *work )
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

void s10a_800CB0DC( Work *work )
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

void s10a_800CB224( Work *work )
{
    if ( work->vision.pad == 2 )
    {
        NewLSight( &GM_PlayerPosition, &work->control.mov, 0x8F );
    }
}


void s10a_800CB260( Work *work )
{
    extern void    AN_BulletSmoke( MATRIX *mtx, int arg );
    extern void   *AN_FamasFlash( MATRIX *mtx );
    extern void   *NewBulletEnemy( MATRIX *world, int side, int color, int type, int test );
    extern void    GM_SeSetMode( SVECTOR *pos, int se, int mode );
    extern void    ReadRotMatrix( MATRIX *mtx );

    SVECTOR  rot;
    MATRIX   bullet_pos;
    MATRIX  *world;

    rot = DG_ZeroVector;
    rot.vx = GV_RandS( 16 );
    rot.vz = GV_RandU( 128 );

    world = &work->body.objs->objs[ 4 ].world;
    DG_SetPos( world );
    DG_MovePos( &s10a_dword_800C34F4 );
    DG_RotatePos( &rot );
    ReadRotMatrix( &bullet_pos );

    if ( GV_Time & 3 )
    {
        NewBulletEnemy( &bullet_pos, 2, 1, 0, 1 );
    }
    else
    {
        NewBulletEnemy( &bullet_pos, 2, 1, 0, 0 );
    }

    GM_SeSetMode( &work->control.mov, 45, 1 );
    AN_BulletSmoke( world, 0 );
    AN_FamasFlash( &bullet_pos );

    s10a_800CB3B8( work, s10a_800CB260 );
}

int s10a_800CB370( Work *work, int index )
{
    int i;

    for ( i = 0; i < 8; i++ )
    {
        if ( work->putchar[ i ] == NULL )
        {
            work->putchar[ i ] = (PUTFUNC)( &s10a_dword_800C34E4 )[ index ];
            return 1;
        }
    }

    return 0;
}
int s10a_800CB3B8( Work *work, void *func )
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
void s10a_800CB3EC( Work *work )
{
    int i;
    void ( *func )( Work * );

    for ( i = 0; i < 8; i++ )
    {
        func = work->putchar[ i ];
        if ( func != NULL ) func( work );
    }
}
void s10a_800CB44C( Work *work )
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
void s10a_800CB478( Work *work )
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
int s10a_800CB4FC( HZD_HDL *hzd, SVECTOR *vec1, SVECTOR *vec2 )
{
    int from, to;

    from = HZD_GetAddress( hzd, vec1, -1 );
    to   = HZD_GetAddress( hzd, vec2, -1 );
    from &= 0xFF;
    to   &= 0xFF;
    return HZD_ZoneDistance( hzd, from, to );
}
void s10a_800CB55C( Work *work )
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
        if ( s10a_800CB4FC( control->map->hzd, &control->mov, &GM_NoisePosition ) >= 300 ) break;
        work->modetime[ 6 ] |= 0x1;
        GM_NoiseLength = 0;
        GM_NoisePower = 0;
        break;
    case 255:
        work->modetime[ 6 ] |= 0x1;
        break;
    }
}
void s10a_800CB6DC( Work *work )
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
void s10a_800CB804( Work *work )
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
void s10a_800CB55C( Work *work );
void s10a_800CB478( Work *work );
void s10a_800CB6DC( Work *work );
void s10a_800CB804( Work *work );

void s10a_800CB8B0( Work *work )
{
    work->modetime[ 6 ] = 0;
    s10a_800CB55C( work );
    if ( ZAKO14Command.alert_mode != 1 )
    {
        s10a_800CB478( work );
        s10a_800CB6DC( work );
        s10a_800CB804( work );
    }
}
void s10a_800CB904( Work *work )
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

void s10a_800CB9D4( Work *work )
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
void s10a_800CB9D4( Work *work );
void s10a_800CDC74( Work *work );
void s10a_800CADC4( Work *work );

void s10a_800CBB9C( Work *work )
{
    if ( work->act.motion1 < 49 )
    {
        s10a_800CB44C( work );
        s10a_800CB9D4( work );
        s10a_800CB8B0( work );
        s10a_800CB904( work );
        s10a_800CDC74( work );
        s10a_800CB3EC( work );
    }
    s10a_800CADC4( work );
}
void s10a_800CBC08( Work *work )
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

COMMANDER SECTION(".bss") ZAKO14Command;
