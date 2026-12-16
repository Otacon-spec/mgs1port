#include "game/game.h"
#include "zako10.h"
#include "game/item.h"
#include "include/linkvar.h"
#include "enemy/asiato.h"
#include <stdio.h>
#include "mts/mts.h"
#include "libgcl/libgcl.h"
#include "include/strcode.h"
#include "chara/snake/shadow.h"
#include "enemy/glight.h"
#include "enemy/eyeflash.h"

#define __ZAKO_BUGFIX__
#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )

extern void *NewLSight( SVECTOR *from, SVECTOR *to, int color );
extern void   *AN_Unknown_800CA1EC( MATRIX *world, int mark );
extern void   *NewItemPut( SVECTOR *pos, SVECTOR *step, Item_Info *info );
extern CONTROL *GM_WhereList[ 96 ];
extern COMMANDER ZAKO14Command;
extern int HZD_OnlineHazardCheck( HZD_HDL *hzd, SVECTOR *a, SVECTOR *b, int chk, int seg );
extern short ActionTable[];
extern void *NewShadow2(CONTROL *control, OBJECT *parent, SVECTOR indices, int **enabled);
extern void *NewGunLight(MATRIX *world, int **pvisible);
extern void *NewEyeflash(MATRIX *world, SVECTOR *arg1, const char *texture, int arg3);

void s10a_800C9540( Work *work )
{
    if ( work->field_C34 != 0 && ((int *)&ZAKO14Command)[ 0x12C / 4 ] > 0 )
    {
        work->field_9E4 = 1;
        GM_ConfigControlAttribute( &work->control, 13 );
        work->field_C34 = 0;
        work->act_status = 0;
    }
}
extern void AN_Breath(MATRIX *matrix);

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



void s10a_800C9598( DG_OBJS *objs, DG_DEF *def )
{
    DG_OBJ *obj;
    int i;

    DG_FreeObjsPacket( objs, 0 );
    DG_FreeObjsPacket( objs, 1 );

    objs->def = def;
    obj = objs->objs;
    for ( i = 0; i < 16; i++ )
    {
        obj->model = &def->model[ i ];
        obj->n_packs = def->model[ i ].n_faces;
        obj++;
    }
}

void s10a_800C9614( Work *work )
{
    if ( work->field_9E4 != 0 )
    {
        if ( work->param.low_poly == 1 )
        {
            if ( ( GM_GameStatus & STATE_CAM_CHANGE ) || GM_Camera.first_person )
            {
                if ( work->lod != 1 )
                {
                    work->lod = 1;
                    s10a_800C9598( work->body.objs, work->lod_models[ 1 ] );
                }
            }
            else
            {
                if ( work->lod != 0 )
                {
                    work->lod = 0;
                    s10a_800C9598( work->body.objs, work->lod_models[ 0 ] );
                }
            }
        }
        DG_VisibleObjs( work->body.objs );
        DG_VisibleObjs( work->weapon.objs );
        *work->shadow_enable = 1;
        *work->glight_enable = 1;
    }
    else
    {
        DG_InvisibleObjs( work->body.objs );
        DG_InvisibleObjs( work->weapon.objs );
        *work->shadow_enable = 0;
        *work->glight_enable = 0;
    }
}

extern void s10a_800CBC08( Work *work );
extern void s10a_800CBB9C( Work *work );
extern void s10a_800C9614( Work *work );

extern SVECTOR ZAKO14_TARGET_SIZE;
extern SVECTOR ZAKO14_TARGET_FORCE;
extern SVECTOR ZAKO14_ATTACK_SIZE;
extern SVECTOR ZAKO14_ATTACK_FORCE;
extern SVECTOR ZAKO14_TOUCH_SIZE;
extern SVECTOR ZAKO14_TOUCH_FORCE;

void s10a_800C974C( Work *work )
{
    CONTROL *control;
    TARGET  *target;
    TARGET  *touch;
    VECTOR   scale;

    control = &work->control;

    if ( GM_CheckMessage( &work->actor, control->name, HASH_KILL ) )
    {
        GV_DestroyActor( &work->actor );
        return;
    }

    s10a_800C9540( work );

    if ( work->field_C34 == 0 )
    {
        s10a_800CBC08( work );
        GM_ActControl( control );
        GM_ActObject2( &work->body );
        GM_ActObject2( &work->weapon );
        DG_GetLightMatrix2( &control->mov, work->light );
        s10a_800CBB9C( work );
        target = work->target;
        GM_MoveTarget( target, &control->mov );
        GM_PushTarget( target );
        if ( target->class & TARGET_TOUCH )
        {
            touch = &work->touch;
            if ( work->touch.class & TARGET_TOUCH )
            {
                if ( touch->damaged & TARGET_TOUCH )
                {
                    touch->damaged &= ~TARGET_TOUCH;
                }
                GM_MoveTarget( touch, &control->mov );
                GM_TouchTarget( touch );
            }
        }
        scale.vx = scale.vy = scale.vz = work->scale;
        ScaleMatrix( &work->body.objs->world, &scale );
    }

    s10a_800C9614( work );
}

void s10a_800C9884( Work *work )
{
    TARGET *target;
    TARGET *trg;
    int     life, faint;

    target = work->target;
    life = work->param.life;
    faint = work->param.faint;
    GM_SetTarget( target, TARGET_FLAG, ENEMY_SIDE, &ZAKO14_TARGET_SIZE );
    GM_SetPowerTarget( target, POWER_DECREASE, -1, life, faint, &ZAKO14_TARGET_FORCE );
    GM_SetCaptureTarget( target, -1, faint, NULL, NULL );
    GM_TargetBody( target, &work->body.objs->objs[ 1 ].world );

    trg = &work->attack;
    GM_SetTarget( trg, TARGET_POWER, PLAYER_SIDE, &ZAKO14_ATTACK_SIZE );
    GM_SetPowerTarget( trg, POWER_CONST | POWER_EXPLODE, 5, 0, 3, &ZAKO14_ATTACK_FORCE );

    trg = &work->touch;
    GM_SetTarget( trg, TARGET_TOUCH, ENEMY_SIDE, &ZAKO14_TOUCH_SIZE );
    GM_SetPowerTarget( trg, POWER_CONST | POWER_EXPLODE, 5, 0, 0, &ZAKO14_TOUCH_FORCE );
}
