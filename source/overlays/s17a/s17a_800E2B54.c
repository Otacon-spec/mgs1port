#include "common.h"

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "anime/animconv/anime.h"
#include "takabe/spark2.h"

/*---------------------------------------------------------------------------*/
/* mg_hatch.c -- Metal Gear REX hatch panel actor.
 *
 * Canonical overlay image base: 0x800C3208.
 * This file covers 0x800E2B54 .. 0x800E32B4 (the first six functions of the
 * module; the module itself ends at 0x800E4B68).
 */

SVECTOR s17a_800C5430 = { 0, 0, 300 };

typedef struct _MghWall
{
    SVECTOR pos;
    SVECTOR vec;
    SVECTOR rot;
    int     index;
} MghWall;

MghWall s17a_800C5438[ 2 ] = {
    { { 0, -550, 1900, 0 }, { 1000, 1000, 3500, 0 }, { 135, 0, 0, 0 }, 1 },
    { { -63, -1700, 1900, 0 }, { 1000, 1000, 3500, 0 }, { 210, 0, 0, 0 }, 4 }
};
MghWall s17a_800C5470[ 2 ] = {
    { { 0, -550, 1900, 0 }, { 1000, 1000, 3500, 0 }, { 135, 0, 0, 0 }, 1 },
    { { 63, -1700, 1900, 0 }, { 1000, 1000, 3500, 0 }, { 210, 0, 0, 0 }, 4 }
};
MghWall s17a_800C54A8[ 7 ] = {
    { { 0, 6700, -700, 0 }, { 1000, 1000, 3100, 0 }, { 230, 0, 0, 0 }, 0 },
    { { 0, 750, -2300, 0 }, { 3200, 1350, 2000, 0 }, { 125, 0, 0, 0 }, 2 },
    { { 0, 1200, 1000, 0 }, { 700, 500, 2000, 0 }, { 125, 0, 0, 0 }, 2 },
    { { 0, -425, 1900, 0 }, { 650, 550, 2400, 0 }, { 150, 0, 0, 0 }, 3 },
    { { 0, 800, -1000, 0 }, { 2500, 1000, 2500, 0 }, { 0, 0, 0, 0 }, 4 },
    { { 640, 0, 900, 0 }, { 1000, 1000, 2200, 0 }, { 0, 0, 0, 0 }, 6 },
    { { 0, 0, 5400, 0 }, { 1000, 1000, 7750, 0 }, { 0, 0, 0, 0 }, 8 }
};

typedef struct _MgHatchWork
{
    MATRIX         world;      /* 0x00 */
    int            where;      /* 0x20 */
    OBJECT_NO_ROTS obj;        /* 0x24 */
    MATRIX         light;      /* 0x48 */
    u_char         pad_68[ 0x40 ];
    SVECTOR        ang;        /* 0xA8 */
    SVECTOR        pos;        /* 0xB0 */
    SVECTOR        rot;        /* 0xB8 */
    SVECTOR        vel;        /* 0xC0 */
    int            time;       /* 0xC8 */
} MgHatchWork;

void s17a_800E2B54( MgHatchWork *work );
void s17a_800E2DEC( MgHatchWork *work );
int  s17a_800E2E0C( MgHatchWork *work, MATRIX *mat );

/*---------------------------------------------------------------------------*/

void s17a_800E2B54( MgHatchWork *work )
{
    GM_CurrentMap = work->where;

    if ( work->time < 6 )
    {
        AN_RecoilSmoke( &work->pos );
    }

    GV_AddVec3( &work->pos, &work->vel, &work->pos );
    GV_AddVec3( &work->rot, &work->ang, &work->rot );

    work->vel.vx -= work->vel.vx / 8;
    work->vel.vz -= work->vel.vz / 8;
    work->vel.vy -= 40;

    work->ang.vx -= work->ang.vx / 16;
    work->ang.vy -= work->ang.vy / 16;
    work->ang.vz -= work->ang.vz / 16;

    if ( work->pos.vy < 0 )
    {
        work->pos.vy = -work->pos.vy - 100;

        work->vel.vy = -work->vel.vy / 4;
        work->vel.vx -= work->vel.vx / 4;
        work->vel.vz -= work->vel.vz / 4;

        work->rot = DG_ZeroVector;

        work->ang.vx -= work->ang.vx / 2;
        work->ang.vy -= work->ang.vy / 2;
        work->ang.vz -= work->ang.vz / 2;

        if ( work->pos.vy < 0 )
        {
            GV_DestroyActor( work );
        }
    }

    DG_SetPos2( &work->pos, &work->rot );
    GM_ActObject2( (OBJECT *)&work->obj );

    if ( work->time >= 0x3D )
    {
        if ( work->time & 1 )
        {
            work->obj.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
        else
        {
            work->obj.objs->flag |= DG_FLAG_INVISIBLE;
        }
    }

    if ( work->time >= 0x51 )
    {
        GV_DestroyActor( work );
    }

    work->time++;
}

void s17a_800E2DEC( MgHatchWork *work )
{
    GM_FreeObject( (OBJECT *)&work->obj );
}

int s17a_800E2E0C( MgHatchWork *work, MATRIX *mat )
{
    OBJECT_NO_ROTS *obj;

    obj = &work->obj;

    GM_InitObjectNoRots( obj, GV_StrCode( "rex_mhat" ), 0x6D, 0 );
    GM_ConfigObjectLight( (OBJECT *)obj, &work->light );

    ApplyMatrixSV( mat, &s17a_800C5430, &work->vel );

    work->pos.vx = mat->t[ 0 ];
    work->pos.vy = mat->t[ 1 ];
    work->pos.vz = mat->t[ 2 ];

    work->ang.vx = GV_RandU( 0x100 );
    work->ang.vy = GV_RandS( 0x100 );
    work->ang.vz = GV_RandS( 0x100 );

    work->time = 0;
    work->where = GM_CurrentMap;

    NewSpark2_800CA714( mat );

    return 0;
}

void *s17a_800E2EE4( MATRIX *mat )
{
    MgHatchWork *work;

    work = GV_NewActor( 5, sizeof( MgHatchWork ) );

    if ( work != NULL )
    {
        GV_SetNamedActor( work, s17a_800E2B54, s17a_800E2DEC, "mg_hatch.c" );

        if ( s17a_800E2E0C( work, mat ) < 0 )
        {
            GV_DestroyActor( work );
            return 0;
        }
    }

    return work;
}

int s17a_800E2F68( HZD_HDL *hzd, SVECTOR *from, SVECTOR *to, int chk_flag, int seg_flag )
{
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR step;
    int     dx;
    int     dy;
    int     dz;
    int     dist;
    int     n;
    int     i;
    int     seg;

    dx = ( to->vx - from->vx ) / 4;
    dy = ( to->vy - from->vy ) / 4;
    dz = ( to->vz - from->vz ) / 4;

    dist = SquareRoot0( dx * dx + dy * dy + dz * dz ) * 4;

    n = dist / 20000 + 1;

    step.vx = dx / n;
    step.vy = dy / n;
    step.vz = dz / n;

    p1 = *from;
    p2 = *from;

    p2.vx += step.vx;
    p2.vy += step.vy;
    p2.vz += step.vz;

    seg = 0;

    for ( i = 0; i < n; i++ )
    {
        seg += 20000;

        if ( dist < seg )
        {
            p2 = *to;
        }

        if ( HZD_OnlineHazardCheck( hzd, &p1, &p2, chk_flag, seg_flag ) )
        {
            return 1;
        }

        p1.vx += step.vx;
        p1.vy += step.vy;
        p1.vz += step.vz;
        p2.vx += step.vx;
        p2.vy += step.vy;
        p2.vz += step.vz;
    }

    return 0;
}

int s17a_800E3248( HZD_HDL *hzd, SVECTOR *from, SVECTOR *to, int chk_flag, int seg_flag )
{
    if ( ( (u_short)( GM_PlayerPosition.vx + 0x3E80 ) < 0x7D01 ) &&
         ( GM_PlayerPosition.vy >= 0 ) &&
         ( GM_PlayerPosition.vz >= -0x6D60 ) &&
         ( GM_PlayerPosition.vz < 0x6979 ) )
    {
        return 0;
    }

    return s17a_800E2F68( hzd, from, to, chk_flag, seg_flag );
}
