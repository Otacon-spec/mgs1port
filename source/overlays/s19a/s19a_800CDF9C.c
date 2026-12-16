/* s10a_800CA358.c  —  zako10-style actor startup blob (3 functions)
 *
 * Retail 0x800CDF9C..0x800CE2F8 (215 instructions), one linker object:
 *
 *   0x800CDF9C  s10a_800CA358  (27 insns)  per-frame sub-think dispatcher
 *   0x800CE008  s19a_800CE008  (75 insns)  target / capture / power setup
 *   0x800CE134  s19a_800CE134  (113 insns) actor init, zone snap + reset count
 *
 * Work is zako10's layout (ZAKO10_WORK): PARAM is 14 bytes, so every member
 * from VISION on sits 4 bytes lower than the zako14 offsets — vision 0xB88,
 * alert_level 0xB94, start_pos 0xBD4, target_pos 0xBDC, field_BE8 0xBE4,
 * start_map 0xBE8, last_addr 0xBEC, target_addr 0xBF0, next_addr 0xC0C,
 * next_pos 0xC18 and field_C44 (short) 0xC3C.
 *
 * s14e_800C6A34 / s14e_800C6DB0 are the ported s14e helpers that also live
 * in this overlay (see s19a_800CDC70.c / s19a_800CDF44.c); s19a_800CDD54 is
 * the local target-hit reaction.  All three take the raw work pointer.
 *
 * Verified against the immutable target (build/canonical_targets/s19a.bin,
 * base 0x800C3208): 215/215 words byte-identical, including every relocation
 * word, and the whole s19a overlay relinks to the canonical SHA256.
 */

#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"
#include <stdio.h>

extern COMMANDER ZAKO14Command;

extern SVECTOR ZAKO14_TARGET_SIZE;
extern SVECTOR ZAKO14_TARGET_FORCE;
extern SVECTOR ZAKO14_ATTACK_SIZE;
extern SVECTOR ZAKO14_ATTACK_FORCE;
extern SVECTOR ZAKO14_TOUCH_SIZE;
extern SVECTOR ZAKO14_TOUCH_FORCE;

extern int ZAKO14_PlayerAddress;

extern int s14e_800C6A34( char *work );
extern int s19a_800CDD54( char *work );
extern int s14e_800C6DB0( char *work );

/* 0x800CDF9C -- per-frame sub-think chain; keeps the target available as
 * soon as any of the three subordinate states reports a hit. */
int s10a_800CA358( Work *work )
{
    if ( s14e_800C6A34( (char *)work ) | s19a_800CDD54( (char *)work )
         | s14e_800C6DB0( (char *)work ) )
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }

    return 0;
}

/* 0x800CE008 -- body/attack/touch target setup (byte-identical twin of
 * s19a_800CD180 in s19a_800CD048.c). */
void s19a_800CE008( Work *work )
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

/* 0x800CE134 -- actor init: snap to the bound-out zone, reset the think
 * counters, then consume one reset credit from param.g_flag. */
void s19a_800CE134( Work *work )
{
    HZD_ZON *zone;
    CONTROL *ctrl;
    int      addr;
    int      val;
    char     reset_num;

    ctrl = &work->control;
    work->field_9E4 = 1;
    GM_ConfigControlAttribute( ctrl, 0xD );

    s19a_800CE008( work );

    addr = HZD_BoundOutZone( ZAKO14Command.map->hzd, ZAKO14_PlayerAddress & 0xFF,
                             ZAKO14Command.zones[ ZAKO14Command.far_zone ], 200 );

    zone = &ctrl->map->hzd->def->zones[ addr ];
    ctrl->mov.vx = zone->x;
    ctrl->mov.vy = zone->y + 1000;
    ctrl->mov.vz = zone->z;
    ctrl->levels[ 0 ] = zone->y;

    ctrl->map = GM_GetMap( work->start_map );

    work->param.item = 1;
    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    work->think4 = 0;
    work->count3 = 0;
    work->next_node = work->n_nodes - 1;

    work->target_addr = work->field_BE8;
    work->target_pos = work->start_pos;

    work->alert_level = 0;
    work->vision.facedir = 0;
    work->vision.range = 512;
    work->pad.sound = 0;
    work->pad.field_4 = 1;
    work->field_C44 = 0;
    work->target_map = work->start_map;
    work->vision.length = ZAKO14_EYE_LENGTH;
    work->next_pos = work->start_pos;

    val = work->field_BE8;
    work->next_addr = val;
    work->last_addr = val;

    reset_num = work->param.g_flag;
    if ( reset_num != 0xFF )
    {
        if ( !reset_num )
        {
            printf( " Err Err Enemy Reset Num Err CALL KOREKADOOOOOOOOOO!!\n" );
        }
        else
        {
            work->param.g_flag = reset_num - 1;
        }
    }
}
