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


int  s10a_800CA358( Work *work );
void s10a_800CA640( Work *work, int time );

void s10a_800CAA88( Work *work, int time )
{
    CONTROL *ctrl = &work->control;
    unsigned short usdir;

    work->target->class |= TARGET_FLAG;
    work->vision.length = ZAKO14_EYE_LENGTH;

    if ( time == 0 )
    {
        work->act.motion1 = 16;
        GM_ConfigObjectAction( &work->body, ActionTable[ 12 ], 0, 4 );
    }

    if ( s10a_800CA358( work ) == 0 )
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
        work->action = s10a_800CA640;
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
