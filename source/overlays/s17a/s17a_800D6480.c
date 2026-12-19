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

/* model of the REX laser; the mesh pointers are set from the work */
#ifdef MGS_PC_PORT
struct
{
    DG_DEF def;
    DG_MDL model[ 1 ];
} s17a_800C365C = {
    {
        1,                                  /* n_visible */
        1,                                  /* n_models */
        { -32000, -32000, -32000 },         /* min */
        {  32000,  32000,  32000 },         /* max */
    },
    {
        {
            0x403,                      /* flags */
            56,                         /* n_faces */
            { -32000, -32000, -32000 }, /* min */
            {  32000,  32000,  32000 }, /* max */
            { 0, 0, 0 },                /* pos */
            -1,                         /* parent */
            -1,                         /* extend */
            72,                         /* n_verts */
            NULL,                       /* vertices */
            NULL,                       /* vindices */
            8,                          /* n_normals */
            NULL,                       /* normals */
            NULL,                       /* nindices */
            NULL,                       /* texcoords */
            NULL,                       /* materials */
            0                           /* padding */
        }
    }
};
#else
DG_DEF s17a_800C365C = {
    1,                                  /* n_visible */
    1,                                  /* n_models */
    { -32000, -32000, -32000 },         /* min */
    {  32000,  32000,  32000 },         /* max */
    {
        {
            0x403,                      /* flags */
            56,                         /* n_faces */
            { -32000, -32000, -32000 }, /* min */
            {  32000,  32000,  32000 }, /* max */
            { 0, 0, 0 },                /* pos */
            -1,                         /* parent */
            -1,                         /* extend */
            72,                         /* n_verts */
            NULL,                       /* vertices */
            NULL,                       /* vindices */
            8,                          /* n_normals */
            NULL,                       /* normals */
            NULL,                       /* nindices */
            NULL,                       /* texcoords */
            NULL,                       /* materials */
            0                           /* padding */
        }
    }
};
#endif

void  s17a_800D6824( MgrexLzr *lpAct );
void  s17a_800D6A2C( MgrexLzr *lpAct );
void *s17a_800D6480( MATRIX *world );

void *s17a_800D6480( MATRIX *world )
{
    MgrexLzr *lpAct;
    DG_OBJS  *objs;
    SVECTOR   origin;
    u_char   *indices;
    u_char   *nidx;
    u_char   *tex;
    short    *materials;
    SVECTOR  *np;
    int       i;
    int       j;
    int       n;
    int       angle;
    int       step;
    u_short   mname;

    lpAct = GV_NewActor( GV_ACTOR_USER, sizeof( MgrexLzr ) );
    if ( lpAct == NULL )
    {
        return NULL;
    }

    GV_SetNamedActor( &lpAct->actor, s17a_800D6824, s17a_800D6A2C,
                      "mgrexlzr.c" );

    lpAct->count = 8;
    lpAct->world = world;
    lpAct->map   = GM_CurrentMap;

    s17a_800C365C.model[ 0 ].vertices  = lpAct->verts;
    s17a_800C365C.model[ 0 ].normals   = lpAct->normals;
    s17a_800C365C.model[ 0 ].nindices  = lpAct->nindices;
    s17a_800C365C.model[ 0 ].texcoords = lpAct->texcoords;
    s17a_800C365C.model[ 0 ].vindices  = lpAct->vindices;
    s17a_800C365C.model[ 0 ].materials = lpAct->materials;

    indices = lpAct->vindices;

    for ( i = 0; i < 7; i++ )
    {
        n = i * 9;
        for ( j = 8; j > 0; j-- )
        {
            *indices++ = n;
            *indices++ = n + 9;
            *indices++ = n + 10;
            *indices++ = n + 1;
            n++;
        }
    }

    DG_SetPos( world );

    memset( &origin, 0, sizeof( SVECTOR ) );
    DG_PutVector( &origin, &origin, 1 );

#ifdef MGS_PC_PORT
    for ( i = 0; i < 144; i++ )
#else
    for ( i = 144; i > 0; i-- )
#endif
    {
        lpAct->verts[ i ] = origin;
    }

    materials = (short *)lpAct->materials;
    for ( i = 56; i > 0; i-- )
    {
        *materials++ = 0xBFE8;
    }

    {
        int level;
        int prev;
        int uv;
        int last;

        tex   = lpAct->texcoords;
        level = 0;

        i = 0;
        do
        {
            prev  = level;
            level = ( ( i + 1 ) * 255 ) / 7;
            uv    = 0;
            j     = 0;
            do
            {
                j++;
                last = uv;
                uv   = ( j * 255 ) / 8;

                tex[ 0 ] = prev;
                tex[ 1 ] = last;
                tex[ 2 ] = level;
                tex[ 3 ] = last;
                tex[ 4 ] = level;
                tex[ 5 ] = uv;
                tex[ 6 ] = prev;
                tex[ 7 ] = uv;
                tex += 8;
            }
            while ( j < 8 );
            do { i++; } while ( 0 );
        }
        while ( i < 7 );
    }

    nidx = lpAct->nindices;
    for ( i = 0; i < 7; i++ )
    {
        for ( j = 8; j > 0; j-- )
        {
            *nidx++ = i;
            *nidx++ = i + 1;
            *nidx++ = i + 1;
            *nidx++ = i;
        }
    }

    np    = lpAct->normals;
    angle = 0;
    step  = 0x80;
    for ( i = 8; i > 0; i-- )
    {
        np->vx = rcos( angle );
        np->vy = rsin( angle );
        angle += step;
        np++;
    }

    lpAct->object.flag = 0x15D;

    lpAct->light[ 0 ].m[ 0 ][ 0 ] = 0x1000;
    lpAct->light[ 1 ].m[ 0 ][ 0 ] = 0x800;
    lpAct->light[ 1 ].m[ 1 ][ 0 ] = 0x800;
    lpAct->light[ 1 ].m[ 2 ][ 0 ] = 0x800;
    lpAct->light[ 0 ].m[ 0 ][ 1 ] = 0;
    lpAct->light[ 0 ].m[ 0 ][ 2 ] = 0;

    lpAct->object.light    = lpAct->light;
    lpAct->object.map_name = GM_CurrentMap;

    objs = DG_MakeObjs( &s17a_800C365C, lpAct->object.flag, 0 );
    lpAct->object.objs = objs;
    DG_QueueObjs( objs );

    mname = lpAct->object.map_name;
    lpAct->object.objs->group_id        = mname;
    lpAct->object.objs->world           = DG_ZeroMatrix;
    lpAct->object.objs->light           = lpAct->light;
    lpAct->object.objs->objs[ 0 ].raise = 1000;
    lpAct->object.objs->flag           |= DG_FLAG_INVISIBLE;

    return lpAct;
}

