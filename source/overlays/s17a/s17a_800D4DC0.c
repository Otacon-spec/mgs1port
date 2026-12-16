/*
 * s17a_800D4994.c
 *
 * MGS Integral - stage 17a (REX hangar / snowfield)
 *
 * Retail .text range 0x800D4994..0x800D5F88 - the ninjalzr.c module:
 *
 *   800D4994 NewNinjaLaser            DEMO_NINJALASER (0x0041)
 *   800D4DC0 NinjaLaserAct_800D4DC0
 *   800D588C NinjaLaserDie_800D588C
 *   800D58BC NinjaLaser_800D58BC      spark/beam slot allocation
 *   800D5984 NewAwa3_800D5984         "awa_3" bubble burst
 *   800D5D3C Awa3Act_800D5D3C
 *   800D5F50 Awa3Die_800D5F50
 *
 * The two constructors are wired into source/stage/s17a.c as
 *   { 0x0041, (NEWCHARA *)NewNinjaLaser }
 *
 * Notes on retail quirks kept on purpose:
 *  - 0x800D58BC is called from three sites; the second call passes the actor
 *    itself where a MATRIX expects to be passed, and the two DG_SetPos calls
 *    in the timer < 0x1F path pass the actor as well.  Those expressions are
 *    reproduced verbatim (with casts) because that is what retail emits.
 *  - The spark-slot table at 0x1A8 has a stride of 0x21 bytes and 100
 *    entries (0xCE4 bytes); the child handle follows at 0xE8C.
 *  - Both the laser's and the bubble's vertex stores are a flat SVECTOR[28] /
 *    SVECTOR[32]; retail indexes it with an element index (i * 4 + k), which
 *    is what reproduces the per-vertex strength-reduced addresses.
 */

#include <string.h>
#include <stdlib.h>

#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

/* ------------------------------------------------------------------------- */
/*  Ninja laser (ninjalzr.c)                                                  */
/* ------------------------------------------------------------------------- */

#define NL_SLOTS        100
#define NL_SLOT_STRIDE  0x21
#define NL_SLOT_BYTES   ( NL_SLOTS * NL_SLOT_STRIDE )
#define NL_CHILD_OFFSET 0xE8C

typedef struct _NinjaLaser
{
    GV_ACT   actor;                 /* 0x000 */
    int      map;                   /* 0x020 */
    DG_PRIM *prims[ 7 ];            /* 0x024 */
    SVECTOR  verts[ 7 * 4 ];        /* 0x040 */
    SVECTOR  sparks[ 7 ];           /* 0x120 */
    int      life[ 7 ];             /* 0x158 */
    int      total;                 /* 0x174 */
    int      size;                  /* 0x178 */
    int      timer;                 /* 0x17C */
    int      sub_timer;             /* 0x180 */
    MATRIX  *world;                 /* 0x184 */
    MATRIX   mat;                   /* 0x188 */
    u_char   slot[ NL_SLOT_BYTES ]; /* 0x1A8 */
    int      child;                 /* 0xE8C */
} NinjaLaser;                       /* 0xE90 */

#define NL_PACK0( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 0 )
#define NL_PACK1( lpAct ) \
    ( ( (POLY_FT4 *)( lpAct )->prims[ i ]->packs[ 0 ] ) + 1 )

/* imports from the neighbouring objs of the same overlay */
extern void s01a_object_800D96B8( MATRIX *world, int size, int arg3, int arg4,
                           int arg5, int arg6, int arg7, int arg8, int arg9,
                           void *dst );
extern void *s17a_800D6480( MATRIX *world );

/* sprite descriptor used by the "awa_3" prim (overlay .data) */
extern RECT s17a_800C35AC;

void  s17a_800D4DC0( NinjaLaser *lpAct );
void  s17a_800D588C( NinjaLaser *lpAct );
void  s17a_800D58BC( NinjaLaser *lpAct, MATRIX *world, int size, u_char arg3,
                     u_char r, u_char g, u_char time, u_char c1, u_char c2,
                     u_char c3 );
void *s17a_800D5984( MATRIX *world );


void s17a_800D4DC0( NinjaLaser *lpAct )
{
    VECTOR  scale;
    SVECTOR vec;
    SVECTOR rot;
    MATRIX  mat;
    MATRIX  mat2;
    int     life_a;
    int     life_b;
    int     i;
    int     num;
    int     timer;
    int     last;
    int     rate;
    int     rate2;

    if ( lpAct->timer <= 0 )
    {
        GV_DestroyActor( lpAct );
        return;
    }

    GM_CurrentMap = lpAct->map;

    if ( --lpAct->sub_timer <= 0 )
    {
        if ( lpAct->child != 0 )
        {
            GV_DestroyActor( (GV_ACT *)lpAct->child );
        }

        lpAct->child = 0;
    }

    for ( i = 0; i < NL_SLOTS; i++ )
    {
        lpAct->slot[ i * NL_SLOT_STRIDE ]--;

        if ( (signed char)lpAct->slot[ i * NL_SLOT_STRIDE ] < 0 )
        {
            lpAct->slot[ i * NL_SLOT_STRIDE ] = 0;
        }
    }

    DG_SetPos( lpAct->world );

    vec.vx = 0x400;
    vec.vy = 0;
    vec.vz = 0;
    DG_RotatePos( &vec );

    vec.vx = 0;
    vec.vy = 0;
    vec.vz = 0x15E;
    DG_MovePos( &vec );

    ReadRotMatrix( &mat );
    ReadRotMatrix( &lpAct->mat );

    i = lpAct->size / 10;

    timer = i >> 1;
    lpAct->mat.t[ 0 ] += ( rand() % i ) - timer;
    lpAct->mat.t[ 1 ] += ( rand() % i ) - timer;
    lpAct->mat.t[ 2 ] += ( rand() % i ) - timer;

    last  = 0x1E;
    timer = lpAct->timer;

    if ( timer >= 0x1F )
    {
        i     = timer - 0x1E;
        rate  = ( 0x7F / i ) & 0xFF;
        rate2 = ( 0xFF / i ) & 0xFF;

        s17a_800D58BC( lpAct, &mat, lpAct->size >> 1, rate, rate, rate2, 6,
                       0, 0, 0 );

        num    = ( ( lpAct->total - lpAct->timer ) * 7 ) /
                 ( lpAct->total - 0x1E );
        life_a = ( ( lpAct->timer - 0x1E ) * 8 ) / ( lpAct->total - 0x1E );
        life_b = ( ( lpAct->timer - 0x1E ) * 7 ) / ( lpAct->total - 0x1E );

        for ( i = 0; i < num; i++ )
        {
            if ( lpAct->life[ i ] == 0 )
            {
                do { lpAct->sparks[ i ].vx = ( rand() & ( lpAct->size >> 1 ) ) -
                                        ( lpAct->size >> 2 ); } while (0);
                lpAct->sparks[ i ].vy = ( rand() & ( lpAct->size >> 1 ) ) -
                                        ( lpAct->size >> 2 );
                lpAct->sparks[ i ].vz =
                    lpAct->size +
                    ( ( rand() & ( lpAct->size >> 1 ) ) -
                      ( lpAct->size >> 2 ) );

                lpAct->life[ i ] = ( rand() & life_a ) + life_b + 5;

                setRGB0( NL_PACK0( lpAct ), 0x80, 0x80, 0xFF );
                setRGB0( NL_PACK1( lpAct ), 0x76, 0x76, 0xF5 );
            }
            else
            {
                lpAct->sparks[ i ].vx -=
                    lpAct->sparks[ i ].vx / lpAct->life[ i ];
                lpAct->sparks[ i ].vy -=
                    lpAct->sparks[ i ].vy / lpAct->life[ i ];
                lpAct->sparks[ i ].vz -=
                    lpAct->sparks[ i ].vz / lpAct->life[ i ];

                lpAct->life[ i ]--;
            }

            memset( &lpAct->verts[ i * 4 ], 0, 0x20 );

            lpAct->verts[ i * 4 ].vx     = -( lpAct->size >> 5 );
            lpAct->verts[ i * 4 ].vy     = -( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 1 ].vx = -( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 1 ].vy = ( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 2 ].vx = ( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 2 ].vy = -( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 3 ].vx = ( lpAct->size >> 5 );
            lpAct->verts[ i * 4 + 3 ].vy = ( lpAct->size >> 5 );

            vec.vx = ( mat.t[ 0 ] - gUnkCameraStruct2_800B7868.position.vx ) >>
                     2;
            vec.vz = ( mat.t[ 2 ] - gUnkCameraStruct2_800B7868.position.vz ) >>
                     2;
            vec.vy = ( mat.t[ 1 ] - gUnkCameraStruct2_800B7868.position.vy ) >>
                     2;

            rot.vx = -ratan2( vec.vy,
                              SquareRoot0( ( vec.vx * vec.vx ) +
                                           ( vec.vz * vec.vz ) ) );
            rot.vy = ratan2( vec.vx, vec.vz );
            rot.vz = 0;

            DG_SetPos2( &DG_ZeroVector, &rot );
            DG_PutVector( &lpAct->verts[ i * 4 ], &lpAct->verts[ i * 4 ], 4 );

            DG_SetPos( &mat );

            vec = lpAct->sparks[ i ];
            DG_PutVector( &vec, &vec, 1 );

            DG_SetPos2( &vec, &DG_ZeroVector );
            DG_PutVector( &lpAct->verts[ i * 4 ], &lpAct->verts[ i * 4 ], 4 );
        }
    }
    else
    {
        if ( timer == last )
        {
            for ( i = 0; i < 7; i++ )
            {
                DG_PRIM *prim;

                prim = lpAct->prims[ i ];

                if ( prim != NULL )
                {
                    DG_DequeuePrim( prim );
                    DG_FreePrim( prim );
                }
            }

            lpAct->sub_timer = 10;
            lpAct->child     = (int)s17a_800D6480( &lpAct->mat );
        }
        else
    {
        if ( timer == 0xA )
        {
            DG_SetPos( &mat );

            vec.vx = 0x400;
            vec.vy = 0;
            vec.vz = 0;
            DG_RotatePos( &vec );

            ReadRotMatrix( &mat2 );

            scale.vx = 0x200;
            scale.vy = 0x200;
            scale.vz = 0x200;
            ScaleMatrix( &mat2, &scale );

            s17a_800D5984( &mat2 );
        }

        if ( lpAct->timer >= 7 )
        {
            i     = last - lpAct->timer;
            rate  = ( 0x7F / i ) & 0xFF;
            rate2 = ( 0xFF / i ) & 0xFF;

            s17a_800D58BC( lpAct, &mat, lpAct->size, rate, rate,
                           rate2, 6, 0, 0, 0 );
        }

        if ( lpAct->timer >= 0xB )
        {
            memset( &vec, 0, sizeof( SVECTOR ) );
            vec.vz = lpAct->size >> 2;
            DG_SetPos( &mat );
            DG_MovePos( &vec );

            ReadRotMatrix( &mat2 );

            i     = last - lpAct->timer;
            rate  = ( 0x5F / i ) & 0xFF;
            rate2 = ( 0xFF / i ) & 0xFF;

            s17a_800D58BC( lpAct, &mat2, lpAct->size >> 1, rate, rate, rate2,
                           6, 0, 0, 0 );
        }

        if ( lpAct->timer >= 0x10 )
        {
            memset( &vec, 0, sizeof( SVECTOR ) );
            vec.vz = lpAct->size >> 1;
            DG_SetPos( &mat );
            DG_MovePos( &vec );

            ReadRotMatrix( &mat2 );

            i     = last - lpAct->timer;
            rate  = ( 0x3F / i ) & 0xFF;
            rate2 = ( 0xFF / i ) & 0xFF;

            s17a_800D58BC( lpAct, &mat2, lpAct->size >> 1, rate, rate, rate2,
                           6, 0, 0, 0 );
        }
        }
    }

    lpAct->timer--;
}

