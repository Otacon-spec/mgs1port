#include "game/game.h"
#include "../s10a/animal/zako10/zako10.h"
#include "libgcl/libgcl.h"
#include "include/strcode.h"
#include "chara/snake/shadow.h"
#include "enemy/glight.h"

#define MOTION_DATA OAR_ENEMY
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )

extern void *NewShadow2(CONTROL *control, OBJECT *parent, SVECTOR indices, int **enabled);
extern void *NewGunLight(MATRIX *world, int **pvisible);
extern void  s10a_800CB370( Work *work, int arg1 );
extern void  s14e_800C5DAC( Work *work );

int s19a_800CD308(Work *work, int name, int where)
{
    SVECTOR indices;
    OBJECT *body;
    OBJECT *weapon;
    CONTROL *control;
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
    if ((opt = GCL_GetOption('y')))
    {
        work->param.low_poly = GCL_StrToInt(opt);
    }
    work->param.low_poly = 1;
    work->lod_models[ 1 ] = body->objs->def;
    work->lod_models[ 0 ] = GV_GetCache( GV_CacheID( KMD_LOPRYHEI, 'k' ) );
    work->lod = 1;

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
    s14e_800C5DAC( work );
    return 0;
}
