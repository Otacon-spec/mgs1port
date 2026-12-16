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

/* actor name string owned by s17a_800D4994.c */
extern const char s17a_aNinjalzr_800E5A8C[];

void  s17a_800D4DC0( NinjaLaser *lpAct );
void  s17a_800D588C( NinjaLaser *lpAct );
void  s17a_800D58BC( NinjaLaser *lpAct, MATRIX *world, int size, u_char arg3,
                     u_char r, u_char g, u_char time, u_char c1, u_char c2,
                     u_char c3 );
void *s17a_800D5984( MATRIX *world );


void s17a_800D588C( NinjaLaser *lpAct )
{
    if ( lpAct->child != 0 )
    {
        GV_DestroyActor( (GV_ACT *)lpAct->child );
    }
}

void s17a_800D58BC( NinjaLaser *lpAct, MATRIX *world, int size, u_char arg3,
                    u_char r, u_char g, u_char time, u_char c1, u_char c2,
                    u_char c3 )
{
    int i;

    for ( i = 0; i < NL_SLOTS; i++ )
    {
        if ( lpAct->slot[ i * NL_SLOT_STRIDE ] == 0 )
        {
            break;
        }
    }

    if ( i >= NL_SLOTS )
    {
        return;
    }

    lpAct->slot[ i * NL_SLOT_STRIDE ] = time + 1;

    s01a_object_800D96B8( world, size, arg3, r, g, time, c1, c2, c3,
                   (u_char *)&lpAct->slot[ i * NL_SLOT_STRIDE ] + 1 );
}

/* ------------------------------------------------------------------------- */
/*  "awa_3" bubble burst (spawned by the laser at its 0x0A frame)             */
/* ------------------------------------------------------------------------- */

typedef struct _Awa3
{
    GV_ACT   actor;             /* 0x000 */
    int      map;               /* 0x020 */
    DG_PRIM *prim;              /* 0x024 */
    SVECTOR  verts[ 32 ];       /* 0x028 */
    SVECTOR  sparks[ 8 ];       /* 0x128 */
    short    r;                 /* 0x168 */
    short    g;                 /* 0x16A */
    short    b;                 /* 0x16C */
    int      count;             /* 0x170 */
} Awa3;                         /* 0x174 */

void  s17a_800D5D3C( Awa3 *lpAct );
void  s17a_800D5F50( Awa3 *lpAct );

void *s17a_800D5984( MATRIX *world )
{
    Awa3     *lpAct;
    DG_TEX   *tex;
    DG_PRIM  *prim;
    POLY_FT4 *pack;
    SVECTOR   s;
    SVECTOR   d;
    SVECTOR   v[ 4 ];
    int       i;
    int       angle;
    short     radius;

    tex = DG_GetTexture( GV_StrCode( "awa_3" ) );
    if ( tex == NULL )
    {
        return NULL;
    }

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( Awa3 ) );
    if ( lpAct == NULL )
    {
        return NULL;
    }

    GV_SetNamedActor( &lpAct->actor, s17a_800D5D3C, s17a_800D5F50,
                      s17a_aNinjalzr_800E5A8C );

    lpAct->count = 8;
    lpAct->r     = 0xFF;
    lpAct->g     = 0xFF;
    lpAct->b     = 0xFF;
    lpAct->map   = GM_CurrentMap;

    DG_SetPos( world );

    for ( i = 0; i < 8; i++ )
    {
        angle  = GV_RandU( 0x1000 );
        s.vx   = rcos( angle );
        s.vz   = rsin( angle );
        radius = GV_RandU( 0x100 ) + 0x40;
        s.vx   = s.vx / radius;
        s.vz   = s.vz / radius;
        s.vy   = radius;

        d.vx = GV_RandS( 0x200 );
        d.vy = GV_RandS( 0x200 );
        d.vz = GV_RandS( 0x200 );

        v[ 0 ].vx = s.vx;
        v[ 0 ].vy = s.vy;
        v[ 0 ].vz = s.vz;

        v[ 1 ].vx = s.vx + d.vx;
        v[ 1 ].vy = s.vy + d.vy;
        v[ 1 ].vz = s.vz + d.vz;

        v[ 2 ].vx = s.vx - d.vx;
        v[ 2 ].vy = s.vy - d.vy;
        v[ 2 ].vz = s.vz - d.vz;

        v[ 3 ].vx = s.vx * 4;
        v[ 3 ].vy = s.vy * 4;
        v[ 3 ].vz = s.vz * 4;

        DG_RotVector( v, &lpAct->sparks[ i ], 1 );
        DG_PutVector( v, &lpAct->verts[ i * 4 ], 4 );
    }

    prim = DG_MakePrim( DG_PRIM_POLY_FT4, 8, 0, lpAct->verts,
                        &s17a_800C35AC );
    if ( prim != NULL )
    {
        DG_QueuePrim( prim );
        prim->group_id = *(volatile int *)&GM_CurrentMap;
    }
    lpAct->prim = prim;

    pack = (POLY_FT4 *)lpAct->prim->packs[ 0 ];
    for ( i = 0; i < 8; i++ )
    {
        int u;
        int v;
        int w;
        int h;

        setlen( pack, 9 );
        setcode( pack, 0x2E );
        u = tex->off_x;
        w = tex->w;
        v = tex->off_y;
        h = tex->h;
        setUVWH( pack, u, v, w, h );
        pack->tpage = tex->tpage;
        pack->clut = tex->clut;
        pack->tpage |= 0x20;
        setRGB0( pack, 0x7F, 0xFF, 0xFF );
        pack++;
    }

    pack = (POLY_FT4 *)lpAct->prim->packs[ 1 ];
    for ( i = 0; i < 8; i++ )
    {
        int u;
        int v;
        int w;
        int h;

        setlen( pack, 9 );
        setcode( pack, 0x2E );
        u = tex->off_x;
        w = tex->w;
        v = tex->off_y;
        h = tex->h;
        setUVWH( pack, u, v, w, h );
        pack->tpage = tex->tpage;
        pack->clut = tex->clut;
        pack->tpage |= 0x20;
        setRGB0( pack, 0x7F, 0xFF, 0xFF );
        pack++;
    }

    return lpAct;
}

void s17a_800D5D3C( Awa3 *lpAct )
{
    POLY_FT4 *pk;
    short     color[ 3 ];
    int       k;
    int       o;
    int       fade;

    GM_CurrentMap = lpAct->map;

    lpAct->count--;
    if ( lpAct->count <= 0 )
    {
        GV_DestroyActor( lpAct );
        return;
    }

    fade = lpAct->count * 10;

    color[ 0 ] = ( lpAct->r * fade ) / 256;
    color[ 1 ] = ( lpAct->g * fade ) / 256;
    color[ 2 ] = ( lpAct->b * fade ) / 256;

    for ( k = 0, pk = (POLY_FT4 *)lpAct->prim->packs[ GV_Clock ]; k < 8; k++, pk++ )
    {
        o = k * 4;

        lpAct->verts[ o ].vx += lpAct->sparks[ k ].vx;
        lpAct->verts[ o ].vy += lpAct->sparks[ k ].vy;
        lpAct->verts[ o ].vz += lpAct->sparks[ k ].vz;
        lpAct->verts[ o + 1 ].vx += lpAct->sparks[ k ].vx;
        lpAct->verts[ o + 1 ].vy += lpAct->sparks[ k ].vy;
        lpAct->verts[ o + 1 ].vz += lpAct->sparks[ k ].vz;
        lpAct->verts[ o + 2 ].vx += lpAct->sparks[ k ].vx;
        lpAct->verts[ o + 2 ].vy += lpAct->sparks[ k ].vy;
        lpAct->verts[ o + 2 ].vz += lpAct->sparks[ k ].vz;
        lpAct->verts[ o + 3 ].vx += lpAct->sparks[ k ].vx;
        lpAct->verts[ o + 3 ].vy += lpAct->sparks[ k ].vy;
        lpAct->verts[ o + 3 ].vz += lpAct->sparks[ k ].vz;

        pk->r0 = color[ 0 ];
        pk->g0 = color[ 1 ];
        pk->b0 = color[ 2 ];
    }
}

void s17a_800D5F50( Awa3 *lpAct )
{
    DG_PRIM *prim;

    prim = lpAct->prim;
    if ( prim != NULL )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }
}
