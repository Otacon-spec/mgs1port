#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"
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
