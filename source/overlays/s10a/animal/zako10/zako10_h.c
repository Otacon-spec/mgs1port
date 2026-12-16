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


void s10a_800CA640( Work *work, int time );

void s10a_800CADC4( Work *work )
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
        action = s10a_800CA640;
        work->action = s10a_800CA640;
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
