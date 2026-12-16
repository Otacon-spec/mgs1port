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


void s10a_800CAA80( Work *work, int time );
void s10a_800CAB70( Work *work, int time );
void s10a_800CAB78( Work *work, int time );
void s10a_800CAF50( Work *work, int time );
void s10a_800CAF58( Work *work, int time );
void s10a_800CAF60( Work *work, int time );
void s10a_800CAF68( Work *work, int time );
void s10a_800CAF70( Work *work, int time );
void s10a_800CAF78( Work *work, int time );
void s10a_800CAF80( Work *work, int time );
void s10a_800CAF88( Work *work, int time );
void s10a_800CAF90( Work *work, int time );
void s10a_800CAF98( Work *work, int time );
void s10a_800CAFA0( Work *work, int time );
void s10a_800CAA88( Work *work, int time );

int s10a_800CA360( int from, int to )
{
    int diff;

    if ( to < 0 )
    {
        return 0;
    }
    if ( from < 0 )
    {
        return 0;
    }

    diff = GV_DiffDirS( from, to );

    if ( !( -0x380 <= diff && diff <= 0x380 ) )
    {
        return 0;
    }

    if ( diff >= 0 )
    {
        return 1;
    }
    return 2;
}

void s10a_800CA3B4( Work *work )
{
    int h1, h2, ang, rotx;

    h1 = GM_PlayerBody->objs->objs[ 6 ].world.t[ 1 ];
    h2 = work->body.objs->objs[ 6 ].world.t[ 1 ];
    ang = ratan2( work->sn_dis, h1 - h2 ) & 4095;
    rotx = GV_NearExp8( work->adjust[ 2 ].vx, ang - 1024 );
    work->adjust[ 2 ].vx = rotx;
    work->adjust[ 6 ].vx = rotx;

    if ( rotx < 0 )
    {
        work->adjust[ 7 ].vx = rotx * 3;
    }
    else
    {
        work->adjust[ 7 ].vx = rotx * 3 / 2;
    }
}

int s10a_800CA43C( Work *work )
{
    ACTION action;
    ACTION x;
    int press;

    press = work->pad.press;

    if ( press & 0x1 )
    {
        x = work->action2;
        action = s10a_800CAF50;
        goto setmode2;
    }
    if ( press & 0x2 )
    {
        x = work->action2;
        action = s10a_800CAF58;
        goto setmode2;
    }
    if ( press & 0x4 )
    {
        x = work->action2;
        action = s10a_800CAF60;
        goto setmode2;
    }
    if ( press & 0x2000 )
    {
        x = work->action2;
        action = s10a_800CAF68;
        goto setmode2;
    }
    if ( press & 0x40 )
    {
        x = work->action2;
        action = s10a_800CAF70;
        goto setmode2;
    }
    if ( press & 0x80 )
    {
        x = work->action2;
        action = s10a_800CAF78;
        goto setmode2;
    }
    if ( press & 0x400 )
    {
        x = work->action2;
        action = s10a_800CAF80;
        goto setmode2;
    }
    if ( press & 0x800 )
    {
        x = work->action2;
        action = s10a_800CAF88;
        goto setmode2;
    }
    if ( press & 0x200 )
    {
        x = work->action2;
        action = s10a_800CAF90;
        goto setmode2;
    }
    if ( press & 0x800000 )
    {
        x = work->action2;
        action = s10a_800CAF98;
        goto setmode2;
    }
    if ( press & 0x1000000 )
    {
        x = work->action2;
        action = s10a_800CAFA0;
        goto setmode2;
    }
    goto next;

setmode2:
    if ( x == NULL )
    {
        work->action2 = action;
        work->time2 = 0;
    }
    work->control.turn.vx = work->control.turn.vz = 0;
    GM_ConfigMotionAdjust( &work->body, 0 );
    return 0;

next:
    if ( press & 0x100 )
    {
        work->action = s10a_800CAA80;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        return 1;
    }
    if ( press & 0x20 )
    {
        work->action = s10a_800CAA88;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        return 1;
    }
    if ( press & 0x400000 )
    {
        work->action = s10a_800CAB70;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        return 1;
    }
    if ( press & 0x30000 )
    {
        work->action = s10a_800CAB78;
        work->time = 0;
        work->control.turn.vx = work->control.turn.vz = 0;
        GM_ConfigMotionAdjust( &work->body, 0 );
        work->adjust[ 2 ].vx = 0;
        return 1;
    }
    return 0;
}
