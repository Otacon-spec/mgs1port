/*---------------------------------------------------------------------------*/
/* Metal Gear REX hatch / gate actor -- mg_hatch.c tail block, stage s17a.
 *
 * Address range: 0x800E3BA8 .. 0x800E4B64 (the module itself ends at the SDK
 * tail 0x800E4B68).  Reconstructed from build/canonical_targets/s17a.bin
 * (image base 0x800C3208) and verified word for word with the PSYQ 4.4
 * toolchain (cpppsx -> cc1psx -O2 -G0 -> aspsx); link-time relocation fields
 * (jal targets, lui/addiu %hi/%lo pairs) compare by opcode + rs + rt only.
 */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "game/control.h"

typedef struct _MGRexWork
{
    /* 0x0000 */ GV_ACT   actor;
    /* 0x0020 */ CONTROL  control;
    /* 0x009C */ OBJECT   body[ 3 ];
    /* 0x0348 */ MATRIX   light;
    /* 0x0368 */ char     pad_0368[ 0x248 ];
    /* 0x05B0 */ int      field_05B0;
    /* 0x05B4 */ int      field_05B4;
    /* 0x05B8 */ char     pad_05B8[ 0x144 ];
    /* 0x06FC */ int      field_06FC;
    /* 0x0700 */ char     pad_0700[ 0x94 ];
    /* 0x0794 */ SVECTOR  field_0794;
    /* 0x079C */ char     pad_079C[ 0x440 ];
    /* 0x0BDC */ SVECTOR  field_0BDC;
    /* 0x0BE4 */ char     pad_0BE4[ 0x10 ];
    /* 0x0BF4 */ SVECTOR  field_0BF4;
    /* 0x0BFC */ char     pad_0BFC[ 0x10 ];
    /* 0x0C0C */ short    field_0C0C;
    /* 0x0C0E */ short    field_0C0E;
    /* 0x0C10 */ char     pad_0C10[ 0xB84 ];
    /* 0x1794 */ OBJECT   body3;
    /* 0x1878 */ char     pad_1878[ 0xD8 ];
    /* 0x1950 */ int      field_1950;
    /* 0x1954 */ char     pad_1954[ 0x18 ];
    /* 0x196C */ int      field_196C;
    /* 0x1970 */ char     pad_1970[ 0x10 ];
    /* 0x1980 */ int      field_1980;
    /* 0x1984 */ int      field_1984;
    /* 0x1988 */ int      field_1988;
    /* 0x198C */ SVECTOR  field_198C;
    /* 0x1994 */ SVECTOR  field_1994;
    /* 0x199C */ SVECTOR  field_199C;
    /* 0x19A4 */ short    field_19A4;
    /* 0x19A6 */ short    field_19A6;
    /* 0x19A8 */ short    field_19A8;
    /* 0x19AA */ short    pad_19AA;
    /* 0x19AC */ CONTROL  control4;
    /* 0x1A28 */ MATRIX  *field_1A28;
    /* 0x1A2C */ SVECTOR  field_1A2C;
    /* 0x1A34 */ int      field_1A34;
    /* 0x1A38 */ int      field_1A38;
    /* 0x1A3C */ int      field_1A3C;
    /* 0x1A40 */ int      field_1A40;
    /* 0x1A44 */ SVECTOR  field_1A44;
    /* 0x1A4C */ int      field_1A4C;
    /* 0x1A50 */ int      field_1A50;
    /* 0x1A54 */ int      field_1A54;
    /* 0x1A58 */ int      field_1A58;
    /* 0x1A5C */ int      field_1A5C;
    /* 0x1A60 */ char     pad_1A60[ 0x6C ];
    /* 0x1ACC */ int      field_1ACC;
} MGRexWork;

/* Radar direction/distance pair passed to GM_ConfigControlRadarparam. */
typedef struct
{
    u_short pitch;
    u_short yaw;
    u_short pad;
    u_short range;
} RADAR_ANG;

extern SVECTOR s17a_800C56D4;   /* overlay .data @0x800C56D4: zero SVECTOR */
extern SVECTOR s17a_800C56DC;   /* overlay .data @0x800C56DC: zero SVECTOR */
SVECTOR s17a_800C56E4[] = {
    { 16500, 0, 27000 }, { 16500, 0, 18000 }, { 16500, 0, 7500 },
    { 16500, 0, -1500 }, { 16500, 0, -12000 }, { 16500, 0, -21000 },
    { 9000, 0, -27000 }, { -9000, 0, -27000 },
    { -16500, 0, -21000 }, { -16500, 0, -12000 }, { -16500, 0, -1500 },
    { -16500, 0, 7500 }, { -16500, 0, 18000 }, { -16500, 0, 27000 },
};

void s17a_800E3BA8( MGRexWork *work, int arg );
void s17a_800E3C7C( MGRexWork *work );
void s17a_800E44C0( MGRexWork *work );
void s17a_800E46F8( MGRexWork *work );
void s17a_800E4A58( MGRexWork *work, SVECTOR *pos );
int  s17a_800E4B0C( int now, int dest, int step );
int  s17a_800E2F68( HZD_HDL *hzd, SVECTOR *from, SVECTOR *to, int chk_flag, int seg_flag );
int  s17a_800DE900( SVECTOR *base, VECTOR *vec, SVECTOR *out, int len );
void s01a_800E2364( MATRIX *mat, SVECTOR *in, VECTOR *out );
/*---------------------------------------------------------------------------*/

void s17a_800E44C0( MGRexWork *work )
{
    MATRIX  mat;
    SVECTOR pos;
    SVECTOR rot;
    VECTOR  vec;
    int     d;
    int     ang;

    if ( work->field_0794.pad == 0 )
    {
        work->field_1994.vx = s17a_800E4B0C( work->field_1994.vx, work->field_0794.vx, 0x28 );
        work->field_1994.vy = s17a_800E4B0C( work->field_1994.vy, work->field_0794.vy, 0x28 );
        work->field_1994.vz = s17a_800E4B0C( work->field_1994.vz, work->field_0794.vz, 0x28 );
    }
    else
    {
        work->field_1994 = work->field_0794;
    }

    work->field_0BF4 = work->field_1994;
    work->field_0BF4.vx -= 0xAA;

    if ( work->field_196C < 3 )
    {
        work->field_0BDC = work->field_198C;
    }
    else
    {
        work->body3.rots[ 1 ].vx = work->field_198C.vx;
        work->body3.rots[ 1 ].vy = work->field_198C.vy;
    }

    work->field_0C0C = work->field_199C.vx;
    work->field_0C0E = work->field_199C.vy;

    if ( work->field_196C == 0 )
    {
        return;
    }

    DG_SetPos( &work->body[ 0 ].objs->objs[ 7 ].world );
    ReadRotMatrix( &mat );

    pos.vx = mat.t[ 0 ];
    pos.vy = mat.t[ 1 ];
    pos.vz = mat.t[ 2 ];

    rot = DG_ZeroVector;
    rot.vx = -0x12B4;
    rot.vz = 0x3363;

    ApplyRotMatrix( &rot, &vec );

    vec.vx += pos.vx;
    vec.vy += pos.vy;
    vec.vz += pos.vz;

    d = s17a_800DE900( &pos, &vec, &rot, 0x36B0 );
    ang = ratan2( SquareRoot0( 0x0A509849 - d * d ), d );

    work->field_19A4 = s17a_800E4B0C( work->field_19A4, -ang, 0x28 );
    work->field_19A6 = s17a_800E4B0C( work->field_19A6, -0xE4, 5 );
    work->field_19A8 = 0;
}

void s17a_800E46F8( MGRexWork *work )
{
    MATRIX  mat;
    MATRIX  rot;
    VECTOR  vec;
    VECTOR  sq;
    MATRIX  ymat;
    int     yaw;
    int     pitch;
    int     sx;
    int     sy;
    int     sz;

    RotMatrixZYX_gte( &work->field_1A44, &rot );

    if ( work->field_196C < 3 )
    {
        mat = work->body[ 0 ].objs->objs[ 5 ].world;
    }
    else
    {
        mat = work->body3.objs->objs[ 0 ].world;
    }

    DG_TransposeMatrix( &mat, &mat );
    MulMatrix2( &mat, &rot );

    sx = rot.m[ 0 ][ 2 ];
    sy = rot.m[ 2 ][ 2 ];
    sz = rot.m[ 1 ][ 2 ];

    yaw = ratan2( sx, sy ) & 0xFFF;
    pitch = ratan2( -sz, SquareRoot0( sx * sx + sy * sy ) ) & 0xFFF;

    if ( pitch >= 0x801 )
    {
        pitch -= 0x1000;
    }
    if ( yaw >= 0x801 )
    {
        yaw -= 0x1000;
    }

    if ( yaw < -0x12C )
    {
        yaw = -0x12C;
    }
    else if ( yaw > 0x12C )
    {
        yaw = 0x12C;
    }

    if ( pitch < -0x12C )
    {
        pitch = -0x12C;
    }
    else if ( pitch > 0x12C )
    {
        pitch = 0x12C;
    }

    if ( work->field_198C.vy != yaw )
    {
        work->field_1ACC |= 4;
    }

    work->field_198C.vx = s17a_800E4B0C( work->field_198C.vx, pitch, 0x1E );
    work->field_198C.vy = s17a_800E4B0C( work->field_198C.vy, yaw, 0x1E );
    work->field_198C.vz = s17a_800E4B0C( work->field_198C.vz, 0, 0x1E );

    ymat = DG_ZeroMatrix;
    RotMatrixY( work->field_1A3C, &ymat );

    ymat.t[ 0 ] = work->body[ 0 ].objs->objs[ 1 ].world.t[ 0 ];
    ymat.t[ 1 ] = work->body[ 0 ].objs->objs[ 1 ].world.t[ 1 ];
    ymat.t[ 2 ] = work->body[ 0 ].objs->objs[ 1 ].world.t[ 2 ];

    s01a_800E2364( &ymat, &work->field_1A2C, &vec );

    Square0( &vec, &sq );

    yaw = ratan2( vec.vx, vec.vz ) & 0xFFF;
    pitch = ratan2( -vec.vy, SquareRoot0( sq.vx + sq.vz ) ) & 0xFFF;

    if ( pitch >= 0x801 )
    {
        pitch -= 0x1000;
    }
    if ( yaw >= 0x801 )
    {
        yaw -= 0x1000;
    }

    if ( yaw < -0x12C )
    {
        yaw = -0x12C;
    }
    else if ( yaw > 0x12C )
    {
        yaw = 0x12C;
    }

    if ( pitch < 0 )
    {
        pitch = 0;
    }
    else if ( pitch > 0x96 )
    {
        pitch = 0x96;
    }

    work->field_199C.vx = s17a_800E4B0C( work->field_199C.vx, pitch, 0x1E );
    work->field_199C.vy = s17a_800E4B0C( work->field_199C.vy, yaw, 0x1E );
}

void s17a_800E4A58( MGRexWork *work, SVECTOR *pos )
{
    SVECTOR *tbl;
    int      idx;
    int      best;
    int      i;
    int      vx;
    int      vz;
    int      d;
    int      dist;
    int      dir;
    int      r;

    vx = pos->vx;
    vz = pos->vz;

    idx = 0;
    best = 0x7FFFFFFF;

    tbl = s17a_800C56E4;
    for ( i = 0; i < 0xE; i++, tbl++ )
    {
        d = ( vx - tbl->vx ) >> 2;
        dist = d * d;
        d = ( vz - tbl->vz ) >> 2;
        dist += d * d;

        if ( best >= dist )
        {
            best = dist;
            idx = i;
        }
    }

    work->field_1A50 = idx;

    r = GV_RandU( 2 ) & 1;
    dir = -1;
    if ( r )
    {
        dir = 1;
    }
    work->field_1A54 = dir;
}


int s17a_800E4B0C( int now, int dest, int step )
{
    int t;

    dest = ( dest - now ) & 0xFFF;
    if ( dest >= 0x800 )
    {
        dest -= 0x1000;
    }

    t = now + dest;
    if ( now < t )
    {
        now += step;
        if ( now >= t )
        {
            return t;
        }
    }
    else
    {
        now -= step;
        if ( now <= t )
        {
            return t;
        }
    }

    return now;
}
