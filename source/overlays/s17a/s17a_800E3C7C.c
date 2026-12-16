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
extern SVECTOR s17a_800C56E4[]; /* 14-entry SVECTOR table @0x800C56E4 */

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
void s17a_800E3C7C( MGRexWork *work )
{
    MATRIX   *m;
    DG_OBJ   *obj;
    MATRIX    mat;
    SVECTOR   pos;
    RADAR_ANG ang;
    VECTOR    sq;
    VECTOR    vec;
    SVECTOR   point;
    VECTOR    v1;
    VECTOR    v2;
    int       yaw;
    int       dist;
    int       d;
    int       sx;
    int       sy;
    int       sz;
    int       flag;
    int       base_yaw;
    int       dx;
    int       dy;
    int       dz;

    flag = 0;

    if ( work->field_1988 != 0 )
    {
        work->field_1988--;
        work->field_1980 = 1;
        work->field_1984 = 0xFF;
    }

    m = work->field_1A28;

    pos.vx = mat.t[ 0 ] = m->t[ 0 ];
    pos.vy = mat.t[ 1 ] = m->t[ 1 ];
    pos.vz = mat.t[ 2 ] = m->t[ 2 ];

    if ( work->field_196C < 3 )
    {
        RotMatrix_gte( &s17a_800C56D4, &mat );

        if ( GM_GameStatus & 1 )
        {
            work->field_1988 = 1;
        }
    }
    else
    {
        RotMatrix_gte( &s17a_800C56DC, &mat );

        if ( GM_GameStatus & 2 )
        {
            work->field_1988 = 0x5A;
        }
    }

    MulMatrix2( m, &mat );

    sx = mat.m[ 0 ][ 2 ];
    sy = mat.m[ 2 ][ 2 ];
    sz = mat.m[ 1 ][ 2 ];

    ang.yaw = ratan2( sx, sy );
    ang.pitch = ratan2( -sz, SquareRoot0( sx * sx + sy * sy ) );
    ang.range = 0x7530;

    if ( work->field_1988 == 0 )
    {
        int yaw0;
        int pitch0;
        int dist0;

        s01a_800E2364( &mat, &GM_PlayerControl->mov, &vec );

        vec.vx >>= 2;
        vec.vy >>= 2;
        vec.vz >>= 2;

        Square0( &vec, &sq );

        yaw0 = ratan2( vec.vx, vec.vz ) & 0xFFF;
        pitch0 = ratan2( -vec.vy, SquareRoot0( sq.vx + sq.vz ) ) & 0xFFF;
        dist0 = SquareRoot0( sq.vx + sq.vy + sq.vz ) * 4;

        if ( yaw0 >= 0x800 )
        {
            yaw0 -= 0x1000;
        }
        if ( pitch0 >= 0x800 )
        {
            pitch0 -= 0x1000;
        }

        work->field_1A5C = 0;

        if ( abs( yaw0 ) < work->field_05B0 / 2 &&
             abs( pitch0 ) < work->field_05B4 / 2 &&
             dist0 < 0x7530 )
        {
            if ( s17a_800E2F68( work->control.map->hzd, &pos, &GM_PlayerControl->mov, 0xF, 2 ) == 0 )
            {
                work->field_1A2C = GM_PlayerControl->mov;
                s17a_800E3BA8( work, 2 );
                flag = 1;
            }
            else if ( work->field_196C < 3 )
            {
                int t1, t2, t3;

                HZD_GetOnlinePoint( &point );

                t1 = ( GM_PlayerControl->mov.vx - point.vx ) >> 2;
                t2 = ( GM_PlayerControl->mov.vy - point.vy ) >> 2;
                t3 = ( GM_PlayerControl->mov.vz - point.vz ) >> 2;

                if ( t1 * t1 + t2 * t2 + t3 * t3 <= 0x022550 )
                {
                    work->field_1A2C = GM_PlayerControl->mov;
                    s17a_800E3BA8( work, 2 );
                    flag = 1;
                    work->field_1A5C = 1;
                }
            }
        }

        GM_ConfigControlAttribute( &work->control4, 5 );
        GM_ConfigControlRadarparam( &work->control4, ang.yaw, ang.range, (u_short)work->field_05B0, 0 );
    }
    else
    {
        GM_ConfigControlAttribute( &work->control4, 1 );
        GM_ConfigControlRadarparam( &work->control4, ang.yaw, 0x3E8, (u_short)work->field_05B0, 0 );
    }

    work->control4.mov = pos;
    ((volatile SVECTOR *)&work->control4.mov)->vy = GM_PlayerControl->mov.vy;
    /* The always-false test folds in combine after cse; its dead inner
       loop label keeps the two GM_PlayerControl constant loads on
       separate cse paths without changing the emitted instructions. */
    if ( ( (int)work & ~(int)work ) )
    {
        while ( flag )
        {
            flag = 2;
            break;
        }
    }

    obj = &(*(DG_OBJS * volatile *)&work->body[ 0 ].objs)->objs[ 4 ];
    base_yaw = work->field_1A3C;

    v1.vx = ( work->field_1A2C.vx - obj->world.t[ 0 ] ) >> 2;
    v1.vy = ( work->field_1A2C.vy - obj->world.t[ 1 ] ) >> 2;
    v1.vz = ( work->field_1A2C.vz - obj->world.t[ 2 ] ) >> 2;

    Square0( &v1, &v2 );

    dist = SquareRoot0( v2.vx + v2.vz ) * 4;
    {
        int diff;

        diff = ratan2( v1.vx, v1.vz ) & 0xFFF;
        base_yaw = diff - base_yaw;
        diff = base_yaw & 0xFFF;
        if ( diff >= 0x800 )
        {
            diff -= 0x1000;
        }

        work->field_1A38 = diff;
        work->field_1A34 = dist;
    }

    switch ( work->field_1980 )
    {
    case 0:
        if ( work->field_1950 == 0 )
        {
            if ( ( work->field_1A4C & 0xFF ) > 0x80 )
            {
                d = work->field_1A3C + 0x12C;
            }
            else
            {
                d = work->field_1A3C - 0x12C;
            }
            work->field_1A44.vy = GV_NearSpeed( work->field_1A44.vy, d, 5 );

            {
                int lx, ly, lz;

                lx = ( work->field_1A2C.vx - pos.vx ) / 4;
                ly = ( work->field_1A2C.vy - pos.vy ) / 4;
                lz = ( work->field_1A2C.vz - pos.vz ) / 4;

                work->field_1A44.vx = ratan2( -ly, SquareRoot0( lx * lx + lz * lz ) );
            }
            work->field_1A44.vz = 0;

            if ( --work->field_1A4C > 0 )
            {
                break;
            }

            if ( work->field_1A50 == -1 )
            {
                s17a_800E4A58( work, &work->field_1A2C );
            }
            else
            {
                work->field_1A50 += work->field_1A54;

                if ( work->field_1A50 < 0 )
                {
                    work->field_1A50 = 0xD;
                }
                else if ( work->field_1A50 >= 0xE )
                {
                    work->field_1A50 = 0;
                }
            }

            work->field_1A2C = s17a_800C56E4[ work->field_1A50 ];
            work->field_1A4C = 0x100;
        }
        else
        {
            work->field_1A44.vy = *(u_short *)&work->field_1A3C;
        }
        break;

    case 1:
        if ( work->field_1950 == 0 )
        {
            if ( ( work->field_1A4C & 0xFF ) > 0x80 )
            {
                d = work->field_1A3C + 0x12C;
            }
            else
            {
                d = work->field_1A3C - 0x12C;
            }
            work->field_1A44.vy = GV_NearSpeed( work->field_1A44.vy, d, 5 );

            work->field_1A44.vx = 0x12C;

            if ( --work->field_1A4C <= 0 )
            {
                work->field_1A4C = 0xFF;
            }
        }
        else
        {
            work->field_1A44.vy = *(u_short *)&work->field_1A3C;
        }

        if ( --work->field_1984 < 0 )
        {
            work->field_1980 = 0;
            work->field_1984 = 0;
        }

        work->field_1A50 = -1;
        break;

    case 2:
        dx = ( work->field_1A2C.vx - pos.vx ) / 4;
        dy = ( work->field_1A2C.vy - pos.vy ) / 4;
        dz = ( work->field_1A2C.vz - pos.vz ) / 4;

        yaw = ratan2( dx, dz );
        work->field_1A44.vx = ratan2( -dy, SquareRoot0( dx * dx + dz * dz ) );
        work->field_1A44.vy = yaw;
        work->field_1A44.vz = 0;
        work->control4.radar_atr |= 0x1000;
        work->field_1A2C = GM_PlayerControl->mov;

        if ( flag == 0 )
        {
            work->field_1984 = work->field_1984 - 1;
        }

        if ( --work->field_1984 >= 0 )
        {
            work->field_1A50 = -1;
            break;
        }

        if ( work->field_06FC != 2 )
        {
            work->field_1A50 = -1;
            break;
        }

        s17a_800E3BA8( work, 1 );
        work->field_1A50 = -1;
        break;
    }

    s17a_800E46F8( work );
}

