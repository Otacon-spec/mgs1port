/* s19a_800C4678.c    s19a countdown timer strip setup
 *
 * Byte-exact C89 reconstruction of asm/overlays/s19a/s19a_800C4678.s
 * (retail blob 0x800C4678..0x800C53A4, 843 instructions, two functions):
 *
 *   0x800C4678  s19a_800C4678   timer init: digit/dot POLY_FT4 strips
 *   0x800C5330  s19a_800C5330   actor creation (GV_NewActor wrapper)
 *
 * Shapes below are load bearing for the retail code generation:
 *   1. setPolyFT4() is written at each call site; the p0 call sits before
 *      the "dot init" printf so the two tag stores are scheduled around the
 *      GV_StrCode/printf sequence like retail.
 *   2. The digit-strip tpage dump reads the field back through
 *      (short)(p)->tpage.  The stored value is forwarded, but the read keeps
 *      the tpage store ahead of the sign-extension chain (local-alloc coalesces
 *      the loaded halfword with the shift result in $v0).
 */

#include <stdio.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "game/game.h"

typedef struct _CountWork
{
    GV_ACT   actor;
    DG_PRIM *prim;
    int      field_24;
    int      field_28;
    int      field_2C;
    int      field_30;
    int      field_34;
    int      field_38;
    int      field_3C;
    int      field_40;
    int      u_origin;
    int      u_span;
    int      v_origin;
    int      v_span;
    int      field_54;
    int      field_58;
    int      time;
    int      proc;
    int      proc2;
} CountWork;

extern void s19a_800C43E4( CountWork *work );
extern void s08b_tenmetu_800D5D40( CountWork *work );

#define INIT_DIGIT_POLY( p, tex, x0_, x1_ )                                          \
    {                                                                                \
        int   u0, u1, v0, v1, t;                                                     \
        short tp;                                                                    \
        u0 = ( tex )->off_x;                                                         \
        u1 = u0 + ( ( tex )->w + 1 ) / 10;                                           \
        t = ( tex )->h + 1;                                                          \
        v0 = ( tex )->off_y;                                                         \
        v1 = v0 + t;                                                                 \
        ( p )->u0 = u0;                                                              \
        ( p )->v0 = v0;                                                              \
        ( p )->u1 = u1;                                                              \
        ( p )->v1 = v0;                                                              \
        ( p )->u2 = u0;                                                              \
        ( p )->v2 = v1;                                                              \
        ( p )->u3 = u1;                                                              \
        ( p )->v3 = v1;                                                              \
        printf( "u0:%d u1:%d v0:%d v1:%d\n", u0, u1, v0, v1 );                       \
        tp = ( tex )->tpage;                                                         \
        ( p )->tpage = tp;                                                           \
        ( p )->clut = ( tex )->clut;                                                 \
        printf( "tpage: (%d,%d,%d,%d)\n",                                            \
                ( ( int )( short )( p )->tpage >> 7 ) & 3,                           \
                ( ( int )( short )( p )->tpage >> 5 ) & 3,                           \
                ( ( int )( short )( p )->tpage << 6 ) & 0x7C0,                       \
                ( ( ( int )( short )( p )->tpage << 4 ) & 0x100 ) +                  \
                ( short )( ( ( int )( short )( p )->tpage >> 2 ) & 0x200 ) );        \
        setRGB0( p, 0xFF, 0xD0, 0xD0 );                                              \
        setXY4( p, ( x0_ ), -0x64, ( x1_ ), -0x64, ( x0_ ), -0x52, ( x1_ ), -0x52 ); \
        SetSemiTrans( p, 1 );                                                        \
    }

#define INIT_DOT_POLY( p, tex, x0_, x1_ )                                            \
    {                                                                                \
        int   u0, u1, v0, v1;                                                        \
        short tp;                                                                    \
        u0 = ( tex )->off_x;                                                         \
        u1 = u0 + ( tex )->w;                                                        \
        v0 = ( tex )->off_y;                                                         \
        v1 = v0 + ( tex )->h;                                                        \
        ( p )->u0 = u0;                                                              \
        ( p )->v0 = v0;                                                              \
        ( p )->u1 = u1;                                                              \
        ( p )->v1 = v0;                                                              \
        ( p )->u2 = u0;                                                              \
        ( p )->v2 = v1;                                                              \
        ( p )->u3 = u1;                                                              \
        ( p )->v3 = v1;                                                              \
        ( p )->tpage = ( tex )->tpage;                                               \
        ( p )->clut = ( tex )->clut;                                                 \
        printf( "u0:%d u1:%d v0:%d v1:%d\n", u0, u1, v0, v1 );                       \
        tp = ( p )->tpage;                                                           \
        printf( "tpage: (%d,%d,%d,%d)\n",                                            \
                ( ( int )tp >> 7 ) & 3,                                              \
                ( ( int )tp >> 5 ) & 3,                                              \
                ( ( int )tp << 6 ) & 0x7C0,                                          \
                ( ( ( int )tp << 4 ) & 0x100 ) + ( short )( ( ( int )tp >> 2 ) & 0x200 ) ); \
        setRGB0( p, 0xFF, 0xD0, 0xD0 );                                              \
        setXY4( p, ( x0_ ), -0x64, ( x1_ ), -0x64, ( x0_ ), -0x52, ( x1_ ), -0x52 ); \
        SetSemiTrans( p, 1 );                                                        \
    }

int s19a_800C4678( CountWork *work )
{
    u_char   *opt;
    DG_PRIM  *prim;
    POLY_FT4 *p0;
    POLY_FT4 *p1;
    DG_TEX   *tex;

    if ( ( opt = GCL_GetOption( 't' ) ) != NULL )
    {
        work->time = GCL_StrToInt( opt ) + 29;
    }
    else
    {
        work->time = 5429;
    }

    if ( GCL_GetOption( 'e' ) != NULL )
    {
        work->proc = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->proc = -1;
    }

    if ( GCL_GetOption( 'z' ) != NULL )
    {
        work->proc2 = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->proc2 = -1;
    }

    prim = GM_MakePrim( DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4, 5, NULL, NULL );
    work->prim = prim;

    p0 = (POLY_FT4 *)prim->packs[0];
    p1 = (POLY_FT4 *)prim->packs[1];

    tex = DG_GetTexture( GV_StrCode( "0123" ) );

    setPolyFT4( p0 );
    INIT_DIGIT_POLY( p0, tex, 0x86, 0x96 );
    p0++;
    setPolyFT4( p1 );
    INIT_DIGIT_POLY( p1, tex, 0x86, 0x96 );
    p1++;

    setPolyFT4( p0 );
    INIT_DIGIT_POLY( p0, tex, 0x76, 0x86 );
    p0++;
    setPolyFT4( p1 );
    INIT_DIGIT_POLY( p1, tex, 0x76, 0x86 );
    p1++;

    tex = DG_GetTexture( GV_StrCode( "dot2" ) );
    printf( "offset [%d]\n", tex->off_x );
    setPolyFT4( p0 );
    printf( "dot init [%d]\n", GV_StrCode( "dot" ) );

    INIT_DOT_POLY( p0, tex, 0x66, 0x76 );
    p0++;
    setPolyFT4( p1 );
    INIT_DOT_POLY( p1, tex, 0x66, 0x76 );
    p1++;

    tex = DG_GetTexture( GV_StrCode( "0123" ) );

    work->u_origin = tex->off_x;
    work->u_span = tex->w + 1;
    work->v_origin = tex->off_y;
    work->v_span = tex->h + 1;

    setPolyFT4( p0 );
    INIT_DIGIT_POLY( p0, tex, 0x56, 0x66 );
    p0++;
    setPolyFT4( p1 );
    INIT_DIGIT_POLY( p1, tex, 0x56, 0x66 );
    p1++;

    setPolyFT4( p0 );
    INIT_DIGIT_POLY( p0, tex, 0x46, 0x56 );
    p0++;
    setPolyFT4( p1 );
    INIT_DIGIT_POLY( p1, tex, 0x46, 0x56 );

    work->field_24 = 1;
    work->field_28 = 0;
    work->field_2C = 0;
    work->field_30 = 0;
    work->field_34 = 0;
    work->field_38 = 0;
    work->field_3C = 0;
    work->field_40 = 0;
    work->field_54 = 0;

    return 0;
}

void *s19a_800C5330( void )
{
    CountWork *work;

    work = (CountWork *)GV_NewActor( 5, sizeof( CountWork ) );
    if ( work != NULL )
    {
        GV_SetNamedActor( &work->actor, (GV_ACTFUNC)s19a_800C43E4,
                          (GV_ACTFUNC)s08b_tenmetu_800D5D40, "timer.c" );
        if ( s19a_800C4678( work ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return NULL;
        }
    }
    return (void *)work;
}
