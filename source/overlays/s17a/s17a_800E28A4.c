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
extern DG_DEF         s17a_800C5380;
extern u_short        s17a_800C537C[ 2 ];
extern SVECTOR        s17a_800C53F8;
extern SVECTOR        s17a_800C5400;
extern SVECTOR        s17a_800C5408;
extern RECT           s17a_800C5410;
extern RECT           s17a_800C5418;
extern SVECTOR        s17a_800C5420;
extern SVECTOR        s17a_800C5428;
extern int            s17a_dword_800E5E30;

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

void s17a_800E28A4( LaserWork *work, SVECTOR *sv )
{
    DG_MDL  *mdl;
    SVECTOR *vert;
    SVECTOR *norm;
    u_char  *vind;
    u_char  *vp;
    u_char  *nind;
    u_char  *texc;
    u_short *mats;
    int      i, j;
    int      v, v0v, v1v;
    int      u0, u1;
    int      angle;
    short    mat_id;
    int      step;

    mdl = &s17a_800C5380.model[ 0 ];

    mdl->vertices = work->verts;
    mdl->normals = work->normals;
    mdl->nindices = work->nindices;
    mdl->texcoords = work->texcoords;
    mdl->vindices = work->vindices;
    mdl->materials = work->materials;

    vp = work->vindices;

    for ( i = 0; i < 7; i++ )
    {
        v = i * 9;
        for ( j = 8; j > 0; j-- )
        {
            *vp++ = v;
            *vp++ = v + 9;
            *vp++ = v + 0xA;
            *vp++ = v + 1;
            v++;
        }
    }

    vert = work->verts;

    {
        long a;
        long b;

        a = *(long *)sv;
        b = *(long *)( (char *)sv + 4 );

        for ( j = 0x90; j > 0; j-- )
        {
            *(long *)vert = a;
            *(long *)( (char *)vert + 4 ) = b;
            vert++;
        }
    }

    mat_id = -0x4018;
    DG_GetTexture( -0x4018 );

    mats = work->materials;

    for ( j = 0x38; j > 0; j-- )
    {
        *mats++ = mat_id;
    }

    texc = work->texcoords;
    u0 = 0;

    for ( i = 0; i < 7; i++ )
    {
        u1 = u0;
        u0 = ( i + 1 ) * 255 / 7;
        v1v = 0;

        for ( j = 0; j < 8; j++ )
        {
            v0v = v1v;
            v1v = ( j + 1 ) * 255 / 8;

            texc[ 0 ] = u1;
            texc[ 1 ] = v0v;
            texc[ 2 ] = u0;
            texc[ 3 ] = v0v;
            texc[ 4 ] = u0;
            texc[ 5 ] = v1v;
            texc[ 6 ] = u1;
            texc[ 7 ] = v1v;
            texc += 8;
        }
    }

    nind = work->nindices;

    for ( i = 0; i < 7; i++ )
    {
        for ( j = 8; j > 0; j-- )
        {
            *nind++ = i;
            *nind++ = i + 1;
            *nind++ = i + 1;
            *nind++ = i;
        }
    }

    norm = work->normals;
    step = 0x80;
    angle = 0;

    for ( j = 8; j > 0; j-- )
    {
        norm->vx = rcos( angle );
        norm->vy = rsin( angle );
        angle += step;
        norm++;
    }

    work->light.m[ 0 ][ 0 ] = 0x1000;
    work->light.m[ 0 ][ 1 ] = 0;
    work->light.m[ 0 ][ 2 ] = 0;

    work->field_1E8.m[ 0 ][ 0 ] = 0x800;
    work->field_1E8.m[ 1 ][ 0 ] = 0x800;
    work->field_1E8.m[ 2 ][ 0 ] = 0x800;
}

