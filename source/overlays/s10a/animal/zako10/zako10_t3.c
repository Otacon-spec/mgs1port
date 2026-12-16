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


void s10a_800CAFA8( Work *work, int arg1 );
int s10a_800CC998( Work *work );
void s10a_800CC480( Work *work );
extern const char s10a_dword_800E3CE0[];

int s10a_800CCDF4( Work *work )
{
    if ( work->count3 == 0 )
    {
        s10a_800CAFA8( work, 0 );
        GM_SeSet( &work->control.mov, 83 );
        NewEyeflash( &work->body.objs->objs[ 6 ].world, &work->control.mov, (char *)s10a_dword_800E3CE0, 0 );
    }

    if ( work->count3 >= 0 && work->count3 <= 19 )
    {
        work->pad.press |= 0x20;
        work->count3++;
        return 0;
    }

    return 1;
}

int s10a_800CCE94( Work *work )
{
    if ( work->count3 == 0 )
    {
        GM_SeSet( &work->control.mov, 83 );
        s10a_800CAFA8( work, 0 );
    }

    if ( work->count3 < 0 || work->count3 > 20 ) return 1;

    work->count3++;
    return 0;
}

int s10a_800CCEFC( Work *work )
{
    if ( ( work->count3 & 0x1F ) == 0 )
    {
        work->current_addr = -1;
        work->last_addr = -1;
        s10a_800CC998( work );
    }

    work->pad.dir = s10a_800CC998( work );
    if ( work->pad.dir < 0 ) return 1;

    work->count3++;
    return 0;
}

int s10a_800CCF6C( Work *work, int r )
{
    SVECTOR diff;
    int     x, z;

    diff.vx = x = work->target_pos.vx - work->control.mov.vx;
    diff.vz = z = work->target_pos.vz - work->control.mov.vz;

    if ( x <= -r || x >= r || z <= -r || z >= r )
    {
        work->pad.dir = GV_VecDir2( &diff );
        work->count3++;
        return 0;
    }

    return 1;
}

int s10a_800CCFF4( Work *work )
{
    s10a_800CC480( work );
    if ( work->control.map->index != work->target_map ) return -1;

    if ( work->count3 & 0x10 )
    {
        work->current_addr = HZD_GetAddress( work->control.map->hzd, &work->control.mov, -1 );
        if ( HZD_ReachTo( work->control.map->hzd, work->current_addr, work->target_addr ) >= 2 ) return -1;
    }

    return s10a_800CCF6C( work, 1500 );
}

int s10a_800CD088( char *work )
{
    *(int *)( work + 0xB38 ) |= 0x10000;
    if ( *(int *)( work + 0xB28 ) == 0 )
    {
        *(int *)( work + 0xB38 ) |= 0x40000;
    }
    else if ( *(int *)( work + 0xB28 ) == 4 )
    {
        return 1;
    }
    *(short *)( work + 0xB48 ) = *(short *)( work + 0xC2C );
    *(int *)( work + 0xB28 ) += 1;
    return 0;
}

int s10a_800CD0E0( char *work )
{
    *(int *)( work + 0xB38 ) |= 0x20000;
    if ( *(int *)( work + 0xB28 ) == 0 )
    {
        *(int *)( work + 0xB38 ) |= 0x80000;
    }
    else if ( *(int *)( work + 0xB28 ) == 8 )
    {
        return 1;
    }
    *(short *)( work + 0xB48 ) = *(short *)( work + 0xC2C );
    *(int *)( work + 0xB28 ) += 1;
    return 0;
}

int s10a_800CD138( char *work )
{
    *(int *)( work + 0xB38 ) |= 0x10000;
    if ( *(int *)( work + 0xB28 ) == 30 )
    {
        *(int *)( work + 0xB38 ) |= 0x100000;
    }
    else if ( *(short *)( work + 0xB6 ) != 0 )
    {
        return 1;
    }
    *(short *)( work + 0xB48 ) = *(short *)( work + 0xC2C );
    *(int *)( work + 0xB28 ) += 1;
    return 0;
}

int s10a_800CD198( char *work )
{
    *(int *)( work + 0xB38 ) |= 0x10000;
    if ( *(int *)( work + 0xB28 ) == 0 )
    {
        *(int *)( work + 0xB38 ) |= 0x40000;
    }
    else if ( *(short *)( work + 0xB6 ) != 0 )
    {
        return 1;
    }
    *(short *)( work + 0xB48 ) = *(short *)( work + 0xC2C );
    *(int *)( work + 0xB28 ) += 1;
    return 0;
}

extern int  s10a_800CC95C( void );
extern void s10a_800CC448( void *work );
extern void s10a_800CC668( void *work );
extern void s10a_800CC680( void *work );

int s10a_800CD1F4( char *work )
{
    *(int *)( work + 0xB38 ) |= 0x10000;
    if ( *(int *)( work + 0xB28 ) < 10 )
    {
        if ( ( *(int *)( work + 0xB28 ) & 1 ) == 0 )
        {
            *(int *)( work + 0xB38 ) |= 0x40000;
        }
    }
    else if ( *(int *)( work + 0xB28 ) >= 20 )
    {
        return 1;
    }
    *(short *)( work + 0xB48 ) = *(short *)( work + 0xC2C );
    *(int *)( work + 0xB28 ) += 1;
    return 0;
}

int s10a_800CD25C( char *work )
{
    *(int *)( work + 0xB38 ) |= 0x10000;
    *(short *)( work + 0xB48 ) = *(short *)( work + 0xC2C );
    *(int *)( work + 0xB28 ) += 1;
    return 0;
}

void s10a_800CD288( char *work )
{
    if ( *(short *)( work + 0xB24 ) == 3 && s10a_800CC95C() )
    {
        s10a_800CC448( work );
        *(int *)( work + 0xB34 ) = *(int *)( work + 0x9E8 ) - 1;
        s10a_800CC668( work );
        *(int *)( work + 0xB3C ) = 1;
    }
    if ( *(int *)( work + 0xB94 ) >= 2 )
    {
        s10a_800CC680( work );
    }
}

extern int  s10a_800CCC58( void *work );
extern int  s10a_800CCCAC( void *work );
extern int  s10a_800CCDA4( void *work );
extern void s10a_800CC5E0( void *work );
extern void s10a_800CC838( void *work );
extern void s10a_800CC90C( void *work );
extern void s10a_800CC850( void *work );
extern void s10a_800CC924( void *work );
extern void ZAKO14SetGopointLast( void );
extern int  fprintf( int, const char *, ... );

int s10a_800CD308( Work *work )
{
    int      i;
    MAP     *map;
    char    *param;
    HZD_PAT *pat;
    HZD_PTP *pt;

    map = GM_GetMap( *(int *)( (char *)work + 0xBE8 ) );
    param = (char *)work + 0xB74;
    pat = map->hzd->def->routes;
    pat = &pat[ (signed char)param[ 5 ] ];
    fprintf( 1, s10a_dword_800E3CE0 + 0xC, (unsigned char)param[ 6 ], (signed char)param[ 5 ], pat, pat->n_points );

    work->n_nodes = pat->n_points;
    if ( work->n_nodes <= 0 )
    {
        return -1;
    }

    pt = pat->points;
    for ( i = 0; i < work->n_nodes; i++ )
    {
        work->nodes[ i ].vx = pt->x;
        work->nodes[ i ].vy = pt->y;
        work->nodes[ i ].vz = pt->z;
        work->nodes[ i ].pad = pt->command;
        pt++;
        fprintf( 1, s10a_dword_800E3CE0 + 0x38, work->nodes[ i ].pad );
    }

    *(SVECTOR *)( (char *)work + 0xBD4 ) = work->nodes[ 0 ];
    *(int *)( (char *)work + 0xBE4 ) = HZD_GetAddress( map->hzd, (SVECTOR *)( (char *)work + 0xBD4 ), -1 );
    return 0;
}

int s10a_800CD460( char *work )
{
    int *cmd = (int *)&ZAKO14Command;

    if ( *(unsigned char *)( work + 0xB7A ) != cmd[ 9 ] )
    {
        fprintf( 1, s10a_dword_800E3CE0 + 0x48 );
        *(unsigned char *)( work + 0xB7A ) = cmd[ 9 ];
        s10a_800CD308( (Work *)work );
        return 1;
    }

    return 0;
}

void s10a_800CD4CC( char *work )
{
    switch ( *(short *)( work + 0xB24 ) )
    {
    case 0:
        if ( s10a_800CCEFC( work ) )
        {
            *(int *)( work + 0xB3C ) = 0;
            *(short *)( work + 0xB22 ) = 0;
            *(short *)( work + 0xB24 ) = 1;
            s10a_800CC5E0( work );
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    case 1:
        if ( s10a_800CCC58( work ) )
        {
            if ( s10a_800CD460( work ) )
            {
                s10a_800CC448( work );
                *(int *)( work + 0xB34 ) = *(int *)( work + 0x9E8 ) - 1;
                s10a_800CC668( work );
                *(int *)( work + 0xB3C ) = 1;
                return;
            }
            if ( s10a_800CCCAC( work ) )
            {
                *(short *)( work + 0xB24 ) = 2;
            }
            else
            {
                s10a_800CC5E0( work );
                *(int *)( work + 0xB28 ) = 0;
            }
        }
        break;
    case 2:
        if ( s10a_800CCDA4( work ) )
        {
            s10a_800CC5E0( work );
            *(short *)( work + 0xB24 ) = 1;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    }

    if ( *(unsigned char *)( work + 0xB9E ) & 0x4 )
    {
        s10a_800CC838( work );
    }
    else if ( *(unsigned char *)( work + 0xB9E ) & 0x2 )
    {
        s10a_800CC90C( work );
    }
    else if ( *(unsigned char *)( work + 0xB9E ) & 0x1 )
    {
        s10a_800CC850( work );
    }
    else if ( *(unsigned char *)( work + 0xB9E ) & 0x10 )
    {
        s10a_800CC924( work );
    }
    else if ( *(int *)( work + 0xB94 ) >= 3 )
    {
        ZAKO14SetGopointLast();
        s10a_800CC680( work );
    }
}

extern void s10a_800CC698( void *work );

void s10a_800CD674( char *work )
{
    switch ( *(short *)( work + 0xB24 ) )
    {
    case 11:
        if ( s10a_800CCDF4( work ) )
        {
            s10a_800CC698( work );
            if ( *(int *)( (char *)&ZAKO14Command + 0x20 ) != 0 )
            {
                *(short *)( work + 0xB4A ) = 0xF6;
            }
            else
            {
                *(short *)( work + 0xB4A ) = 0xF0;
            }
            *(int *)( work + 0xB94 ) = 255;
        }
        break;
    case 12:
        if ( s10a_800CCE94( work ) )
        {
            *(short *)( work + 0xB20 ) = 1;
            *(short *)( work + 0xB22 ) = 10;
            *(short *)( work + 0xB24 ) = 23;
            *(int *)( work + 0xB3C ) = 1;
            *(short *)( work + 0xB4A ) = 0xF0;
            *(int *)( work + 0xB28 ) = 0;
            *(int *)( work + 0xB94 ) = 255;
        }
        break;
    case 13:
        if ( s10a_800CCE94( work ) )
        {
            s10a_800CC698( work );
            *(short *)( work + 0xB4A ) = 0xF0;
            *(int *)( work + 0xB94 ) = 255;
        }
        break;
    }
}

extern int  s10a_800E4AA0;
extern int  s10a_800E4A9C;
extern void s10a_800CC708( void *work );
extern void s10a_800CC774( void *work );

void s10a_800CD76C( char *work )
{
    int ret;

    switch ( *(short *)( work + 0xB24 ) )
    {
    case 16:
        if ( s10a_800CD088( work ) )
        {
            *(short *)( work + 0xB24 ) = 22;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    case 17:
        if ( s10a_800CD0E0( work ) )
        {
            *(short *)( work + 0xB24 ) = 22;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    case 19:
        if ( s10a_800CD138( work ) )
        {
            *(short *)( work + 0xB24 ) = 22;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    case 20:
        if ( s10a_800CD198( work ) )
        {
            *(short *)( work + 0xB24 ) = 22;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    case 21:
        if ( s10a_800CD1F4( work ) )
        {
            *(short *)( work + 0xB24 ) = 22;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    case 22:
        ret = s10a_800CD25C( work );
        if ( ret != 0 )
        {
            *(short *)( work + 0xB24 ) = ret;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    }

    if ( ( *(int *)( (char *)&ZAKO14Command + 0x10 ) / 4 ) % 4 == *(signed char *)( work + 0xB74 ) )
    {
        if ( *(unsigned char *)( work + 0xB78 ) == 255 )
        {
            if ( *(int *)( work + 0xC08 ) != s10a_800E4AA0 )
            {
                if ( *(int *)( work + 0xBF8 ) <= 4000 )
                {
                    if ( *(int *)( work + 0xBF8 ) < *(int *)( work + 0xC28 ) )
                    {
                        s10a_800CC698( work );
                    }
                    else if ( *(short *)( work + 0xB8E ) == 2 )
                    {
                        goto found;
                    }
                    else
                    {
                        s10a_800CC698( work );
                    }
                }
                else
                {
                    if ( *(int *)( work + 0xBF8 ) < *(int *)( work + 0xC28 ) )
                    {
                        s10a_800CC698( work );
                    }
                }
            }
        }
        else
        {
            if ( *(short *)( work + 0xB8E ) == 2 )
            {
                goto found;
            }
            if ( !HZD_InsideZone( ( *(MAP **)( work + 0x4C ) )->hzd, (SVECTOR *)( work + 0x20 ), *(unsigned char *)( work + 0xB78 ) ) )
            {
                s10a_800CC698( work );
            }
        }
    }

    if ( *(short *)( work + 0xB8E ) == 2 )
    {
    found:
        ZAKO14SetGopointLast();
        *(int *)( work + 0xB94 ) = 255;
    }
}

void s10a_800CD970( char *work )
{
    int ret;

    switch ( *(short *)( work + 0xB24 ) )
    {
    case 14:
        s10a_800CC480( work );
        if ( s10a_800CCEFC( (Work *)work ) )
        {
            *(short *)( work + 0xB24 ) = 15;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    case 15:
        ret = s10a_800CCFF4( work );
        if ( ret < 0 )
        {
            *(short *)( work + 0xB24 ) = 14;
            *(int *)( work + 0xB28 ) = 0;
        }
        else if ( ret > 0 )
        {
            *(short *)( work + 0xB22 ) = 9;
            *(short *)( work + 0xB24 ) = 22;
            *(int *)( work + 0xB28 ) = 0;
        }
        break;
    }

    if ( *(int *)( work + 0xC28 ) < *(int *)( work + 0xBF8 ) )
    {
        if ( *(int *)( work + 0xBF8 ) < 7000 && *(short *)( work + 0xB8E ) != 2 )
        {
            goto end;
        }
        *(short *)( work + 0xB22 ) = 9;
        *(short *)( work + 0xB24 ) = 22;
        *(int *)( work + 0xB28 ) = 0;
    }

    if ( *(short *)( work + 0xB8E ) == 2 )
    {
        *(int *)( work + 0xB94 ) = 255;
    }

end:
    ZAKO14SetGopointLast();
}

void s10a_800CDA68( char *work )
{
    if ( *(short *)( work + 0xB24 ) == 23 && s10a_800CCEFC( (Work *)work ) )
    {
        *(short *)( work + 0xB22 ) = 9;
        *(short *)( work + 0xB24 ) = 22;
        *(int *)( work + 0xB28 ) = 0;
    }

    if ( *(unsigned char *)( work + 0xB78 ) == 255 && ( *(unsigned char *)( work + 0xB9E ) & 0x1 ) )
    {
        ZAKO14SetGopointLast();
        *(short *)( work + 0xB22 ) = 7;
        *(short *)( work + 0xB24 ) = 13;
        *(int *)( work + 0xB28 ) = 0;
    }
    else if ( *(short *)( work + 0xB8E ) == 2 )
    {
        *(short *)( work + 0xB22 ) = 9;
        *(short *)( work + 0xB24 ) = 22;
        *(int *)( work + 0xB28 ) = 0;
    }
}

void s10a_800CDB14( char *work )
{
    switch ( *(short *)( work + 0xB22 ) )
    {
    case 6:
        s10a_800CD288( work );
        break;
    case 0:
        s10a_800CD4CC( work );
        break;
    case 7:
        *(short *)( work + 0x5A ) |= 0x1000;
        s10a_800CD674( work );
        break;
    }

    if ( *(int *)( (char *)&ZAKO14Command + 0x20 ) != 0 )
    {
        s10a_800CC708( work );
    }
}

void s10a_800CDBBC( char *work )
{
    switch ( *(short *)( work + 0xB22 ) )
    {
    case 8:
        s10a_800CD970( work );
        break;
    case 9:
        s10a_800CD76C( work );
        break;
    case 10:
        s10a_800CDA68( work );
        break;
    case 7:
        s10a_800CD674( work );
        break;
    }

    if ( *(int *)( (char *)&ZAKO14Command + 0x20 ) != 1 )
    {
        s10a_800CC774( work );
    }
}

void s10a_800CDC74( char *work )
{
    *(short *)( work + 0xB48 ) = -1;
    *(int *)( work + 0xB38 ) = 0;

    switch ( *(short *)( work + 0xB20 ) )
    {
    case 0:
        *(short *)( work + 0x8E6 ) = 1;
        s10a_800CDB14( work );
        break;
    case 1:
        *(short *)( work + 0x8E6 ) = 1;
        s10a_800CDBBC( work );
        break;
    }

    if ( s10a_800E4A9C > 0 )
    {
        *(int *)( work + 0xB94 ) = 255;
    }
    else
    {
        *(int *)( work + 0xB94 ) = 0;
        *(short *)( work + 0x5A ) = 0;
    }
}

short s10a_word_800C3574[ 4 ] = { 100, 50, 25, 10 };

short s10a_word_800C357C[ 8 ] = { 300, 15, 30, 60, 90, 0, 0, 30000 };

int s10a_dword_800C358C[ 32 ] = {
    0x00000000, 0x00000001, 0x00000002, 0x00000004,
    0x00000004, 0x00000040, 0x00000080, 0x00000200,
    0x00000400, 0x00000800, 0x00000100, 0x00010000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000001, 0x00000002, 0x00000004,
    0x00000004, 0x00000040, 0x00000080, 0x00000200,
    0x00000400, 0x00000800, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
