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


int  s10a_800CB370( Work *work, int index );

void s10a_800C99B0( Work *work )
{
    ACT *act = &work->act;

    GV_ZeroMemory( act, 0x24 );
    work->act.field_00 = 0;
    act->field_1C = 0x1C2;
    act->field_1E = 1;
    work->action = 0;
    work->action2 = 0;
    work->time = 0;
    work->time2 = 0;
}

int s10a_800C9A0C(Work *work, int name, int where)
{
  SVECTOR indices;
  OBJECT *body;
  OBJECT *weapon;
  CONTROL *control;
  int lp;
  int i;
  char *opt;
  control = &work->control;
  if (GM_InitControl(control, name, where) < 0)
  {
    return -1;
  }
  GM_ConfigControlString(control, GCL_GetOption('p'), GCL_GetOption('d'));
  GM_ConfigControlAttribute(control, (RADAR_VISIBLE | RADAR_SIGHT) | RADAR_ALL_MAP);
  GM_ConfigControlInterp(control, 4);
  control->seg_flag = HZD_SEG_NO_NAVIGATE;
  GM_ConfigControlTrapCheck(control);
  body = &work->body;
  weapon = &work->weapon;
  GM_InitObject(body, KMD_IPPANHEI, BODY_FLAG, MOTION_DATA);
  GM_ConfigObjectJoint(body);
  GM_ConfigMotionControl(body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots);
  GM_ConfigObjectLight(body, work->light);
  work->param.low_poly = 0;
  if (opt = GCL_GetOption('y'))
  {
    work->param.low_poly = GCL_StrToInt(opt);
  }
  lp = work->param.low_poly;
    if ( lp == 1 )
    {
        work->lod_models[ 1 ] = body->objs->def;
        work->lod_models[ 0 ] = GV_GetCache( GV_CacheID( KMD_LOPRYHEI, 'k' ) );
        work->lod = lp;
    }

    work->hom = GM_AllocHomingTarget( &body->objs->objs[ 6 ].world, control );
    GM_InitObject( weapon, KMD_FAMAS, WEAPON_FLAG, 0 );
    GM_ConfigObjectLight( weapon, work->light );
    GM_ConfigObjectRoot( weapon, body, 4 );

    for ( i = 0; i < 0; i++ )
    {
        work->putchar[ i ] = NULL;
    }

    indices.vx = 0;
    indices.vy = 6;
    indices.vz = 12;
    indices.pad = 15;
    work->shadow = NewShadow2( control, body, indices, &work->shadow_enable );
    work->glight = NewGunLight( &body->objs->objs[ 4 ].world, &work->glight_enable );
    s10a_800CB370( work, 0 );
    s10a_800C99B0( work );
    return 0;
}

void s10a_800C9C2C( Work *work )
{
    ZAKO14ResetWorkID( work->param.index );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
    GM_FreeObject( &work->weapon );
    GM_FreeTarget( work->target );
    GV_DestroyActor( work->glight );
    GV_DestroyActor( work->shadow );
    GM_FreeHomingTarget( work->hom );
}

void s10a_800C9CA0( Work *work )
{
    s10a_800C9C2C( work );
}
