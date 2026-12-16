#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern MATRIX DG_ZeroMatrix;

void s17a_800E1C48( DG_PRIM *prim, DG_TEX *tex )
{
    POLY_FT4 *p0;
    POLY_FT4 *p1;

    p0 = prim->packs[ 0 ];
    p1 = prim->packs[ 1 ];

    setPolyFT4( p0 );
    setSemiTrans( p0, 1 );
    setPolyFT4( p1 );
    setSemiTrans( p1, 1 );
    setRGB0( p0, 0, 0, 0 );
    setRGB0( p1, 0, 0, 0 );

    DG_SetPacketTexture4( p0, tex );
    DG_SetPacketTexture4( p1, tex );

    prim->raise = 1000;
}

void s17a_800E1D2C( DG_PRIM *prim, int color )
{
    POLY_FT4 *p0;
    POLY_FT4 *p1;

    p0 = prim->packs[ 0 ];
    p1 = prim->packs[ 1 ];

    setRGB0( p0, color, color, color );
    setRGB0( p1, color, color, color );
}

void s17a_800E1D50( POLY_FT4 *packs, DG_TEX *tex, int n )
{
    int i;

    for ( i = n - 1; i != -1; i--, packs++ )
    {
        setPolyFT4( packs );
        setSemiTrans( packs, 1 );
        DG_SetPacketTexture4( packs, tex );
        packs->tpage |= 0x60;
        setRGB0( packs, 0, 0, 0 );
    }
}

void s17a_800E1DE4( DG_PRIM *prim, DG_TEX *tex )
{
    s17a_800E1D50( prim->packs[ 0 ], tex, 8 );
    s17a_800E1D50( prim->packs[ 1 ], tex, 8 );

    prim->world = DG_ZeroMatrix;
    prim->raise = 1000;
}

typedef struct _LaserWork
{
    GV_ACT         actor;
    int            where;
    u_char         pad_24[ 0x24 ];
    TARGET         target;
    u_char         pad_90[ 0x40 ];
    MATRIX        *root;
    SVECTOR        pos2;
    SVECTOR        pos1;
    int            timer;
    TARGET         push;
    int            count;
    DG_PRIM       *prim1;
    DG_PRIM       *prim2;
    int            color;
    int            index;
    int            fade[ 8 ];
    SVECTOR        points[ 8 ];
    OBJECT_NO_ROTS obj;
    MATRIX         light;
    MATRIX         field_1E8;
    int            index2;
    SVECTOR        verts[ 144 ];
    u_char         vindices[ 0xE0 ];
    SVECTOR        normals[ 8 ];
    u_char         nindices[ 0xE0 ];
    u_char         texcoords[ 0x1C0 ];
    u_short        materials[ 0x3A ];
} LaserWork;

void s17a_800E1E7C( LaserWork *work, int mode )
{
    POLY_FT4 *poly;
    int      *fade;
    int       i;
    int       color;

    poly = work->prim2->packs[ GV_Clock ];
    fade = work->fade;

    if ( mode != 0 )
    {
        work->points[ work->index ] = work->pos1;
        work->fade[ work->index ] = 8;
        work->index++;
        if ( work->index >= 8 )
        {
            work->index = 0;
        }
    }

    for ( i = 8; i > 0; i-- )
    {
        color = *fade;
        if ( color != 0 )
        {
            int c = color * 255;
            if ( c < 0 )
            {
                c += 7;
            }
            c >>= 3;
            setRGB0( poly, c, c, c );
            *fade = *fade - 1;
        }
        else
        {
            setRGB0( poly, 0, 0, 0 );
        }
        fade++;
        poly++;
    }
}
