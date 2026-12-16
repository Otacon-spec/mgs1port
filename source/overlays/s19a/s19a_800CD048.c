/* s19a_800CD048.c
 *
 * zako19 actor update (retail 0x800CD048, 78 instructions) and the
 * target/capture/power setup helper that follows it in the same retail
 * blob (0x800CD180, 75 instructions, byte-identical to the copy at
 * 0x800CE008 in s10a_800CA358.s).
 *
 * Work is zako10's layout (ZAKO10_WORK): PARAM is 14 bytes and every
 * member from VISION on sits 4 bytes lower than the zako14 comments in
 * animal/zako14/zako.h, so field_C34 is 0xC30, field_BE8 is 0xBE4,
 * start_map is 0xBE8, target_addr 0xBF0 and target_map 0xBF4.
 */

#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"
#include "include/strcode.h"
#include <stdio.h>

extern SVECTOR ZAKO14_TARGET_SIZE;
extern SVECTOR ZAKO14_TARGET_FORCE;
extern SVECTOR ZAKO14_ATTACK_SIZE;
extern SVECTOR ZAKO14_ATTACK_FORCE;
extern SVECTOR ZAKO14_TOUCH_SIZE;
extern SVECTOR ZAKO14_TOUCH_FORCE;

extern void s19a_800CCE34( Work *work );
extern void s10a_800C9614( Work *work );
extern void Zako11EActionMain_800D8830( Work *work );
extern void Zako11EPushMove_800D889C( Work *work );

/* 0x800CD048 -- per frame update, actor entry point. */
void s19a_800CD048( Work *work )
{
    CONTROL *control;
    TARGET  *target;
    TARGET  *touch;
    VECTOR   scale;

    control = &work->control;

    if ( GM_CheckMessage( work, control->name, HASH_KILL ) )
    {
        GV_DestroyActor( work );
        return;
    }

    s19a_800CCE34( work );

    if ( work->field_C34 == 0 )
    {
        Zako11EPushMove_800D889C( work );
        GM_ActControl( control );
        GM_ActObject2( &work->body );
        GM_ActObject2( &work->weapon );
        DG_GetLightMatrix2( &control->mov, work->light );
        Zako11EActionMain_800D8830( work );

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

/* 0x800CD180 -- target, capture, attack and touch setup. */
void s19a_800CD180( Work *work )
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
