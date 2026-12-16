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



int s10a_800CC998( Work *work )
{
    SVECTOR  diff;
    HZD_HDL *hzd;
    SVECTOR *tpos;
    int      current, target;
    int      next, next2, next3;
    HZD_ZON *zone;
    CONTROL *control;
    int      reach;

    hzd = work->control.map->hzd;

    if ( work->target_map == work->control.map->index )
    {
        tpos = &work->target_pos;
        target = work->target_addr;
    }
    else
    {
        tpos = &work->target_pos;
        next = ZAKO14FindRoute( work->control.map->index, work->target_map );
        target = ( next << 8 ) | next;

        zone = &hzd->def->zones[ next ];
        tpos->vx = zone->x;
        tpos->vy = zone->y;
        tpos->vz = zone->z;
    }

    control = &work->control;

    current = work->current_addr = HZD_GetAddress( hzd, &control->mov, work->current_addr );
    reach = HZD_ReachTo( hzd, current, work->next_addr );
    if ( target != work->last_addr || reach <= 0 )
    {
        work->last_addr = target;

        if ( HZD_ReachTo( hzd, current, target ) < 2 )
        {
            if ( work->target_map == work->control.map->index )
            {
                work->next_pos = *tpos;
                work->next_addr = target;
                GV_SubVec3( &work->next_pos, &control->mov, &diff );
                work->pad.dir = GV_VecDir2( &diff );
                return -1;
            }

            next2 = ZAKO14FindRoute( work->target_map, control->map->index );
            control->map = GM_GetMap( work->target_map );

            zone = &control->map->hzd->def->zones[ next2 ];
            control->mov.vx = zone->x;
            control->mov.vy = zone->y;
            control->mov.vz = zone->z;

            work->current_addr = -1;
            work->last_addr = -1;

            return control->rot.vy;
        }

        next3 = HZD_Navigate( hzd, current, target, &control->mov );
        zone = &hzd->def->zones[ next3 ];

        if ( work->chase_dis == 4000 )
        {
            work->next_pos.vx = zone->x + 250;
            work->next_pos.vy = zone->y;
            work->next_pos.vz = zone->z + 250;
        }
        else
        {
            work->next_pos.vx = zone->x;
            work->next_pos.vy = zone->y;
            work->next_pos.vz = zone->z;
        }

        work->next_pos.vx = zone->x;
        work->next_pos.vy = zone->y;
        work->next_pos.vz = zone->z;

        work->next_addr = ( next3 & 0xFF ) | ( ( next3 & 0xFF ) << 8 );
    }

    GV_SubVec3( &work->next_pos, &work->control.mov, &diff );

    tpos = &diff;
    return GV_VecDir2( tpos );
}
