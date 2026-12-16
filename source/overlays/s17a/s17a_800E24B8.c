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
SVECTOR        s17a_800C5400 = { 100, 500, 100 };
SVECTOR        s17a_800C5408 = { 300, 1500, 300 };
RECT           s17a_800C5410 = { 300, 300, 600, 600 };
RECT           s17a_800C5418 = { 500, 500, 1000, 1000 };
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


void s17a_800E24B8( LaserWork *work )
{
    GM_FreeObject( (OBJECT *)&work->obj );
    GM_FreePrim( work->prim1 );
    GM_FreePrim( work->prim2 );
}

int s17a_800E2528( LaserWork *work, int vital, int side )
{
    GM_SetTarget( &work->target, TARGET_POWER, side, &s17a_800C5400 );
    GM_SetPowerTarget( &work->target, POWER_ONCE, -1, vital, 0, &DG_ZeroVector );
    GM_SetTarget( &work->push, TARGET_PUSH, PLAYER_SIDE, &s17a_800C5408 );

    return 0;
}

int s17a_800E25B4( LaserWork *work, MATRIX *root, int side, int vital )
{
    SVECTOR   sv;
    MATRIX    mat;
    MATRIX   *light;
    SVECTOR  *pos;
    OBJECT_NO_ROTS *obj;
    DG_PRIM  *prim;
    DG_TEX   *tex;
    DG_OBJS  *objs;
    int       flag;
    u_short   map_name;

    s17a_800E2AF8( root, &mat );

    sv.vx = mat.t[ 0 ];
    sv.vy = mat.t[ 1 ];
    sv.vz = mat.t[ 2 ];

    s17a_800E28A4( work, &sv );

    light = &work->light;
    obj = &work->obj;

    obj->flag = flag = BODY_FLAG;
    obj->light = light;
    obj->map_name = GM_CurrentMap;

    objs = DG_MakeObjs( &s17a_800C5380, obj->flag, 0 );

    obj->objs = objs;

    DG_QueueObjs( objs );

    map_name = obj->map_name;
    work->obj.objs->group_id = map_name;
    work->obj.objs->world = DG_ZeroMatrix;
    work->obj.objs->light = light;
    work->obj.objs->objs[ 0 ].raise = 1000;

    pos = &work->pos2;

    prim = (DG_PRIM *)GM_MakePrim( MG_LASER_PRIM_TYPE, 1, pos, &s17a_800C5410 );
    work->prim1 = prim;
    if ( prim == NULL )
    {
        return -1;
    }

    tex = DG_GetTexture( 0xBFE9 );
    s17a_800E1C48( prim, tex );

    prim = (DG_PRIM *)GM_MakePrim( MG_LASER_PRIM_TYPE, 8, work->points, &s17a_800C5418 );
    work->prim2 = prim;
    if ( prim == NULL )
    {
        return -1;
    }

    tex = DG_GetTexture( 0xBFE9 );
    s17a_800E1DE4( prim, tex );

    s17a_800E2528( work, vital, side );

    work->root = root;
    work->where = GM_CurrentMap;

    GM_SeSetMode( pos, 0xB6, 1 );

    work->count = 10;

    return 0;
}

void *s17a_800E27F0( MATRIX *root, int side, int vital, int life )
{
    LaserWork *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof( LaserWork ) );

    if ( work != NULL )
    {
        GV_SetNamedActor( work, s17a_800E1F70, s17a_800E24B8, "mg_laser.c" );

        if ( s17a_800E25B4( work, root, side, vital ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }

        work->timer = life;
    }

    return work;
}

