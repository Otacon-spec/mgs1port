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


int s10a_800C9D5C( char *opt, short *zones );
int s10a_800C9DB4( char *opt, int *zones );
extern int s10a_dword_800C3468[];
extern const char s10a_dword_800E3874[];
extern const char s10a_dword_800E3890[];

typedef struct {
    char  _pad[ 0xBAC ];
    int   acttime[ 8 ];
    short dir[ 4 ];
} WorkTail10;

int s10a_800C9E0C( Work *work )
{
    int      i;
    char    *opt;
    WorkTail10 *wt = (WorkTail10 *)work;
    u_short *time_data = (u_short *)&s10a_dword_800C3468;

    for ( i = 0; i < 8; i++ )
    {
        wt->acttime[ i ] = time_data[ i ];
    }

    opt = GCL_GetOption( 't' );
    if ( opt )
    {
        if ( s10a_800C9DB4( opt, &wt->acttime[ 1 ] ) > 4 )
        {
            printf( s10a_dword_800E3874 );
            return -1;
        }
    }

    for ( i = 0; i < 4; i++ )
    {
        wt->dir[ i ] = i * 1024;
    }

    opt = GCL_GetOption( 'i' );
    if ( opt )
    {
        if ( s10a_800C9D5C( opt, wt->dir ) > 4 )
        {
            printf( s10a_dword_800E3890 );
            return -1;
        }
    }

    return 0;
}
