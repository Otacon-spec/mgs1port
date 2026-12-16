#include <string.h>
#include <stdlib.h>

#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

typedef struct _MgrexLzr
{
    GV_ACT          actor;              /* 0x000 */
    int             map;                /* 0x020 */
    MATRIX         *world;              /* 0x024 */
    SVECTOR         start;              /* 0x028 */
    SVECTOR         end;                /* 0x030 */
    OBJECT_NO_ROTS  object;             /* 0x038 */
    MATRIX          light[ 2 ];         /* 0x05C */
    int             frame;              /* 0x09C */
    SVECTOR         verts[ 144 ];       /* 0x0A0 */
    u_char          vindices[ 224 ];    /* 0x520 */
    SVECTOR         normals[ 8 ];       /* 0x600 */
    u_char          nindices[ 224 ];    /* 0x640 */
    u_char          texcoords[ 448 ];   /* 0x720 */
    u_short         materials[ 56 ];    /* 0x8E0 */
    int             count;              /* 0x950 */
} MgrexLzr;                             /* 0x954 */

extern DG_DEF s17a_800C365C;

void  s17a_800D6824( MgrexLzr *lpAct );
void  s17a_800D6A2C( MgrexLzr *lpAct );
void *s17a_800D6480( MATRIX *world );


void s17a_800D6824( MgrexLzr *lpAct )
{
    MATRIX   mat;
    SVECTOR  offset;
    SVECTOR *spad;
    SVECTOR *verts;
    int      i;
    int      dx;
    int      dy;
    int      dz;

    lpAct->count--;
    if ( lpAct->count < 0 )
    {
        lpAct->object.objs->flag &= ~DG_FLAG_INVISIBLE;
    }

    DG_SetPos( lpAct->world );

    memset( &lpAct->start, 0, sizeof( SVECTOR ) );
    DG_PutVector( &lpAct->start, &lpAct->start, 1 );

    DG_SetPos( lpAct->world );

    memset( &offset, 0, sizeof( SVECTOR ) );
    offset.vz = 30000;
    DG_MovePos( &offset );

    ReadRotMatrix( &mat );

    memset( &lpAct->end, 0, sizeof( SVECTOR ) );
    DG_PutVector( &lpAct->end, &lpAct->end, 1 );

    DG_SetPos( lpAct->world );

    lpAct->frame = ( lpAct->frame + 7 ) & 7;

    verts = &lpAct->verts[ lpAct->frame * 9 ];
    lpAct->object.objs->def->model[ 0 ].vertices = verts;

    spad = (SVECTOR *)0x1F800000;

    dx = ( lpAct->start.vx - lpAct->end.vx ) / 8;
    dy = ( lpAct->start.vy - lpAct->end.vy ) / 8;
    dz = ( lpAct->start.vz - lpAct->end.vz ) / 8;

    *spad = lpAct->end;

    for ( i = 9; i > 0; i-- )
    {
        verts[ 0 ]  = *spad;
        verts[ 72 ] = *spad;
        verts++;

        spad->vx += dx;
        spad->vy += dy;
        spad->vz += dz;
    }
}

void s17a_800D6A2C( MgrexLzr *lpAct )
{
    GM_FreeObject( (OBJECT *)&lpAct->object );
}
