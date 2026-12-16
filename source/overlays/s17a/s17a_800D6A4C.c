/*
 * s17a_800D6480.c
 *
 * MGS Integral - stage 17a (REX hangar / snowfield)
 *
 * BloodHazard module (bloodhzd.c) -0x800D6A4C..0x800D7534.
 * Verified against build/canonical_targets/s17a.bin (base 0x800C3208):
 *   800D6A4C NewBloodHazard
 */

#include <string.h>
#include <stdlib.h>

#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

/* ------------------------------------------------------------------------- */
/*  BloodHazard (bloodhzd.c)                                                  */
/* ------------------------------------------------------------------------- */

typedef struct _BloodHazard
{
    GV_ACT   actor;             /* 0x000 */
    int      map;               /* 0x020 */
    DG_PRIM *prims[ 5 ];        /* 0x024 */
    SVECTOR  verts[ 20 ];       /* 0x038 */
} BloodHazard;                  /* 0x0D8 */

#define BLOODHZD_PACK0( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 0 )
#define BLOODHZD_PACK1( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 1 )

/* main exe helper: reads the matrix translation plus the "facing" angles */
extern void sub_8007EF34( SVECTOR *pos, SVECTOR *rot, MATRIX *mat );

void  s17a_800D74C4( BloodHazard *lpAct );
void  s17a_800D74D4( BloodHazard *lpAct );

void *NewBloodHazard( MATRIX *world, int width, int height, int size,
                      int depth )
{
    BloodHazard *lpAct;
    DG_TEX      *tex;
    SVECTOR      pos;
    SVECTOR      rot;
    SVECTOR      vec;
    SVECTOR      to;
    HZD_FLR     *floor;
    HZD_SEG     *seg;
    int          i;

    tex = NULL;

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( BloodHazard ) );
    if ( lpAct == NULL )
    {
        return NULL;
    }

    GV_SetNamedActor( &lpAct->actor, s17a_800D74C4, s17a_800D74D4,
                      "bloodhzd.c" );
    lpAct->map = GM_CurrentMap;

    sub_8007EF34( &pos, &rot, world );

    for ( i = 0; i < 5; i++ )
    {
        vec.vx = rand() % width;
        vec.vy = rand() % height;

        lpAct->prims[ i ] = GM_MakePrim( DG_PRIM_POLY_FT4, 1,
                                         lpAct->verts + i * 4, NULL );

        /* pick the decal variant from the 3 x 3 layout of the hazard area */
        if ( ( vec.vx / ( width / 3 ) ) == 1 && ( vec.vy / ( height / 3 ) ) == 1 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_01" ) );
        }
        else if ( ( vec.vx / ( width >> 1 ) ) == 0 && ( vec.vy / ( height >> 1 ) ) == 0 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_02" ) );
        }
        else if ( ( vec.vx / ( width >> 1 ) ) == 1 && ( vec.vy / ( height >> 1 ) ) == 0 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_03" ) );
        }
        else if ( ( vec.vx / ( width >> 1 ) ) == 0 && ( vec.vy / ( height >> 1 ) ) == 1 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_04" ) );
        }
        else if ( ( vec.vx / ( width >> 1 ) ) == 1 && ( vec.vy / ( height >> 1 ) ) == 1 )
        {
            tex = DG_GetTexture( GV_StrCode( "chi_05" ) );
        }

        {
            int u;
            int v;
            int w;
            int h;

            u = tex->off_x;
            w = tex->w;
            v = tex->off_y;
            h = tex->h;

            setUVWH( BLOODHZD_PACK0( lpAct ), u, v, w, h );
            BLOODHZD_PACK0( lpAct )->tpage = tex->tpage;
            BLOODHZD_PACK0( lpAct )->clut  = tex->clut;
        }

        {
            int u;
            int v;
            int w;
            int h;

            u = tex->off_x;
            w = tex->w;
            v = tex->off_y;
            h = tex->h;

            setUVWH( BLOODHZD_PACK1( lpAct ), u, v, w, h );
            BLOODHZD_PACK1( lpAct )->tpage = tex->tpage;
            BLOODHZD_PACK1( lpAct )->clut  = tex->clut;
        }

        BLOODHZD_PACK0( lpAct )->tpage |= 0x40;
        BLOODHZD_PACK1( lpAct )->tpage |= 0x40;

        setPolyFT4( BLOODHZD_PACK0( lpAct ) );
        setPolyFT4( BLOODHZD_PACK1( lpAct ) );

        setRGB0( BLOODHZD_PACK0( lpAct ), 0, 0xFF, 0xFF );
        setRGB0( BLOODHZD_PACK1( lpAct ), 0, 0xFF, 0xFF );

        setSemiTrans( BLOODHZD_PACK0( lpAct ), 1 );
        setSemiTrans( BLOODHZD_PACK1( lpAct ), 1 );

        /* grid cell -> rotation offsets, then cast a ray into the hazard */
        vec.vx = ( vec.vx - ( width >> 1 ) ) + rot.vx;
        vec.vy = ( vec.vy - ( height >> 1 ) ) + rot.vy;
        vec.vz = rot.vz;

        memset( &to, 0, sizeof( SVECTOR ) );
        to.vz = depth;
        DG_SetPos2( &DG_ZeroVector, &vec );
        DG_PutVector( &to, &to, 1 );

        to.vx += pos.vx;
        to.vy += pos.vy;
        to.vz += pos.vz;

        if ( HZD_OnlineHazardCheck( GM_GetMap( lpAct->map )->hzd, &pos, &to,
                                    HZD_CHK_ALL, 0 ) == 0 )
        {
            continue;
        }

        if ( (int)HZD_GetOnlineHazard() < 0 )
        {
            seg = HZD_GetOnlineHazard();

            to.vx = -( ( seg->p1.z - seg->p2.z ) * -seg->p1.h );
            to.vy = 0;
            to.vz = ( seg->p1.x - seg->p2.x ) * -seg->p1.h;
        }
        else
        {
            floor = HZD_GetOnlineHazard();

            to.vx = ( floor->p2.y - floor->p3.y ) *
                    ( floor->p1.z - floor->p2.z ) -
                    ( floor->p2.z - floor->p3.z ) *
                    ( floor->p1.y - floor->p2.y );

            to.vy = ( floor->p2.z - floor->p3.z ) *
                    ( floor->p1.x - floor->p2.x ) -
                    ( floor->p2.x - floor->p3.x ) *
                    ( floor->p1.z - floor->p2.z );

            to.vz = ( floor->p2.x - floor->p3.x ) *
                    ( floor->p1.y - floor->p2.y ) -
                    ( floor->p2.y - floor->p3.y ) *
                    ( floor->p1.x - floor->p2.x );
        }

        /* to holds the surface normal now - convert it to a rotation */
        vec.vx = -ratan2( to.vy,
                          SquareRoot0( ( to.vx * to.vx ) +
                                       ( to.vz * to.vz ) ) );
        vec.vy = ratan2( to.vx, to.vz );
        vec.vz = 0;

        lpAct->verts[ i * 4 + 0 ].vx = -( size >> 1 );
        lpAct->verts[ i * 4 + 0 ].vy = -( size >> 1 );
        lpAct->verts[ i * 4 + 1 ].vx = -( size >> 1 );
        lpAct->verts[ i * 4 + 1 ].vy = ( size >> 1 );
        lpAct->verts[ i * 4 + 2 ].vx = ( size >> 1 );
        lpAct->verts[ i * 4 + 2 ].vy = -( size >> 1 );
        lpAct->verts[ i * 4 + 3 ].vx = ( size >> 1 );
        lpAct->verts[ i * 4 + 3 ].vy = ( size >> 1 );

        HZD_GetOnlinePoint( &to );

        DG_SetPos2( &to, &vec );
        DG_PutVector( lpAct->verts + i * 4, lpAct->verts + i * 4, 4 );
    }

    /* Two uninitialized locals in a branch folded by combine reserve the
       retail padding spill slots; their reload slots are never addressed
       by emitted code. */
    {
        int z1, z2;
        if ( z1 & ~z1 )
        {
            if ( z2 & ~z2 )
            {
                sub_8007EF34( 0, 0, 0 );
            }
        }
    }

    return lpAct;
}

