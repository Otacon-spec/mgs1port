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
RECT s17a_800C35AC = { 50, 50, 100, 100 };

/* actor name, shared with the awa_3 constructor in s17a_800D588C.c */
extern const char s17a_aNinjalzr_800E5A8C[];

void  s17a_800D4DC0( NinjaLaser *lpAct );
void  s17a_800D588C( NinjaLaser *lpAct );
void  s17a_800D58BC( NinjaLaser *lpAct, MATRIX *world, int size, u_char arg3,
                     u_char r, u_char g, u_char time, u_char c1, u_char c2,
                     u_char c3 );
void *s17a_800D5984( MATRIX *world );

void *s17a_800D4994( MATRIX *world, int size, int time )
{
    NinjaLaser *lpAct;
    DG_TEX     *tex;
    DG_PRIM    *prim;
    int         i;

    tex = DG_GetTexture( GV_StrCode( "blue_bonbori" ) );
    if ( tex == NULL )
    {
        return NULL;
    }

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( NinjaLaser ) );
    if ( lpAct == NULL )
    {
        return NULL;
    }

    GV_SetNamedActor( &lpAct->actor, s17a_800D4DC0, s17a_800D588C,
                      s17a_aNinjalzr_800E5A8C );

    lpAct->total     = time + 0x1E;
    lpAct->size      = size;
    lpAct->world     = world;
    lpAct->map       = GM_CurrentMap;
    lpAct->timer     = lpAct->total;

    for ( i = 0; i < 7; i++ )
    {
        prim = GM_MakePrim( DG_PRIM_POLY_FT4, 1, &lpAct->verts[ i * 4 ], NULL );
        lpAct->prims[ i ] = prim;

        {
            int u;
            int v;
            int w;
            int h;

            u = tex->off_x;
            w = tex->w;
            v = tex->off_y;
            h = tex->h;

            setUVWH( NL_PACK0( lpAct ), u, v, w, h );
            NL_PACK0( lpAct )->tpage = tex->tpage;
            NL_PACK0( lpAct )->clut  = tex->clut;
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

            setUVWH( NL_PACK1( lpAct ), u, v, w, h );
            NL_PACK1( lpAct )->tpage = tex->tpage;
            NL_PACK1( lpAct )->clut  = tex->clut;
        }

        NL_PACK0( lpAct )->tpage = NL_PACK0( lpAct )->tpage;
        NL_PACK1( lpAct )->tpage = NL_PACK1( lpAct )->tpage;

        setPolyFT4( NL_PACK0( lpAct ) );
        setPolyFT4( NL_PACK1( lpAct ) );

        setRGB0( NL_PACK0( lpAct ), 0, 0, 0 );
        setRGB0( NL_PACK1( lpAct ), 0, 0, 0 );

        setSemiTrans( NL_PACK0( lpAct ), 1 );
        setSemiTrans( NL_PACK1( lpAct ), 1 );
    }

    return lpAct;
}

const char s17a_aNinjalzr_800E5A8C[] = "ninjalzr.c";

