#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "game/map.h"
#include "game/target.h"
#include "anime/animconv/anime.h"
#include "takabe/thing.h"

/* mg_laser.c -- Metal Gear REX laser sight actor.
 * Address range: 0x800E1C48 .. 0x800E2B54 (canonical overlay base 0x800C3208).
 */

#define MG_LASER_PRIM_TYPE ( DG_PRIM_POLY_FT4 | DG_PRIM_RECTANGLE )

#define BODY_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                  | DG_FLAG_BOUND | DG_FLAG_ONEPIECE | DG_FLAG_AMBIENT )

typedef struct _LaserWork
{
    GV_ACT         actor;             /* 0x000 */
    int            where;             /* 0x020 */
    u_char         pad_24[ 0x24 ];    /* 0x024 */
    TARGET         target;            /* 0x048 */
    u_char         pad_90[ 0x40 ];    /* 0x090 */
    MATRIX        *root;              /* 0x0D0 */
    SVECTOR        pos2;              /* 0x0D4 */
    SVECTOR        pos1;              /* 0x0DC */
    int            timer;             /* 0x0E4 */
    TARGET         push;              /* 0x0E8 */
    int            count;             /* 0x130 */
    DG_PRIM       *prim1;             /* 0x134 */
    DG_PRIM       *prim2;             /* 0x138 */
    int            color;             /* 0x13C */
    int            index;             /* 0x140 */
    int            fade[ 8 ];         /* 0x144 */
    SVECTOR        points[ 8 ];       /* 0x164 */
    OBJECT_NO_ROTS obj;               /* 0x1A4 */
    MATRIX         light;             /* 0x1C8 */
    MATRIX         field_1E8;         /* 0x1E8 */
    int            index2;            /* 0x208 */
    SVECTOR        verts[ 144 ];      /* 0x20C */
    u_char         vindices[ 0xE0 ];  /* 0x68C */
    SVECTOR        normals[ 8 ];      /* 0x76C */
    u_char         nindices[ 0xE0 ];  /* 0x7AC */
    u_char         texcoords[ 0x1C0 ];/* 0x88C */
    u_short        materials[ 0x3A ]; /* 0xA4C */
} LaserWork;

/* data supplied by the overlay data image */
u_short        s17a_800C537C[ 2 ] = { 0x5E8B, 0x3223 };
#ifdef MGS_PC_PORT
struct
{
    DG_DEF def;
    DG_MDL model[ 1 ];
} s17a_800C5380 = {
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
DG_DEF s17a_800C5380 = {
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
SVECTOR        s17a_800C53F8 = { 0, -20000, 0 };
extern SVECTOR        s17a_800C5400;
extern SVECTOR        s17a_800C5408;
extern RECT           s17a_800C5410;
extern RECT           s17a_800C5418;
extern SVECTOR        s17a_800C5420;
extern SVECTOR        s17a_800C5428;
extern int            s17a_800E5E30;

extern int            s01a_800E1FCC( SVECTOR *in0, VECTOR *in1, SVECTOR *out, int len );

void s17a_800E1C48( DG_PRIM *prim, DG_TEX *tex );
void s17a_800E1D2C( DG_PRIM *prim, int color );
void s17a_800E1D50( POLY_FT4 *poly, DG_TEX *tex, int count );
void s17a_800E1DE4( DG_PRIM *prim, DG_TEX *tex );
void s17a_800E1E7C( LaserWork *work, int mode );
void s17a_800E1F70( LaserWork *work );
void s17a_800E24B8( LaserWork *work );
int  s17a_800E2528( LaserWork *work, int vital, int side );
int  s17a_800E25B4( LaserWork *work, MATRIX *root, int side, int vital );
void s17a_800E28A4( LaserWork *work, SVECTOR *sv );
void s17a_800E2AF8( MATRIX *root, MATRIX *out );
/*---------------------------------------------------------------------------*/


void s17a_800E1F70( LaserWork *work )
{
    SVECTOR  pos;
    SVECTOR  hit;
    SVECTOR  dir;
    SVECTOR  seg;
    SVECTOR  tgt;
    MATRIX   mat;
    VECTOR   vec;
    MAP     *map;
    int      len;
    int      n;
    int      i;
    int      seglen;
    int      found;
    int      mode;
    int      idx;

    switch ( THING_Msg_CheckMessage( 0x3B49, 2, s17a_800C537C ) )
    {
    case 0:
        work->timer = -1;
        break;

    case 1:
        GV_DestroyActor( work );
        return;
    }

    GM_CurrentMap = work->where;
    map = GM_GetMap( work->where );

    if ( work->timer >= 0 )
    {
        s17a_800E2AF8( work->root, &mat );

        work->pos2.vx = mat.t[ 0 ];
        work->pos2.vy = mat.t[ 1 ];
        work->pos2.vz = mat.t[ 2 ];

        DG_SetPos( &mat );

        pos = work->pos2;

        dir.vx = 0;
        dir.vy = -0x3A98;
        dir.vz = 0;

        ApplyRotMatrix( &dir, &vec );

        vec.vx = ( vec.vx << 1 ) + pos.vx;
        vec.vy = ( vec.vy << 1 ) + pos.vy;
        vec.vz = ( vec.vz << 1 ) + pos.vz;

        len = s01a_800E1FCC( &pos, &vec, &hit, 0x7530 );

        n = len / 20000 + 1;

        DG_RotVector( &s17a_800C53F8, &dir, 1 );

        seglen = 0;
        found = 0;

        if ( n > 0 )
        {
            do
            {
                seglen += 20000;

                if ( len < seglen )
                {
                    seg = hit;
                }
                else
                {
                    GV_AddVec3( &pos, &dir, &seg );
                }

                if ( HZD_OnlineHazardCheck( map->hzd, &pos, &seg, 0xF, 0xE ) != 0 )
                {
                    HZD_GetOnlinePoint( &seg );
                    n = 1;
                }

                if ( found == 0 )
                {
                    if ( GM_OnlineTargetCheck( &pos, &seg, map->index, &tgt,
                                               work->target.side ) != 0 )
                    {
                        found = 1;
                    }
                    else
                    {
                        tgt = seg;
                    }
                }

                pos = seg;

                n--;
            } while ( n > 0 );

            seglen -= 20000;
        }

        work->pos1 = seg;

        DG_SetPos( &mat );

        GM_MoveTarget( &work->target, &tgt );
        GM_PowerTarget( &work->target );
        AN_RecoilSmoke( &work->pos1 );

        if ( --work->count <= 0 )
        {
            GM_SeSetMode( &work->pos2, 0xB7, 1 );
            work->count = 7;
        }
    }

    work->index2 = ( work->index2 + 7 ) & 7;

    {
        SVECTOR *v;
        SVECTOR *spad;
        int      dx, dy, dz;

        v = (SVECTOR *)( (char *)work + 0x20C + work->index2 * 0x48 );

        work->obj.objs->def->model[ 0 ].vertices = v;

        spad = (SVECTOR *)0x1F800000;

        dx = ( work->pos2.vx - work->pos1.vx ) / 8;
        dy = ( work->pos2.vy - work->pos1.vy ) / 8;
        dz = ( work->pos2.vz - work->pos1.vz ) / 8;

        *spad = work->pos1;

        for ( idx = 9; idx > 0; idx-- )
        {
            *v = *spad;
            *(SVECTOR *)( (char *)v + 0x240 ) = *spad;
            v++;

            spad->vx += dx;
            spad->vy += dy;
            spad->vz += dz;
        }
    }

    if ( work->timer > 0 )
    {
        work->color = GV_NearSpeed( work->color, 0x80, 0x14 );
        s17a_800E1E7C( work, 1 );
    }
    else
    {
        work->color = GV_NearExp2( work->color, 0 );
        s17a_800E1E7C( work, 0 );
    }

    s17a_800E1D2C( work->prim1, work->color );

    i = GM_PlayerPosition.vx - work->pos1.vx;
    mode = GM_PlayerPosition.vz - work->pos1.vz;

    if ( ABS( i ) < 0x1388 && ABS( mode ) < 0x1388 )
    {
        s17a_800E5E30 = 0x2D;
    }

    work->push.center = work->pos1;

    GM_PushTarget( &work->push );

    if ( --work->timer < -8 )
    {
        GV_DestroyActor( work );
    }
}
