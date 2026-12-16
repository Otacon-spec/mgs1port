/* source/overlays/s19a/s19a_800DAE40.c
 *
 * Takabe jeep-sne act (0x800DAE40, 436 instructions, frame 0xC0).  Port of
 * source/overlays/s19b/takabe/jeep_sne/jeep_sne.c : s19b_jlamp2_800D596C
 * with the s19a revision differences:
 *   - no Takabe_JeepSystem.field_4C 0xFFFF0000 / 0x2 blocks
 *   - no GM_ActObject2/weapon update; the composed matrix (field_8E4) is
 *     copied straight into the 32-byte matrix behind the pointer global at
 *     0x800E0E10 (s19b stores it through work->weapon.objs->world)
 *   - no Takabe_JeepSystem.field_5C store in the homing-tail branch
 *   - the two 12-byte "pivot" constants are at 0x800C38F4 (rot) and
 *     0x800C38FC (offset add) instead of 0x800C3A48 / 0x800C3A50
 *   - the 0x800C3904 reflex counter replaces s19b_dword_800C3A58
 *
 * Work layout is identical to the s19b jeep_sne Work (verified against the
 * disassembly): field_7E0 0x7E0, field_8CC 0x8CC, field_8D4 0x8D4,
 * field_8E4 0x8E4 (MATRIX), field_904/908/90C 0x904/0x908/0x90C,
 * target 0x910, field_918 0x918, field_920 0x920, field_928 0x928,
 * field_92C 0x92C, hp 0x93C, field_940/944/948 0x940/0x944/0x948,
 * field_950 0x950.
 */

#include "linkvar.h"
#include "game/game.h"
#include "game/camera.h"

typedef struct _Work
{
    GV_ACT         actor;              /* 0x000 */
    CONTROL       *root_ctrl;          /* 0x020 */
    MATRIX        *root_mat;           /* 0x024 */
    CONTROL        control;            /* 0x028 */
    OBJECT         body;               /* 0x0A4 */
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[ 16 + 1 ];
    MOTION_SEGMENT m_segs2[ 16 + 1 ];
    SVECTOR        rots[ 16 ];
    SVECTOR        adjust[ 16 ];
    MATRIX         light[ 2 ];
    SVECTOR        field_7E0;
    OBJECT         weapon;
    SVECTOR        field_8CC;
    SVECTOR        field_8D4;
    char           pad_8E4[ 0x8E4 - 0x8D4 - sizeof( SVECTOR ) ];
    MATRIX         field_8E4;
    int            field_904;
    int            field_908;
    int            field_90C;
    char           pad_910[ 0x910 - 0x90C - sizeof( int ) ];
    TARGET        *target;
    char           pad_918[ 0x918 - 0x910 - sizeof( TARGET * ) ];
    void          *field_918;
    char           pad_920[ 0x920 - 0x918 - sizeof( void * ) ];
    int            field_920;
    char           pad3a[ 0x928 - 0x920 - sizeof( int ) ];
    int            field_928;
    int            field_92C;
    char           pad3b[ 0x93C - 0x92C - sizeof( int ) ];
    int            hp;
    int            field_940;
    int            field_944;
    int            field_948;
    char           pad_950[ 0x950 - 0x948 - sizeof( int ) ];
    int            field_950;
    char           pad4[ 0x958 - 0x950 - sizeof( int ) ];
    SVECTOR        pos;
} Work;

extern SVECTOR     s19a_dword_800C38F4;      /* 0x800C38F4 pivot          */
extern SVECTOR     s19a_dword_800C38FC;      /* 0x800C38FC offset         */
extern int         s19a_dword_800C3904;      /* 0x800C3904 reflex counter */
extern MATRIX     *s19a_dword_800E0E10;      /* 0x800E0E10 composed matrix */

extern void        GM_CheckShukanReverse( unsigned short *pInput );
extern void        GM_CheckShukanReverseAnalog( unsigned char *pInput );
extern MATRIX     *RotMatrixZYX( SVECTOR *r, MATRIX *m );
extern MATRIX     *CompMatrix( MATRIX *m0, MATRIX *m1, MATRIX *m2 );
extern void        ReadRotMatrix( MATRIX *m );
extern VECTOR     *Square0( VECTOR *v0, VECTOR *v1 );
#ifndef MGS_PC_PORT
extern long        SquareRoot0( long a );
extern long        ratan2( long y, long x );
#endif
extern void        GM_GetHomingTarget2( MATRIX *world, int ang, int *yaw, int *pitch,
                                        int map, int max_dist, int max_ang );

void s19a_800DAE40( Work *work )
{
    SVECTOR  rot;
    MATRIX   mat;
    SVECTOR  vec1;
    SVECTOR  rot2;
    MATRIX   rmat;
    SVECTOR  vec2;
    SVECTOR  vec3;
    VECTOR   vec4;
    int      buttons;
    int      dy;
    int      yaw;
    int      pitch;
    int      dx;
    int      flag;
    int      fp;
    int      thresh;
    int      ang;
    int      dir;
    int      tmp;
    GV_PAD  *pad;
    DG_OBJ  *obj;
    DG_OBJS *objs;

    dx = 0;
    dy = 0;
    work->field_92C = 0;

    if ( work->field_950 == 0 )
    {
        pad     = GV_PadData;
        buttons = pad->status;

        if ( pad->analog == GV_PAD_ANALOG )
        {
            dx = pad->left_dx;
            dy = pad->left_dy;

            if ( dx >= 0x80 )
            {
                dx -= 0xC0;
                if ( dx < 0 )
                {
                    dx = 0;
                }
            }
            else
            {
                dx -= 0x40;
                if ( dx > 0 )
                {
                    dx = 0;
                }
            }

            if ( dy >= 0x80 )
            {
                dy -= 0xC0;
                if ( dy < 0 )
                {
                    dy = 0;
                }
            }
            else
            {
                dy -= 0x40;
                if ( dy > 0 )
                {
                    dy = 0;
                }
            }

            dx *= 2;
            dy *= 2;
        }

        if ( dx == 0 && dy == 0 )
        {
            if ( buttons & PAD_L )
            {
                dx = -0x80;
            }
            if ( buttons & PAD_R )
            {
                dx = 0x7F;
            }
            if ( buttons & PAD_U )
            {
                dy = -0x80;
            }
            if ( buttons & PAD_D )
            {
                dy = 0x7F;
            }
        }

        if ( GM_PlayerStatus & PLAYER_WATCH )
        {
            GM_CheckShukanReverse( (unsigned short *)&buttons );
            dy += 0x80;
            GM_CheckShukanReverseAnalog( (unsigned char *)&dy );
            dy -= 0x80;
        }
    }
    else
    {
        buttons = 0;
        dy      = 0;
    }

    fp = GM_Camera.first_person;
    if ( fp == 0 )
    {
        if ( s19a_dword_800C3904 > 0 )
        {
            s19a_dword_800C3904--;
        }
        thresh = 0x12;
    }
    else
    {
        if ( s19a_dword_800C3904 < 0xF )
        {
            s19a_dword_800C3904++;
        }
        thresh = 0xD;
    }

    if ( s19a_dword_800C3904 < thresh )
    {
        work->field_948 = 0;
    }
    else
    {
        work->field_948 = 1;
    }

    rot = s19a_dword_800C38F4;
    work->field_8CC.vy = ( work->field_8D4.vy + work->root_ctrl->rot.vy ) & 0xFFF;
    DG_SetPos2( &rot, &work->field_8D4 );
    RotMatrixZYX( &work->field_8D4, &mat );
    mat.t[ 0 ] = rot.vx;
    mat.t[ 1 ] = rot.vy;
    mat.t[ 2 ] = rot.vz;
    CompMatrix( work->root_mat, &mat, &work->field_8E4 );
    *s19a_dword_800E0E10 = work->field_8E4;

    flag = buttons;
    if ( work->field_940 != 0 && work->field_950 == 0 )
    {
        flag &= ~PAD_UDLR;
        dx = 0;
        dy = 0;
        if ( GM_Camera.first_person )
        {
            flag |= 0x10;
        }
        else
        {
            flag &= ~0x10;
        }
    }

    work->field_908 -= dx / 4;
    if ( dx < 0 )
    {
        work->field_92C |= 2;
    }
    else if ( dx > 0 )
    {
        work->field_92C |= 4;
    }

    work->field_8D4.vy = GV_NearExp4P( work->field_8D4.vy, work->field_908 );

    if ( fp == 1 )
    {
        work->field_90C = GV_NearExp4P( work->field_90C, ( dy * 300 ) / 128 );
    }
    else
    {
        work->field_90C = GV_NearExp4P( work->field_90C, 0 );
    }

    if ( work->field_904 != 0 )
    {
        work->field_904--;
    }

    if ( ( buttons & 0x80 ) && work->field_904 == 0 )
    {
        work->field_904 = 3;
        work->field_92C |= 1;
    }

    if ( flag & 0x10 )
    {
        GM_Camera.first_person = 1;
        GM_PlayerStatus |= PLAYER_WATCH;
    }
    else
    {
        GM_Camera.first_person = 0;
        GM_PlayerStatus &= ~PLAYER_WATCH;
    }

    rot2 = s19a_dword_800C38F4;

    if ( fp == 0 )
    {
        GM_PlayerControl->rot = work->field_8CC;
        GM_SnakeCamera.rotate2.vy = work->field_8CC.vy;
    }
    else
    {
        GM_PlayerControl->rot.vy = work->field_8CC.vy;
        obj      = &GM_PlayerBody->objs->objs[ 6 ];
        vec3.vx  = obj->world.m[ 0 ][ 2 ];
        vec3.vy  = 0;
        vec3.vz  = obj->world.m[ 2 ][ 2 ];
        ang      = obj->world.m[ 1 ][ 2 ];
        GM_SnakeCamera.rotate2.vx = work->field_90C - ratan2( ang, GV_VecLen3( &vec3 ) );
        GM_SnakeCamera.rotate2.vy = work->field_8CC.vy;
    }

    vec2    = GM_PlayerControl->rot;
    vec2.vy -= work->root_ctrl->rot.vy;
    DG_SetPos2( &DG_ZeroVector, &vec2 );
    GV_AddVec3( &s19a_dword_800C38FC, &work->field_7E0, &vec1 );
    DG_RotVector( &vec1, &vec1, 1 );
    GV_AddVec3( &vec1, &rot2, &vec1 );
    DG_SetPos2( &vec1, &vec2 );
    ReadRotMatrix( &rmat );
    CompMatrix( work->root_mat, &rmat, (MATRIX *)GM_PlayerBody->objs );

    GM_PlayerControl->mov.vx = work->body.objs->world.t[ 0 ];
    GM_PlayerControl->mov.vy = work->body.objs->world.t[ 1 ];
    GM_PlayerControl->mov.vz = work->body.objs->world.t[ 2 ];

    GM_GetHomingTarget2( (MATRIX *)s19a_dword_800E0E10, work->field_8CC.vy,
                         &yaw, &pitch, GM_CurrentMap, 0x1770, 0x80 );

    objs     = GM_PlayerBody->objs;
    vec4.vx  = objs->world.m[ 0 ][ 2 ];
    vec4.vy  = 0;
    vec4.vz  = objs->world.m[ 2 ][ 2 ];
    Square0( &vec4, &vec4 );
    dir = -ratan2( objs->world.m[ 1 ][ 2 ], SquareRoot0( vec4.vx + vec4.vz ) );

    if ( yaw == -1 )
    {
        work->field_8D4.vx = GV_NearExp4( work->field_8D4.vx, 0 );
    }
    else
    {
        work->field_8D4.vx = GV_NearExp4( work->field_8D4.vx, pitch - dir );
    }
}
