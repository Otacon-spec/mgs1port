#include "game/camera.h"
extern GM_CameraSystemWork GM_Camera;
extern GM_SnakeCameraWork GM_SnakeCamera;
extern UnkCameraStruct2 gUnkCameraStruct2_800B7868;
extern int s07b_dword_800E5BB8;
extern void *s07b_dword_800E5BB0;
extern char s07b_dword_800E5BC8[];
extern void *NewKogaku2();
#include "chara/psyco/psyco.h"

#include <stdio.h>
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "chara/snake/shadow.h"
#include "okajima/blood.h"
#include "takabe/sepia.h"
#include "game/navi.h"
#include "takabe/cineutil.h"

#ifdef MGS_PC_PORT
void *NewPsychoChair( void );
#endif

/*---------------------------------------------------------------------------*/

#define BODY_DATA   GV_StrCode( "psycho" )
#define MOTION_DATA GV_StrCode( "psycho" )

#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE \
                    | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )

typedef struct _Work {
    /* 0x000 */ GV_ACT         actor;
    /* 0x020 */ CONTROL        control;
    /* 0x09C */ OBJECT         body;
    /* 0x180 */ MOTION_CONTROL m_ctrl;
    /* 0x1D0 */ MOTION_SEGMENT m_segs1[ 17 ];
    /* 0x434 */ MOTION_SEGMENT m_segs2[ 17 ];
    /* 0x698 */ SVECTOR        rots[ 16 ];
    /* 0x718 */ SVECTOR        adjust[ 16 ];
    /* 0x798 */ MATRIX         light[ 2 ];

    /* 0x7D8 */ void     *field_7D8;
    /* 0x7DC */ void     *field_7DC;
    /* 0x7E0 */ u_short *field_7E0;
    /* 0x7E4 */ char pad7E4[ 0x48 ];
    /* 0x82C */ void     *field_82C;
    /* 0x830 */ void     *field_830;
    /* 0x834 */ void     *field_834;
    /* 0x838 */ int field_838;
    /* 0x83C */ int field_83C;
    /* 0x840 */ int     field_840;
    /* 0x844 */ short   field_844;
    /* 0x846 */ short   field_846;
    /* 0x848 */ int     field_848;

    /* 0x84C */ int field_84C;

    /* 0x850 */ int field_850;

    /* 0x854 */ void *field_854;
    /* 0x858 */ int field_858;

    /* 0x85C */ void *field_85C;
    /* 0x860 */ int field_860;

    /* 0x864 */ int field_864;

    /* 0x868 */ int field_868;
    /* 0x86C */ short field_86C;

    /* 0x86E */ short field_86E;

    /* 0x870 */ SVECTOR field_870;
    /* 0x878 */ SVECTOR field_878;
    /* 0x880 */ SVECTOR field_880;
    /* 0x888 */ char pad888[ 0x8 ];

    /* 0x890 */ SVECTOR pos;
    /* 0x898 */ SVECTOR rot;

    /* 0x8A0 */ int      field_8A0;

    /* 0x8A4 */ int     n_points;
    /* 0x8A8 */ SVECTOR points[ 8 ];

    /* 0x8E8 */ char pad8E8[ 0x4 ];

    /* 0x8EC */ u_short field_8EC;
    /* 0x8EE */ short field_8EE;

    /* 0x8F0 */ int     *field_8F0;
    /* 0x8F4 */ MENU_BAR_CONF lifebar;
    /* 0x900 */ int      field_900;
    /* 0x904 */ POLY_F4  white_screen[ 2 ];
    /* 0x934 */ POLY_FT4 hideo_b[ 2 ];
    /* 0x984 */ POLY_FT4 hideo_s[ 2 ];
    /* 0x9D4 */ POLY_FT4 hideo[ 2 ];
    /* 0xA24 */ POLY_F4  black_screen[ 2 ];
    /* 0xA54 */ DG_TEX  *hideo_tex;
    /* 0xA58 */ int      picture_count;
    /* 0xA5C */ int      field_A5C;
    /* 0xA60 */ short    field_A60;
    /* 0xA62 */ u_char field_A62;
    /* 0xA63 */ u_char field_A63;

    /* 0xA64 */ short field_A64;
    /* 0xA66 */ short field_A66;

    /* 0xA68 */ short field_A68;
    /* 0xA6A */ short field_A6A;
    /* 0xA6C */ SVECTOR field_A6C;
    /* 0xA74 */ SVECTOR field_A74;
    /* 0xA7C */ char padA7C[ 0x4 ];
    /* 0xA80 */ GV_PAD *field_A80;
    /* 0xA84 */ GV_PAD *field_A84;
    /* 0xA88 */ u_char weapon_lock[ 8 ];

    /* 0xA90 */ int      proc_id;
    /* 0xA94 */ NAVIGATE navi;
    /* 0xAB4 */ int      field_AB4;
    /* 0xAB8 */ int      field_AB8;
    /* 0xABC */ int      field_ABC[ 4 ];
    /* 0xACC */ int      field_ACC[ 6 ];
    /* 0xAE4 */ char     field_AE4[ 4 ];
} Work;

typedef struct _Name7 {
    char chars[ 7 ];
} Name7;

int s07b_dword_800C3390 = 0x01900388;
int s07b_dword_800C3394 = 0x00F00140;
int s07b_dword_800C3398 = 0x00000078;
int s07b_dword_800C339C = 0x00240018;
int s07b_dword_800C33A0 = 0x00480030;
int s07b_dword_800C33A4 = 0x00E0002C;
int s07b_dword_800C33A8 = 0x00000040;
int s07b_dword_800C33AC = 0x800CED04;
int s07b_dword_800C33B0 = 0x800CF130;
int s07b_dword_800C33B4 = 0x800CF130;
int s07b_dword_800C33B8 = 0x800CF130;
int s07b_dword_800C33BC = 0x800CDF40;
int s07b_dword_800C33C0 = 0x800CE134;
int s07b_dword_800C33C4 = 0x800CE2A8;
int s07b_dword_800C33C8 = 0x800CE43C;
int s07b_dword_800C33CC = 0x800CE660;
int s07b_dword_800C33D0 = 0x800CE85C;
int s07b_dword_800C33D4 = 0x800CEA18;
int s07b_dword_800C33D8 = 0x00000000;
int s07b_dword_800C33DC = 0x0000FA24;
int s07b_dword_800C33E0 = 0x00000000;
int s07b_dword_800C33E4 = 0x00000064;
int s07b_dword_800C33E8 = 0x0000FC00;
int s07b_dword_800C33EC = 0x00000000;
int s07b_dword_800C33F0 = 0x00000000;
int s07b_dword_800C33F4[ 3 ] = { 1500, 750, 250 };
int s07b_dword_800C3400 = 0x03E8012C;
int s07b_dword_800C3404 = 0x0000012C;

const char s07b_dword_800E4F5C[] = "shukan mode off\n";
const char s07b_dword_800E4F70[] = "shukan mode on\n";
const char s07b_dword_800E4F80[] = "psy shukan on %d\n";
const char s07b_dword_800E4F94[] = "psy shukan off %d\n";
const char s07b_dword_800E4FA8[] = "スネーク";
const char s07b_dword_800E4FB4[] = "attack end\n";
const char s07b_dword_800E4FC0[] = "胸像１";
const char s07b_dword_800E4FC8[] = "胸像２";

const char s07b_dword_800E4FD0[] = {0x0, 0x0, 0x0, 0x0};

SVECTOR SECTION(".bss") s07b_dword_800E5BE0;

/*---------------------------------------------------------------------------*/

extern void *NewPadManager( void );

/*---------------------------------------------------------------------------*/

void s07b_800CAD54( Work *work, int se_id )
{
    SVECTOR tmp;
    int dir, turn, ang, pan;

    GV_SubVec3( &work->control.mov, &GM_PlayerPosition, &tmp );
    GV_VecLen3( &tmp );
    dir = GV_VecDir2( &tmp );

    if ( GM_Camera.first_person )
    {
        turn = GM_SnakeCamera.rotate2.vy;
        ang = dir + 1024;
    }
    else
    {
        turn = gUnkCameraStruct2_800B7868.rotate.vy;
        ang = dir + 1024;
    }

    pan = rcos( ( ang - turn ) & 4095 ) * 31 / 4096;
    if ( pan < 0 ) pan += 255;

    GM_SeSet2( pan, 63, se_id );
}

void s07b_800CAE00( Work *work )
{
    SVECTOR tmp, dir;
    CONTROL *control;
    SVECTOR *pos, *rot;
    int scale, len, diff;

    control = &work->control;

    if ( control->mov.vy < ( control->levels[ 0 ] + control->height ) )
    {
        control->mov.vy = control->levels[ 0 ] + control->height;
    }

    pos = &work->pos;
    scale = work->field_86E;
    if ( scale == 0 ) scale = 96;

    GV_SubVec3( &control->mov, pos, &tmp );

    len = GV_VecLen3( &tmp );
    if ( scale < len )
    {
        GV_LenVec3( &tmp, &dir, len, scale );
        GV_AddVec3( pos, &dir, pos );
    }
    else
    {
        *pos = control->mov;
    }

    rot = &work->rot;
    diff = GV_DiffDirS( rot->vy, control->rot.vy );
    if ( ABS( diff ) > 128 )
    {
        rot->vy += ( diff > 0 ) ?  128 : -128;
    }
    else
    {
        rot->vy = control->rot.vy;
    }

    DG_SetPos2( pos, rot );
}

void s07b_800CAF54( Work *work )
{
    SVECTOR indices;

    indices.vx = 0;
    indices.vy = 6;
    indices.vz = 12;
    indices.pad = 15;
    work->field_7D8 = NewShadow2( &work->control, &work->body, indices,
                                  &work->field_7DC );
}

void s07b_800CAFC8( Work *work )
{
    GCL_ARGS args;
    long argv[ 1 ];

    if ( work->field_850 & 0x10 )
    {
        work->field_850 &= ~0x10;
        if ( (short)work->field_846 < 0 )
        {
            if ( work->proc_id >= 0 )
            {
                args.argc = 1;
                args.argv = argv;
                argv[ 0 ] = *(short *)&work->field_7E0[ 0x13 ];
                GCL_ExecProc( work->proc_id, &args );
            }
            GV_DestroyActor( work );
        }
        else
        {
            work->field_844 = work->field_846;
            work->field_848 = 0;
        }
    }
}
void s07b_800CB068( int a0 )
{
    GV_MSG msg;

    msg.address = 0xC4C3;
    msg.message_len = 2;
    if ( a0 )
    {
        msg.message[ 0 ] = 0xD182;
    }
    else
    {
        msg.message[ 0 ] = 0x6B;
    }
    msg.message[ 1 ] = 0x400;
    GV_SendMessage( &msg );
}

void s07b_800CB0B4( Work *work, int mode )
{
    if ( mode != 0 )
    {
        if ( GM_Item != IT_NVG && GM_Item != IT_ThermG && work->field_830 == 0 )
        {
            work->field_830 = NewSepia_800C5214();
        }
    }
    else
    {
        if ( work->field_830 != 0 )
        {
            GV_DestroyOtherActor( work->field_830 );
        }
        work->field_830 = 0;
    }
}
void s07b_800CB0B4( Work *work, int );

void s07b_800CB130( Work *work )
{
    if ( work->field_864 != 0 )
    {
        if ( work->field_864 > 0 )
        {
            work->field_864--;
            if ( work->field_864 == 0 && !( work->field_84C & 1 ) )
            {
                if ( !( work->field_850 & 1 ) )
                {
                    work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
                }
                s07b_800CB0B4( work, 0 );
                s07b_800CB068( 0 );
                printf( s07b_dword_800E4F5C );
            }
        }
        else
        {
            work->field_864++;
            if ( work->field_864 == 0 && ( work->field_84C & 1 ) )
            {
                work->body.objs->flag |= DG_FLAG_INVISIBLE;
                s07b_800CB0B4( work, 1 );
                s07b_800CB068( 1 );
                printf( s07b_dword_800E4F70 );
            }
        }
    }
}
void s07b_800CB224( Work *work )
{
    SVECTOR tmp;

    GV_SubVec3( &GM_PlayerPosition, &work->control.mov, &tmp );
    work->control.turn.vy = GV_VecDir2( &tmp );
}

void s07b_800CB264( Work *work )
{
    SVECTOR tmp;

    GV_SubVec3( (SVECTOR *)&s07b_dword_800E5BB8, &work->control.mov, &tmp );
    work->control.turn.vy = GV_VecDir2( &tmp );
}
void s07b_800CB2A4( Work *work )
{
    extern int dword_8009F46C;
    extern u_short GM_WeaponTypes[];
    extern u_short GM_ItemTypes[];
    int vy;

    s07b_800CB130( work );

    if ( !( work->field_84C & 1 ) )
    {
        if ( !( work->field_A80->press & 0x10 ) )
        {
            goto fail;
        }

        if ( dword_8009F46C != 0 )
        {
            goto fail;
        }

        if ( GM_WeaponTypes[ linkvarbuf[ 0xE ] + 1 ] & 0x200 )
        {
            goto fail;
        }

        if ( GM_ItemTypes[ linkvarbuf[ 0xF ] + 1 ] & 2 )
        {
            goto fail;
        }

        if ( GM_PlayerStatus & 0x800 )
        {
            goto fail;
        }

        if ( linkvarbuf[ 0x5F ] == 0 )
        {
            goto first_person_check;
        }

        if ( linkvarbuf[ 0x5F ] != 1 )
        {
            goto fail;
        }

        if ( !( GM_PlayerStatus & 0x400 ) )
        {
            goto fail;
        }

    first_person_check:
        if ( GM_Camera.first_person == 0 )
        {
            goto fail;
        }

        work->field_84C |= 1;
        SetPadMask( -0x11 );
        work->field_864 = -1;
        GM_PlayerStatus |= 0x4000000;

        if ( GM_PlayerStatus & 0x10000 )
        {
            ClearPadMask( 0xF000 );
        }

        printf( s07b_dword_800E4F80, work->field_864 );

    fail:
        if ( work->field_864 != 0 )
        {
            return;
        }

        if ( !( work->field_850 & 1 ) )
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
            return;
        }
    }
    else
    {
        if ( GM_PlayerStatus & 0x10000 )
        {
            ClearPadMask( 0xF000 );
        }
        else
        {
            SetPadMask( 0xF000 );
        }

        if ( GV_Time % 45 == 0 )
        {
            GM_SeSet2( 0, 0x3F, 0x72 );
        }

        GM_PlayerBody->objs->flag &= ~DG_FLAG_INVISIBLE;

        GM_SnakeCamera.position.vx = *(u_short *)&work->body.objs->objs[ 6 ].world.t[ 0 ];
        GM_SnakeCamera.position.vy = *(u_short *)&work->body.objs->objs[ 6 ].world.t[ 1 ];
        GM_SnakeCamera.position.vz = *(u_short *)&work->body.objs->objs[ 6 ].world.t[ 2 ];
        GM_SnakeCamera.rotate2 = work->control.rot;
        GM_SnakeCamera.rotate2.vx = 0x168;
        GM_Camera.zoom = 0x140;
        GM_SnakeCamera.position.vy += 0x1E0;

        vy = work->control.turn.vy;
        s07b_800CB224( work );
        GM_SnakeCamera.rotate2.vy = work->control.turn.vy;
        work->control.turn.vy = vy;

        GM_PlayerControl->turn.vy = GM_PlayerControl->rot.vy;
        GM_PlayerControl->step.vx = 0;
        GM_PlayerControl->step.vz = 0;
        GM_PlayerControl->rot.vx = 0;
        GM_PlayerControl->rot.vz = 0;
        GM_PlayerControl->turn.vx = 0;
        GM_PlayerControl->turn.vz = 0;

        if ( work->field_A80->status & 0x10 )
        {
            if ( GM_Camera.first_person != 0 )
            {
                goto check864;
            }
        }

        work->field_84C &= ~1;
        ClearPadMask( -0x11 );

        if ( GM_Camera.first_person != 0 )
        {
            GM_PlayerBody->objs->flag |= DG_FLAG_INVISIBLE;
            GM_SnakeCamera.position = GM_PlayerPosition;
        }

        work->field_864 = 1;
        GM_PlayerStatus &= ~0x4000000;
        printf( s07b_dword_800E4F94, work->field_864 );

    check864:
        if ( work->field_864 != 0 )
        {
            return;
        }
    }

    work->body.objs->flag |= DG_FLAG_INVISIBLE;
}
void s07b_800CB6B0( Work *work, short x, short z, int where )
{
    SVECTOR vec;

    work->field_870.vx = x;
    work->field_870.vz = z;
    if ( (short)where > 0 )
    {
        work->field_86E = where;
    }
    vec.vx = x;
    vec.vy = 0;
    vec.vz = z;
    NavigateSetTarget( &work->navi, work->control.map->hzd, &vec );
    *(SVECTOR *)&vec = work->control.mov;
    vec.vy -= work->control.height;
    work->navi.addr = HZD_GetAddress( work->control.map->hzd, &vec, work->navi.addr );
    GM_ZoneNavi( &work->navi, &work->control );
}
void s07b_800CDCAC( Work *work, int a1 );

void s07b_800CB770( Work *work )
{
    SVECTOR mov;
    SVECTOR target;
    SVECTOR diff;
    int dist;
    int len;

    mov = work->control.mov;
    mov.vy = 0;
    work->navi.addr = HZD_GetAddress( work->control.map->hzd, &mov, work->navi.addr );
    GM_ZoneNavi( &work->navi, &work->control );
    dist = NavigateGetTargetDist( &work->navi, &work->control );
    target = work->navi.next_pos;
    target.vy = 0;
    GV_SubVec3( &target, &mov, &diff );
    len = GV_VecLen3( &diff );
    work->field_868 = 0;
    if ( dist < work->field_86E )
    {
        work->control.step = diff;
        work->field_868 = 1;
    }
    else
    {
        GV_LenVec3( &diff, &work->control.step, len, work->field_86E );
    }
    if ( work->field_854 == s07b_800CDCAC )
    {
        work->control.turn.vy = ( work->control.turn.vy + ( work->field_86C - 1 ) * 1024 ) & 0xFFF;
    }
}
void s07b_800CDCAC( Work *work, int a1 );

void s07b_800CB8CC( Work *work )
{
    SVECTOR mov;
    SVECTOR target;
    SVECTOR diff;
    int len;

    mov = work->control.mov;
    target = work->field_870;
    target.vy = 0;
    mov.vy = 0;
    GV_SubVec3( &target, &mov, &diff );
    len = GV_VecLen3( &diff );
    work->field_868 = 0;
    if ( work->control.n_touches != 0 )
    {
        work->field_868 = 1;
    }
    if ( len < work->field_86E )
    {
        work->control.step = diff;
        work->field_868 = 1;
    }
    else
    {
        GV_LenVec3( &diff, &work->control.step, len, work->field_86E );
    }
    if ( work->field_854 == s07b_800CDCAC )
    {
        work->control.turn.vy = ( work->control.turn.vy + ( work->field_86C - 1 ) * 1024 ) & 0xFFF;
    }
}
void s07b_800CB9E8( Work *work, int a1 )
{
    int n_points;
    int idx;
    int new_var;
    SVECTOR *pt;

    n_points = work->n_points;
    new_var = 0x20;

    goto rand;

check:
    new_var = 0x20;
    if ( pt->vz != work->field_870.vz )
    {
        goto done;
    }

rand:
    idx = GV_RandU( new_var ) % n_points;
    pt = &work->points[ idx ];

    if ( pt->vx == work->field_870.vx )
    {
        goto check;
    }

done:
    s07b_800CB6B0( work, pt->vx, pt->vz, a1 );
}

int s07b_800CBAA4( Work *work )
{
    SVECTOR vec;
    int diff;

    GV_SubVec3( &work->navi.next_pos, &work->control.mov, &vec );
    diff = ( GV_VecDir2( &vec ) - ( work->control.turn.vy & 0xFFF ) ) & 0xFFF;

    if ( diff < 0x800 )
    {
        if ( diff < 0x100 )
        {
            return 1;
        }
        if ( diff >= 0x501 )
        {
            return 3;
        }
        return 4;
    }
    else if ( diff >= 0xF01 )
    {
        return 1;
    }
    else if ( diff < 0xB00 )
    {
        return 3;
    }
    return 2;
}
void s07b_800CF9A0( Work *work, int a1 );
void s07b_800CF130( Work *work, int a1 );

void s07b_800CBB38( Work *work )
{
    int idx;

    switch ( work->field_844 )
    {
    case 2:
    case 9:
        idx = work->field_8EC;
        if ( idx == 5 && work->field_8F0 == 0 )
        {
            idx = 6;
        }
        else if ( idx == 6 && work->field_8F0 == 0 )
        {
            idx = 7;
        }
        work->field_8EC = idx;
        work->field_854 = *(void **)( (char *)&s07b_dword_800C33AC + idx * 4 );
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        break;

    case 8:
        work->field_854 = s07b_800CF130;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        break;

    case 3:
        work->field_854 = s07b_800CF9A0;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        break;
    }
}
void s07b_800CB8CC( Work *work );

void s07b_800CBC20( Work *work )
{
    MATRIX mtx;
    SVECTOR diff;
    SVECTOR dir;
    SVECTOR target;

    GV_SubVec3( &GM_PlayerPosition, (SVECTOR *)&s07b_dword_800E5BB8, &diff );
    dir.vz = 0;
    dir.vx = 0;
    dir.vy = GV_VecDir2( &diff );
    DG_SetPos2( (SVECTOR *)&s07b_dword_800E5BB8, &dir );
    DG_MovePos( (SVECTOR *)&s07b_dword_800C33D8 );
    ReadRotMatrix( &mtx );
    target.vx = mtx.t[ 0 ];
    target.vy = mtx.t[ 1 ];
    target.vz = mtx.t[ 2 ];
    s07b_800CB6B0( work, (short)mtx.t[ 0 ], (short)mtx.t[ 2 ], 0x60 );
    s07b_800CB8CC( work );
    s07b_800CB224( work );
}
void s07b_800CBCE8( Work *work )
{
    if ( work->field_83C != -1 )
    {
        if ( work->field_838 != 0 )
        {
            GV_DestroyActor( (void *)work->field_838 );
        }
        work->field_838 = 0;
        work->field_83C = -1;
        *(int *)work->field_7DC = 1;
    }
}
void s07b_800CBD4C( Work *work )
{
    if ( work->field_83C != 10 )
    {
        work->field_838 = (int)NewKogaku2( &work->control, &work->body, 6 );
        work->field_83C = 10;
        *(int *)work->field_7DC = 0;
    }
}
void s07b_800CBDA0( Work *work )
{
    if ( !( work->field_850 & 4 ) )
    {
        work->field_878.vy = -0x20;
        work->control.step.vy -= 0x20;
    }
}
void s07b_800CBDCC( Work *work, int obj_idx )
{
    MATRIX mat;

    DG_SetPos( &work->body.objs->objs[ obj_idx ].world );
    DG_MovePos( &s07b_dword_800C33E0 );
    DG_RotatePos( &s07b_dword_800C33E8 );
    ReadRotMatrix( &mat );
    NewBlood( &mat, 1 );
}
void s07b_800CBE34( Work *work, MATRIX *mat )
{
    SVECTOR vec;
    SVECTOR rot;
    SVECTOR pos;

    rot.vz = 0;
    GV_SubVec3( &work->control.mov, &GM_PlayerPosition, &vec );
    rot.vy = GV_VecDir2( &vec );
    pos.vx = vec.vy;
    pos.vz = SquareRoot0( vec.vx * vec.vx + vec.vz * vec.vz );
    rot.vx = ( -GV_VecDir2( &pos ) - 0x400 ) & 0xFFF;
    RotMatrixYXZ( &rot, mat );
    mat->t[ 0 ] = work->control.mov.vx;
    mat->t[ 1 ] = work->control.mov.vy;
    mat->t[ 2 ] = work->control.mov.vz;
}
void s07b_800CBF00( Work *work, u_char *p, u_char a2, int *q, int a4 )
{
    if ( a4 != 0 && *p == 0 )
    {
        (*p)++;
        s07b_800CAD54( work, 0x84 );
    }
    if ( *q != 0 )
    {
        *q = 0;
    }
    if ( *p != 0 )
    {
        (*p)++;
        if ( *p == a2 )
        {
            *q = 1;
            *p = 0;
            work->field_A63 = 8;
        }
    }
}
extern int dword_800BDD28;
extern int dword_8009F444;
extern int dword_8009F434;
extern int dword_8009F474;
extern int dword_8009F49C;
extern int dword_8009F480;
extern int amissile_alive_8009F490;

void s07b_800CBFB0( Work *work )
{
    int flag;
    int *p;
    u_char *r;
    u_char action;
    u_char action2;

    if ( GV_PauseLevel != 0 )
    {
        return;
    }
    if ( work->field_84C & 0x10 )
    {
        return;
    }
    if ( GM_GameStatus & 0x10000000 )
    {
        return;
    }
    flag = 0;
    if ( work->field_844 == 0 )
    {
        dword_800BDD28 = 0;
        dword_8009F444 = 0;
        dword_8009F434 = 0;
        dword_8009F49C = 0;
        dword_8009F480 = 0;
        return;
    }
    action2 = *(u_char *)&GM_PlayerBody->action2;
    action = *(u_char *)&GM_PlayerBody->action;
    r = &work->weapon_lock[ 0 ];
    p = &dword_8009F434;
    if ( action2 == 0x31 )
    {
        flag = 1;
    }
    else if ( action2 == 0x36 )
    {
        flag = 1;
    }
    else if ( action == 0x38 )
    {
        flag = 1;
    }
    s07b_800CBF00( work, r, 0x14, p, flag );
    s07b_800CBF00( work, &work->weapon_lock[ 1 ], 0x14, &dword_8009F444, action == 0x3A );
    s07b_800CBF00( work, &work->weapon_lock[ 2 ], 0x14, &dword_800BDD28, action2 == 0x32 );
    s07b_800CBF00( work, &work->weapon_lock[ 3 ], 0x14, &dword_8009F474, action2 == 0x51 );
    s07b_800CBF00( work, &work->weapon_lock[ 4 ], 0x14, &dword_8009F49C, amissile_alive_8009F490 );
}
void s07b_800CC138( Work *work, int a1 )
{
    GV_MSG msg;

    msg.address = work->field_840;
    msg.message_len = 2;
    msg.message[ 0 ] = 0x491D;
    msg.message[ 1 ] = a1;
    GV_SendMessage( &msg );
}
void s07b_800CC174( Work *work, int a1 )
{
    int t3;
    u_long *ot;
    POLY_FT4 *pack;
    int last;
    int i;

    t3 = (short)( linkvarbuf[ 2 ] & 0x100 );
    ot = DG_Chanl( 1 )->ot[ GV_Time & 1 ];

    if ( a1 == 0 )
    {
        for ( i = 0; i < 2; i++ )
        {
            if ( t3 == 0 )
            {
                pack = &work->hideo[ i ];
                pack->x0 = pack->x2 = 0xE0;
                pack->x1 = pack->x3 = 0x128;
                pack->y0 = pack->y1 = 8;
                pack->y2 = pack->y3 = 0x28;
            }
        }
        addPrim( ot, &work->white_screen[ GV_Time & 1 ] );
        return;
    }
    if ( a1 == 0x40 )
    {
        for ( i = 0; i < 2; i++ )
        {
            if ( t3 == 0 )
            {
                pack = &work->hideo[ i ];
                pack->x0 = pack->x2 = 0x104;
                pack->x1 = pack->x3 = 0x128;
                pack->y0 = pack->y1 = 8;
                pack->y2 = pack->y3 = 0x18;
            }
        }
    }
    if ( work->picture_count )
    {
        last = 0x7F;
    }
    else
    {
        last = 0xFF;
    }
    if ( a1 == last )
    {
        addPrim( ot, &work->white_screen[ GV_Time & 1 ] );
        return;
    }
    if ( t3 == 0 )
    {
        addPrim( ot, &work->hideo[ GV_Time & 1 ] );
    }
    else if ( a1 >= 0x40 )
    {
        addPrim( ot, &work->hideo_s[ GV_Time & 1 ] );
    }
    else
    {
        addPrim( ot, &work->hideo_b[ GV_Time & 1 ] );
    }
    addPrim( ot, &work->black_screen[ GV_Time & 1 ] );
}
void s07b_800CC468( Work *work )
{
    SVECTOR vec;
    int len;
    int dist;

    if ( !( *(int *)s07b_dword_800E5BB0 & 8 ) )
    {
        GV_SubVec3( &work->control.mov, &GM_PlayerPosition, &vec );
        len = GV_VecLen3( &vec );
        if ( len < 0xDAD )
        {
            dist = 0x1B58;
        }
        else
        {
            dist = ( len / 8 ) * 16;
        }
        if ( dist >= 0x2711 )
        {
            dist = 0x2710;
        }
        work->field_AB4 = GV_NearExp8( work->field_AB4, dist );
        GM_SnakeCamera.track = work->field_AB4;
    }
}

void s07b_800CC50C( Work *work )
{
    /* do nothing */
}

void s07b_800CC514( int a0, int a1 )
{
    GV_MSG msg;

    msg.address = GV_StrCode( s07b_dword_800E4FA8 );
    msg.message_len = 4;
    msg.message[ 0 ] = 0x3238;
    msg.message[ 1 ] = a0;
    msg.message[ 2 ] = 0xFFFF;
    msg.message[ 3 ] = a1;
    GV_SendMessage( &msg );
}
void s07b_800CC578( SVECTOR *from, SVECTOR *to, int len, short *angle1, short *angle2 )
{
    SVECTOR diff;
    SVECTOR out;
    SVECTOR pos;

    to->vy = from->vy;
    GV_SubVec3( from, to, &diff );
    GV_LenVec3( &diff, &out, GV_VecLen3( &diff ), len );
    GV_SubVec3( from, &out, &pos );
    GM_Camera.first_person = 1;
    GM_SnakeCamera.rotate2.vy = GV_VecDir2( &diff );
    GM_SnakeCamera.position = pos;
    if ( angle1 != 0 )
    {
        *angle1 = ( GM_SnakeCamera.rotate2.vy + 0x800 ) & 0xFFF;
    }
    if ( angle2 != 0 )
    {
        *angle2 = GM_SnakeCamera.rotate2.vy;
    }
}
void s07b_800CC67C( Work *work )
{
    if ( work->field_8F0 != 0 && *work->field_8F0 <= 0 )
    {
        printf( s07b_dword_800E4FB4 );
        work->field_8F0 = 0;
    }
}
extern int chair_alive;
extern int pot_alive;
extern int statue_alive;
extern int ox_alive;
extern int picture_alive;
extern int book_alive;

void s07b_800CC6CC( void )
{
    chair_alive = -1;
    statue_alive = -1;
    pot_alive = -1;
    ox_alive = -1;
    picture_alive = -1;
    book_alive = -1;
}
void s07b_800CC704( Work *work )
{
    int frac;
    int diff;

    frac = GV_Time % 128;
    diff = rsin( frac << 5 ) - rsin( ( frac - 1 ) << 5 );
    work->control.step.vy += ( diff * 160 ) / 4096;
}
void s07b_800CC790( Work *work, int a1 )
{
    SVECTOR diff;

    if ( a1 == 0 )
    {
        GV_SubVec3( &work->control.mov, &GM_SnakeCamera.position, &diff );
        if ( GV_VecLen3( &diff ) < GM_SnakeCamera.track + 0x1F4 )
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
        else
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
    }
    else
    {
        GV_SubVec3( (SVECTOR *)GM_PlayerControl, &GM_SnakeCamera.position, &diff );
        if ( GV_VecLen3( &diff ) < GM_SnakeCamera.track + 0x1F4 )
        {
            GM_PlayerBody->objs->flag |= DG_FLAG_INVISIBLE;
        }
        else
        {
            GM_PlayerBody->objs->flag &= ~DG_FLAG_INVISIBLE;
        }
    }
}
void s07b_800CC89C( Work *work, int mode )
{
    GCL_ARGS args;
    long     data;

    args.argc = 1;
    args.argv = &data;
    data = mode;
    GCL_ExecProc( work->field_ACC[ 5 ], &args );
}
void s07b_800CC8D4( Work *work )
{
    if ( work->field_838 != 0 )
    {
        if ( GM_Item == 6 )
        {
            work->body.objs->flag &= ~0x80;
        }
        else
        {
            work->body.objs->flag |= 0x80;
        }
    }
}
extern int dword_8009F470;
extern int dword_8009F480;
extern int amissile_alive_8009F490;
extern int dword_8009F49C;

void s07b_800CC930( void )
{
    if ( dword_8009F470 != 0 )
    {
        dword_8009F480 = 1;
    }
    if ( amissile_alive_8009F490 != 0 )
    {
        dword_8009F49C = 1;
    }
}
void s07b_800CC970( SVECTOR *vec1, SVECTOR *vec2, int scale )
{
    SVECTOR delta;
    SVECTOR dst;

    GV_SubVec3( vec1, vec2, &delta );
    GV_LenVec3( &delta, &dst, GV_VecLen3( &delta ), scale );
    GM_SnakeCamera.position.vx = vec2->vx + dst.vx;
    GM_SnakeCamera.position.vz = vec2->vz + dst.vz;
}
void s07b_800CC9E8( Work *work, int arg )
{
    work->field_84C |= 2;
    work->field_A62 = arg;
    *work->field_7E0 &= 0xFF6B;
}
void s07b_800CCA10( Work *work )
{
    Work *w = work;

    w->field_A62 = 0;
    w->field_84C &= -3;
    w->field_850 &= -0x201;
    *w->field_7E0 |= 0x9C;
    if ( ( w->field_850 & 1 ) == 0 )
    {
        w->body.objs->flag &= ~0x80;
    }
}
void s07b_800CCA80( Work *work )
{
    if ( work->field_A62 != 0 )
    {
        if ( !( work->field_850 & 0x200 ) )
        {
            if ( work->field_A62 & 3 )
            {
                work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
            }
            else
            {
                work->body.objs->flag |= DG_FLAG_INVISIBLE;
            }
        }
        work->field_A62--;
        if ( work->field_A62 == 0 )
        {
            if ( !( work->field_850 & 0x200 ) )
            {
                work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
            }
            s07b_800CCA10( work );
        }
    }
    if ( work->field_A63 != 0 )
    {
        work->field_A63--;
        if ( work->field_A63 == 0 )
        {
            if ( !( work->field_84C & 2 ) )
            {
                *work->field_7E0 |= 0x9C;
            }
        }
        else
        {
            *work->field_7E0 &= ~0x94;
        }
    }
}
void s07b_800CCBB0( CONTROL *ctrl )
{
    ctrl->mov.pad &= 0xFF7B;
    ctrl->radar_param.dis = 0;
    ctrl->evt.mov.vz = 0;
    ctrl->evt.mov.pad = 0;
    *(SVECTOR *)&ctrl->map = DG_ZeroVector;
    *(int *)&ctrl->step = -1;
}
void s07b_800CF304( Work *work, int a1 );
void s07b_800CD25C( Work *work, int a1 );
void s07b_800CD40C( Work *work, int a1 );
void s07b_800CD594( Work *work, int a1 );

void s07b_800CCBFC( Work *work )
{
    TARGET *target;
    PSYOBJ *objs[ 2 ];
    int hit;

    if ( ( work->field_84C & 2 ) || work->field_A63 != 0 ||
         ( *(int *)s07b_dword_800E5BB0 & 8 ) || linkvarbuf[ 0xB ] == 0 )
    {
        s07b_800CCA80( work );
        return;
    }
    target = (TARGET *)work->field_7E0;
    *(u_short *)&target->vital = *(u_short *)&target->vital + *(u_short *)&target->damage;
    if ( !( target->damaged & 4 ) )
    {
        return;
    }
    if ( GM_PlayerStatus & 0x8000000 )
    {
        if ( target->a_mode == 2 )
        {
            hit = 0;
            work->field_850 |= 0x1000;
        }
        else
        {
            hit = 1;
        }
    }
    else
    {
        work->field_AB8++;
        if ( work->field_AB8 == 8 )
        {
            hit = 1;
            work->field_AB8 = 0;
        }
        else
        {
            hit = 0;
        }
    }
    if ( !hit )
    {
        if ( work->field_AE4[ 0 ] != 0 && target->a_mode != 2 )
        {
            objs[ 0 ] = PSYOBJ_FindObject( GV_StrCode( s07b_dword_800E4FC0 ) );
            objs[ 1 ] = PSYOBJ_FindObject( GV_StrCode( s07b_dword_800E4FC8 ) );
            if ( objs[ 0 ] != NULL && objs[ 1 ] != NULL && ( objs[ 0 ]->flag & 0x100 ) != 0 && ( objs[ 1 ]->flag & 0x100 ) != 0 )
            {
                hit = 1;
                work->field_850 |= 0x400;
            }
        }
    }
    if ( work->body.action2 != 0 )
    {
        GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
    }
    if ( hit )
    {
        if ( target->a_mode == 3 )
        {
            GM_SeSet( &work->control, 0x34 );
            *(u_short *)&target->vital = *(u_short *)&target->vital - *(u_short *)&s07b_dword_800C339C;
            if ( !( work->field_850 & 2 ) )
            {
                work->field_85C = s07b_800CD25C;
                work->field_860 = 0;
                work->field_A66 = 0;
                work->field_A64 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                work->field_84C |= 4;
            }
        }
        else if ( target->a_mode == 4 )
        {
            GM_SeSet( &work->control, 0x35 );
            *(u_short *)&target->vital = *(u_short *)&target->vital - *(u_short *)( (char *)&s07b_dword_800C339C + 2 );
            if ( !( work->field_850 & 2 ) )
            {
                work->field_85C = s07b_800CD40C;
                work->field_860 = 0;
                work->field_A66 = 0;
                work->field_A64 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                work->field_84C |= 4;
            }
        }
        else if ( target->a_mode == 1 )
        {
            if ( target->weapon == 5 )
            {
                *(u_short *)&target->vital = *(u_short *)&target->vital - *(u_short *)( (char *)&s07b_dword_800C33A0 + 2 );
            }
            else
            {
                *(u_short *)&target->vital = *(u_short *)&target->vital - *(u_short *)&s07b_dword_800C33A0;
            }
            if ( !( work->field_850 & 2 ) )
            {
                work->field_85C = s07b_800CD25C;
                work->field_860 = 0;
                work->field_A66 = 0;
                work->field_A64 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                work->field_84C |= 4;
            }
        }
        else
        {
            *(u_short *)&target->vital = *(u_short *)&target->vital - *(u_short *)( (char *)&s07b_dword_800C33A0 + 2 );
            if ( !( work->field_850 & 2 ) )
            {
                work->field_85C = s07b_800CD40C;
                work->field_860 = 0;
                work->field_A66 = 0;
                work->field_A64 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                work->field_84C |= 4;
            }
        }
        s07b_800CC9E8( work, 8 );
        s07b_800CBDCC( work, 6 );
        s07b_800CAD54( work, 0x88 );
        s07b_800CCBB0( (CONTROL *)target );
        if ( target->vital <= 0 && linkvarbuf[ 0xB ] != 0 && GM_GameOverTimer == 0 )
        {
            work->field_854 = s07b_800CF304;
            work->field_858 = 0;
            work->field_A66 = 0;
            work->field_A64 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->field_84C &= ~4;
        }
    }
    else
    {
        s07b_800CCA10( work );
        s07b_800CC9E8( work, 0 );
        work->field_85C = s07b_800CD594;
        work->field_860 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_84C |= 4;
        work->field_A68 = *(u_short *)&target->a_mode;
        s07b_800CCBB0( (CONTROL *)target );
    }
}
void s07b_800CED04( Work *work, int a1 );
void s07b_800CDCAC( Work *work, int a1 );
void s07b_800CDAFC( Work *work, int a1 );
void s07b_800CEFF0( Work *work, int a1 );
void s07b_800CB9E8( Work *work, int a1 );

void s07b_800CCFE4( Work *work )
{
    void *next;
    int idx;

    work->field_850 &= ~0x2000;
    switch ( (short)( *(u_short *)&work->field_844 - 2 ) )
    {
    case 0:
        idx = work->field_8EC;
        switch ( idx )
        {
        case 0:
            next = s07b_800CED04;
            goto set;

        case 1:
        case 2:
        case 3:
            work->field_8EC++;
            if ( work->field_8EC == 4 )
            {
                s07b_800CB6B0( work, -0x3E8, -0x5DC, 0xA0 );
                next = s07b_800CDCAC;
                s07b_800CBCE8( work );
                if ( !( work->field_84C & 1 ) )
                {
                    work->field_864 = 1;
                }
                goto set;
            }
            next = s07b_800CEFF0;
            goto set;

        case 5:
        case 6:
            s07b_800CB9E8( work, 0xA0 );
            next = s07b_800CDCAC;
            goto set;

        case 4:
        case 7:
        case 8:
        default:
            if ( work->field_854 == s07b_800CDCAC )
            {
                next = s07b_800CDCAC;
                goto set;
            }
            if ( work->field_8F0 != 0 )
            {
                next = *(void **)( (char *)&s07b_dword_800C33AC + idx * 4 );
                work->field_850 |= 0x2000;
                goto set;
            }
            idx = idx + 1;
            if ( idx == 9 )
            {
                idx = ( work->picture_count < 2 ) ^ 1;
            }
            if ( idx == 5 && work->field_AE4[ 0 ] != 0 )
            {
                idx = 6;
            }
            work->field_8EC = idx;
            if ( idx == 1 )
            {
                next = s07b_800CEFF0;
                goto set;
            }
            next = *(void **)( (char *)&s07b_dword_800C33AC + idx * 4 );
            goto set;
        }
        break;

    case 2:
    case 4:
        next = s07b_800CDAFC;
        goto set;

    case 6:
        next = s07b_800CEFF0;
        goto set;

    case 7:
    default:
        if ( work->field_8F0 != 0 )
        {
            next = work->field_854;
            work->field_850 |= 0x2000;
            goto set;
        }
        idx = 9;
        if ( work->field_8EC == 9 )
        {
            idx = 10;
        }
        work->field_8EC = idx;
        next = *(void **)( (char *)&s07b_dword_800C33AC + idx * 4 );
        goto set;
    }
    return;

set:
    work->field_854 = next;
    work->field_858 = 0;
    work->field_A66 = 0;
    work->field_A64 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    if ( next == s07b_800CEFF0 )
    {
        work->field_850 |= 0x200;
    }
    s07b_800CC9E8( work, 0x20 );
}

const char s07b_dword_800E5018[] = "MANTIS";
const char s07b_dword_800E5020[] = "マンティス";

void s07b_800CD25C( Work *work, int a1 )
{
    int se;

    if ( a1 == 0 )
    {
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        if ( work->field_83C == 10 )
        {
            work->field_A64 = 1;
        }
        s07b_800CBCE8( work );
        se = 0x15;
        work->field_850 &= ~1;
        if ( GV_Time & 1 )
        {
            se = 0x14;
        }
        work->body.action = -1;
        if ( se != -1 )
        {
            GM_ConfigObjectAction( &work->body, se, 0, 4 );
        }
        s07b_800CC9E8( work, 0 );
        work->control.step = DG_ZeroVector;
    }
    if ( work->body.is_end != 0 )
    {
        s07b_800CCFE4( work );
        work->field_84C &= ~4;
        if ( ( GM_PlayerStatus & 0x8000000 ) || ( work->field_850 & 0x400 ) )
        {
            if ( GV_RandS( 0x40 ) > 0 )
            {
                if ( work->field_844 == 2 )
                {
                    if ( ((TARGET *)work->field_7E0)->vital <= *(u_short *)( (char *)&s07b_dword_800C3390 + 2 ) )
                    {
                        return;
                    }
                }
                if ( work->field_844 == 4 )
                {
                    if ( ((TARGET *)work->field_7E0)->vital <= *(u_short *)( (char *)&s07b_dword_800C3390 + 4 ) )
                    {
                        return;
                    }
                }
                se = 0x87;
                if ( GV_Time & 1 )
                {
                    se = 0x86;
                }
                s07b_800CAD54( work, se );
            }
        }
    }
}
void s07b_800CCFE4( Work *work );

void s07b_800CD40C( Work *work, int a1 )
{
    int se;

    if ( a1 == 0 )
    {
        if ( work->field_83C == 10 )
        {
            work->field_A64 = 1;
        }
        s07b_800CBCE8( work );
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        work->field_850 &= ~1;
        if ( work->body.action != 0x18 )
        {
            GM_ConfigObjectAction( &work->body, 0x18, 0, 4 );
        }
        s07b_800CC9E8( work, 0 );
        work->control.step = DG_ZeroVector;
    }
    if ( work->body.is_end != 0 )
    {
        s07b_800CCFE4( work );
        work->field_84C &= ~4;
        if ( GM_PlayerStatus & 0x8000000 )
        {
            if ( GV_RandS( 0x40 ) >= -0xF )
            {
                if ( work->field_844 == 2 )
                {
                    if ( ((TARGET *)work->field_7E0)->vital <= *(u_short *)( (char *)&s07b_dword_800C3390 + 2 ) )
                    {
                        return;
                    }
                }
                if ( work->field_844 == 4 )
                {
                    if ( ((TARGET *)work->field_7E0)->vital <= *(u_short *)( (char *)&s07b_dword_800C3390 + 4 ) )
                    {
                        return;
                    }
                }
                se = 0x87;
                if ( GV_Time & 1 )
                {
                    se = 0x86;
                }
                s07b_800CAD54( work, se );
            }
        }
    }
}
void *NewBullet( MATRIX *world, int side, int color, int type );

void s07b_800CD594( Work *work, int a1 )
{
    SVECTOR pos;
    MATRIX mat;
    int parity;
    int mode;
    int action;
    int color;
    int type;

    if ( a1 == 0 )
    {
        work->field_8A0 = 0;
        GM_SeSetMode( &work->control, 0xC7, 1 );
        if ( !( work->field_850 & 0x1000 ) )
        {
            if ( work->field_AB8 == 1 )
            {
                s07b_800CAD54( work, 0x84 );
            }
            else if ( work->field_AB8 == 3 )
            {
                s07b_800CAD54( work, 0x84 );
            }
            else if ( work->field_AB8 == 5 )
            {
                s07b_800CAD54( work, 0x85 );
            }
        }
        parity = GV_Time ^ 1;
        parity &= 1;
        work->field_A64 = parity;
        work->field_850 &= ~0x1000;
        s07b_800CB224( work );
        work->control.rot = work->control.turn;
        mode = work->field_A68;
        if ( mode == 1 )
        {
            s07b_800CBE34( work, &mat );
            color = 0;
            type = 0;
            switch ( linkvarbuf[ 14 ] )
            {
            case 0:
                break;

            case 1:
                if ( GM_Magazine == GM_MagazineMax || GM_Magazine < 3 )
                {
                    color = 2;
                }
                else
                {
                    type = 1;
                }
                break;

            case 9:
                type = 2;
                break;
            }
            NewBullet( &mat, 1, color, type );
        }
        work->field_A68 = 0;
        work->field_A6C = work->field_870;
        work->field_A6C.pad = work->field_86E;
        pos.vz = 0;
        pos.vy = 0;
        pos.vx = parity ? 0x578 : -0x578;
        action = 0xD;
        if ( parity )
        {
            action = 0xA;
        }
        DG_SetPos2( &work->control.mov, &work->control.rot );
        DG_PutVector( &pos, &work->field_870, 1 );
        work->field_86E = 0xE0;
        if ( work->body.action != action )
        {
            GM_ConfigObjectAction( &work->body, action, 0, 4 );
        }
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        work->field_850 &= ~1;
        if ( work->field_83C == 10 )
        {
            work->field_A66 = 1;
        }
        s07b_800CBCE8( work );
    }
    s07b_800CB8CC( work );
    if ( work->field_868 != 0 )
    {
        work->field_870 = work->field_A6C;
        work->field_86E = work->field_A6C.pad;
        s07b_800CCFE4( work );
        work->field_84C &= ~4;
        s07b_800CCA10( work );
        s07b_800CC9E8( work, 8 );
        work->field_850 |= 0x200;
    }
}
void s07b_800CD86C( Work *work )
{
    int max;
    int vital;
    int diff;

    if ( work->field_850 & 0x20 )
    {
        vital = ((TARGET *)work->field_7E0)->vital;
        if ( vital < 0 )
        {
            vital = 0;
        }
        max = work->field_900;
        if ( max < vital )
        {
            max = vital;
        }
        if ( *(u_short *)&s07b_dword_800C3390 >= 0x401 )
        {
            work->lifebar.right[ 0 ] = 0x3C00 / *(u_short *)&s07b_dword_800C3390 + 0x10;
            work->lifebar.right[ 1 ] = 0x1C000 / *(u_short *)&s07b_dword_800C3390 + 0x3F;
            work->lifebar.right[ 2 ] = -0x8000 / *(u_short *)&s07b_dword_800C3390 - 0x40;
        }
        MENU_DrawBar2( 0x1C, max, vital, *(u_short *)&s07b_dword_800C3390, &work->lifebar );
        diff = max - vital;
        if ( diff > 0 )
        {
            if ( diff >= 0x40 )
            {
                work->field_900 -= 0x40;
            }
            else
            {
                work->field_900 -= diff;
            }
        }
    }
}

int s07b_800CDA04( Work *work )
{
    MENU_BAR_CONF *lifebar;

    work->field_900 = *(short *)&work->field_7E0[ 0x13 ];
    *(Name7 *)s07b_dword_800E5BC8 = *(Name7 *)s07b_dword_800E5018;
    work->lifebar.name = s07b_dword_800E5BC8;

    lifebar = &work->lifebar;
    lifebar->left[ 0 ] = 0x10;
    lifebar->left[ 1 ] = 0x6F;
    lifebar->left[ 2 ] = 0x9F;
    lifebar->right[ 0 ] = 0x1F;
    lifebar->right[ 1 ] = 0xDF;
    lifebar->right[ 2 ] = 0x7F;
    return 0;
}

void s07b_800CDA90( Work *work )
{
    int action;
    int mask;

    work->field_8A0 = 0;
    if ( work->body.action != 1 )
    {
        GM_ConfigObjectAction( &work->body, 1, 0, 4 );
    }
    action = 0x13;
    mask = 0x3FE;
    if ( work->body.action2 != action )
    {
        GM_ConfigObjectOverride( &work->body, action, 0, 4, mask );
    }
}
void s07b_800CBC20( Work *work );
void s07b_800CDBA4( Work *work, int a1 );

void s07b_800CDAFC( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        s07b_800CDA90( work );
        work->field_850 &= ~1;
    }
    s07b_800CBC20( work );
    if ( !( *(int *)s07b_dword_800E5BB0 & 4 ) )
    {
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_854 = s07b_800CDBA4;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800CB9E8( Work *work, int a1 );
void s07b_800CEBAC( Work *work, int a1 );

void s07b_800CDBA4( Work *work, int a1 )
{
    void *cb;

    if ( a1 == 0 )
    {
        work->field_8A0 = 0;
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        work->field_850 &= ~1;
    }
    s07b_800CBC20( work );
    if ( *(int *)s07b_dword_800E5BB0 & 4 )
    {
        switch ( work->field_844 )
        {
        case 0:
            cb = s07b_800CDAFC;
            break;
        case 4:
        case 6:
            work->field_8EC = 1;
            cb = s07b_800CEBAC;
            break;
        default:
            s07b_800CB9E8( work, 0xA0 );
            cb = s07b_800CDCAC;
            break;
        }
        work->field_854 = cb;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800CBB38( Work *work );

void s07b_800CDCAC( Work *work, int a1 )
{
    int action;

    if ( a1 == 0 )
    {
        work->field_8A0 = 0;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_86C = s07b_800CBAA4( work );
        switch ( work->field_86C )
        {
        case 1:
            action = 2;
            break;

        case 2:
            action = 0xB;
            break;

        case 3:
            action = 5;
            break;

        case 4:
            action = 8;
            break;

        default:
            action = 0xB;
            break;
        }
        if ( work->body.action != action )
        {
            GM_ConfigObjectAction( &work->body, action, 0, 4 );
        }
        work->field_A64 = 0;
        if ( !( work->field_850 & 1 ) )
        {
            GM_SeSetMode( &work->control, 0xC8, 1 );
        }
    }
    if ( a1 >= 0x19 )
    {
        work->field_86E += 4;
    }
    if ( work->field_844 == 8 )
    {
        work->body.objs->flag |= DG_FLAG_INVISIBLE;
    }
    switch ( work->field_A64 )
    {
    case 0:
        if ( work->body.is_end != 0 )
        {
            action = work->body.action + 2;
            if ( work->body.action != action )
            {
                GM_ConfigObjectAction( &work->body, action, 0, 4 );
            }
            work->field_A64 = 1;
        }
        break;

    case 1:
        s07b_800CB770( work );
        if ( work->field_868 != 0 || work->field_858 >= 0xB4 )
        {
            action = work->body.action - 1;
            if ( work->body.action != action )
            {
                GM_ConfigObjectAction( &work->body, action, 0, 4 );
            }
            work->field_A64 = 2;
        }

    case 2:
        if ( work->body.is_end != 0 )
        {
            s07b_800CBB38( work );
        }
        break;
    }
    if ( work->field_850 & 4 )
    {
        work->control.step.vy += 2;
    }
    else
    {
        work->control.step.vy += 0x22;
    }
    if ( work->field_844 == 3 )
    {
        GM_SnakeCamera.position = work->control.mov;
    }
    s07b_800CC8D4( work );
}
extern int chair_alive;
void s07b_800CE134( Work *work, int a1 );
void s07b_800CE2A8( Work *work, int a1 );

void s07b_800CDF40( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->field_8F0 == 0 && !( work->field_850 & 0x2000 ) )
        {
            work->field_A68 = 0;
            s07b_800CAD54( work, 0x81 );
            NewPsychoChair();
            work->field_8F0 = &chair_alive;
        }
        s07b_800CDA90( work );
        s07b_800CC89C( work, 4 );
        work->field_850 &= ~1;
    }
    s07b_800CB224( work );
    switch ( work->field_A68 )
    {
    case 0:
        if ( chair_alive == 2 )
        {
            s07b_800CB6B0( work, -0x3E8, 0x7D0, 0x20 );
            work->field_A68++;
        }
        break;

    case 1:
        s07b_800CB8CC( work );
        if ( work->field_868 != 0 )
        {
            s07b_800CB6B0( work, -0x3E8, -0x5DC, 0x20 );
            work->field_A68++;
        }
        break;

    case 2:
        s07b_800CB8CC( work );
        if ( work->field_868 != 0 )
        {
            s07b_800CB6B0( work, -0x3E8, 0x7D0, 0x20 );
            work->field_A68 = 1;
        }
        break;
    }
    if ( work->field_8F0 == 0 )
    {
        work->field_850 &= ~0x2000;
        work->field_A68 = 0;
        if ( work->field_AE4[ 0 ] == 0 )
        {
            work->field_8EC = 5;
            work->field_854 = s07b_800CE134;
        }
        else
        {
            work->field_8EC = 6;
            work->field_854 = s07b_800CE2A8;
        }
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    if ( chair_alive != 2 )
    {
        work->control.step = DG_ZeroVector;
    }
}
void s07b_800CE2A8( Work *work, int a1 );
void *NewPsychoStatue( void );
extern int statue_alive;

void s07b_800CE134( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->field_8F0 == 0 && !( work->field_850 & 0x2000 ) )
        {
            s07b_800CAD54( work, 0x81 );
            NewPsychoStatue();
            work->field_8F0 = &statue_alive;
            s07b_800CB6B0( work, -0x3E8, -0x5DC, 0x60 );
        }
        s07b_800CC89C( work, 4 );
        work->field_868 = 0;
        s07b_800CDA90( work );
        work->field_850 &= ~1;
    }
    if ( work->field_A64 == 0 && work->field_868 == 0 )
    {
        s07b_800CB8CC( work );
        if ( work->field_868 != 0 )
        {
            if ( work->body.action2 != 0 )
            {
                GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
            }
            if ( work->body.action != 0x12 )
            {
                GM_ConfigObjectAction( &work->body, 0x12, 0, 4 );
            }
            work->field_A64 = 1;
        }
    }
    s07b_800CB224( work );
    if ( work->field_8F0 == 0 )
    {
        work->field_8EC = 6;
        work->field_854 = s07b_800CE2A8;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_8F0 = 0;
        work->field_850 &= ~0x2000;
    }
}
void s07b_800CE43C( Work *work, int a1 );
void *NewPsychoPot( void );
extern int pot_alive;

void s07b_800CE2A8( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->field_8F0 == 0 && !( work->field_850 & 0x2000 ) )
        {
            s07b_800CAD54( work, 0x81 );
            NewPsychoPot();
            work->field_8F0 = &pot_alive;
            s07b_800CB6B0( work, -0x3E8, -0x5DC, 0x60 );
        }
        work->field_868 = 0;
        s07b_800CDA90( work );
        s07b_800CC89C( work, 4 );
        work->field_850 &= ~1;
    }
    s07b_800CB224( work );
    if ( work->field_A64 == 0 && work->field_868 == 0 )
    {
        s07b_800CB8CC( work );
        if ( work->field_868 != 0 )
        {
            if ( work->body.action2 != 0 )
            {
                GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
            }
            if ( work->body.action != 0x12 )
            {
                GM_ConfigObjectAction( &work->body, 0x12, 0, 4 );
            }
            work->field_A64 = 1;
        }
    }
    if ( work->field_8F0 == 0 )
    {
        work->field_8EC = 7;
        work->field_850 &= ~0x2000;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_854 = s07b_800CE43C;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_8F0 = 0;
    }
}
void *NewPsychoOx( void );
extern int ox_alive;

void s07b_800CE43C( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->field_8F0 == 0 && !( work->field_850 & 0x2000 ) )
        {
            s07b_800CAD54( work, 0x81 );
            NewPsychoOx();
            work->field_8F0 = &ox_alive;
        }
        work->field_868 = 0;
        s07b_800CB6B0( work, 0, 0x1F4, 0x60 );
        s07b_800CDA90( work );
        work->control.turn.vy = 0;
        s07b_800CC89C( work, 4 );
        work->field_850 &= ~1;
    }
    s07b_800CB224( work );
    if ( work->field_A64 == 0 && work->field_868 == 0 )
    {
        s07b_800CB770( work );
        if ( work->field_868 != 0 )
        {
            work->field_8A0 = 1;
            if ( work->body.action2 != 0 )
            {
                GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
            }
            if ( work->body.action != 0x12 )
            {
                GM_ConfigObjectAction( &work->body, 0x12, 0, 4 );
            }
            work->field_A64 = 1;
        }
    }
    if ( work->field_8F0 == 0 )
    {
        int dir;

        work->field_8EC = 8;
        work->field_850 &= ~0x2000;
        work->field_8F0 = 0;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_A6A = GV_RandU( 0x40 ) % 3;
        if ( work->field_A6A == 0 )
        {
            dir = -0x1388;
        }
        else
        {
            if ( work->field_A6A == 1 )
            {
                dir = -0x1F4;
            }
            else
            {
                dir = 0xFA0;
            }
        }
        s07b_800CB6B0( work, dir, -0x4E2, 0xA0 );
        work->field_854 = s07b_800CDCAC;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_8F0 = 0;
    }
}
void s07b_800CED04( Work *work, int a1 );
void s07b_800CEFF0( Work *work, int a1 );
void *NewPsychoPicture( int side );
void *NewPsychoBook( int side );
extern int picture_alive;
extern int book_alive;

void s07b_800CE660( Work *work, int a1 )
{
    int dir;

    if ( a1 == 0 )
    {
        if ( work->field_8F0 == 0 && book_alive <= 0 && !( work->field_850 & 0x2000 ) )
        {
            s07b_800CAD54( work, 0x81 );
            NewPsychoPicture( work->field_A6A );
            NewPsychoBook( work->field_A6A );
            work->field_8F0 = &picture_alive;
        }
        work->field_868 = 0;
        if ( work->field_A6A == 0 )
        {
            dir = -0x1388;
        }
        else if ( work->field_A6A == 1 )
        {
            dir = -0x1F4;
        }
        else
        {
            dir = 0xFA0;
        }
        s07b_800CB6B0( work, dir, -0x4E2, 0x60 );
        s07b_800CDA90( work );
        work->control.turn.vy = 0;
        s07b_800CC89C( work, 4 );
        work->field_850 &= ~1;
    }
    s07b_800CB224( work );
    if ( work->field_A64 == 0 && work->field_868 == 0 )
    {
        s07b_800CB8CC( work );
        if ( work->field_868 != 0 )
        {
            work->field_8A0 = 1;
            if ( work->body.action2 != 0 )
            {
                GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
            }
            if ( work->body.action != 0x12 )
            {
                GM_ConfigObjectAction( &work->body, 0x12, 0, 4 );
            }
            work->field_A64 = 1;
        }
    }
    if ( work->field_8F0 == 0 )
    {
        work->field_850 &= ~0x2000;
        work->field_A6A = 0;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_8F0 = 0;
        if ( work->picture_count < 2 )
        {
            work->field_8EC = 0;
            work->field_854 = s07b_800CED04;
        }
        else
        {
            work->field_8EC = 1;
            work->field_854 = s07b_800CEFF0;
        }
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800CEA18( Work *work, int a1 );

void s07b_800CE85C( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->field_8F0 == 0 && !( work->field_850 & 0x2000 ) )
        {
            s07b_800CAD54( work, 0x81 );
            NewPsychoPot();
            if ( work->field_AE4[ 0 ] == 0 )
            {
                NewPsychoStatue();
            }
            NewPsychoOx();
            work->field_8F0 = &pot_alive;
        }
        work->field_868 = 0;
        work->field_850 &= ~1;
        s07b_800CB6B0( work, -0x1F4, -0x4E2, 0x60 );
        s07b_800CDA90( work );
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    }
    s07b_800CB224( work );
    if ( work->field_A64 == 0 && work->field_868 == 0 )
    {
        s07b_800CB8CC( work );
        if ( work->field_868 != 0 )
        {
            if ( work->body.action2 != 0 )
            {
                GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
            }
            if ( work->body.action != 0x12 )
            {
                GM_ConfigObjectAction( &work->body, 0x12, 0, 4 );
            }
            work->field_A64 = 1;
        }
    }
    if ( work->field_8F0 == 0 )
    {
        work->field_8EC = 10;
        work->field_850 &= ~0x2000;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_854 = s07b_800CEA18;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void *NewPsychoChair( void );
extern int chair_alive;

void s07b_800CEA18( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->field_8F0 == 0 && !( work->field_850 & 0x2000 ) )
        {
            s07b_800CAD54( work, 0x81 );
            NewPsychoChair();
            NewPsychoPicture( 1 );
            NewPsychoBook( 1 );
            work->field_8F0 = &chair_alive;
        }
        work->field_868 = 0;
        work->field_850 &= ~1;
        s07b_800CB6B0( work, -0x1F4, -0x4E2, 0x60 );
        s07b_800CDA90( work );
    }
    s07b_800CB224( work );
    if ( work->field_A64 == 0 && work->field_868 == 0 )
    {
        s07b_800CB8CC( work );
        if ( work->field_868 != 0 )
        {
            if ( work->body.action2 != 0 )
            {
                GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
            }
            if ( work->body.action != 0x12 )
            {
                GM_ConfigObjectAction( &work->body, 0x12, 0, 4 );
            }
            work->field_A64 = 1;
        }
    }
    if ( work->field_8F0 == 0 )
    {
        work->field_8EC = 9;
        work->field_850 &= ~0x2000;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_854 = s07b_800CE85C;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800CEFF0( Work *work, int a1 );
void *NewPsychoSonic( MATRIX *world, int dir, int speed, int vital );

void s07b_800CEBAC( Work *work, int a1 )
{
    void *cb;
    u_short *p;

    if ( a1 == 0 )
    {
        if ( work->body.action != 0xF )
        {
            GM_ConfigObjectAction( &work->body, 0xF, 0, 4 );
        }
        s07b_800CB224( work );
        p = (u_short *)&s07b_dword_800C339C;
        NewPsychoSonic( (MATRIX *)( (char *)work->body.objs + 0x1B8 ), work->control.turn.vy,
                        p[ 5 ], p[ 4 ] );
        s07b_800CC89C( work, 3 );
        work->field_850 &= ~1;
    }
    if ( a1 == 0x17 )
    {
        s07b_800CAD54( work, 0x82 );
    }
    if ( work->body.is_end != 0 )
    {
        work->field_8EC++;
        switch ( work->field_844 )
        {
        case 2:
            if ( ( work->field_8EC & 0xFFFF ) == 4 )
            {
                s07b_800CB6B0( work, -0x3E8, -0x5DC, 0xA0 );
                cb = s07b_800CDCAC;
            }
            else
            {
                cb = s07b_800CEFF0;
            }
            break;

        case 4:
            cb = s07b_800CDAFC;
            break;

        case 6:
            cb = s07b_800CDAFC;
            break;

        case 8:
            cb = s07b_800CEFF0;
            break;

        default:
            return;
        }
        work->field_854 = cb;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800CC174( Work *work, int a1 );

void s07b_800CED04( Work *work, int a1 )
{
    int mode;
    int count;

    if ( a1 == 0 )
    {
        mode = ( GV_Time & 1 ) ? 0x10 : 0x11;
        if ( work->body.action != mode )
        {
            GM_ConfigObjectAction( &work->body, mode, 0, 4 );
        }
        work->field_850 &= ~1;
        s07b_800CCA10( work );
        s07b_800CC9E8( work, 0 );
        s07b_800CAD54( work, 0x8D );
        GM_GameStatus |= 0x82000;
    }
    s07b_800CB224( work );
    switch ( work->field_A64 )
    {
    case 0:
        if ( work->body.is_end != 0 )
        {
            if ( work->body.action != 1 )
            {
                GM_ConfigObjectAction( &work->body, 1, 0, 4 );
            }
            s07b_800CB9E8( work, 0xA0 );
            work->field_A60 = 1;
            work->field_A64 = 1;
            GM_AlertMode = 10;
            work->control.mov.vx = work->field_870.vx;
            work->control.mov.vz = work->field_870.vz;
            GM_GameStatus |= 0x100A2000;
            GV_PauseLevel |= 4;
            GM_SetSound( 0x1FFFF06, 0 );
            work->field_850 |= 0x80;
            if ( work->field_834 != 0 )
            {
                GV_DestroyOtherActor( work->field_834 );
            }
            work->field_834 = 0;
            GM_GameStatus &= ~0x20000000;
        }
        break;

    case 1:
        GM_PlayerStatus |= 0x4000000;
        s07b_800CC174( work, work->field_A66 );
        count = ( work->picture_count == 0 ) ? 0x100 : 0x80;
        if ( work->field_A66 == 0 )
        {
            s07b_800CC6CC();
        }
        work->field_A66++;
        if ( work->field_A66 == count )
        {
            s07b_800CCA10( work );
            GM_AlertMode = 0;
            work->field_A60 = 0;
            work->field_A5C = 6;
            work->field_8EC = 1;
            work->picture_count++;
            s07b_800CBD4C( work );
            work->field_850 |= 1;
            GM_GameStatus &= ~0x100A2000;
            GV_PauseLevel &= ~4;
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
            work->field_854 = s07b_800CF130;
            work->field_858 = 0;
            work->field_A66 = 0;
            work->field_A64 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_SetSound( 0x1FFFF03, 0 );
            work->field_850 &= ~0x80;
            GM_PlayerStatus &= ~0x4000000;
        }
        break;
    }
}
void s07b_800CEFF0( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        s07b_800CBD4C( work );
        work->field_850 |= 1;
        s07b_800CC9E8( work, 0 );
        s07b_800CC89C( work, 3 );
    }
    if ( GV_Time & 1 )
    {
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    }
    else
    {
        work->body.objs->flag |= DG_FLAG_INVISIBLE;
    }
    if ( a1 == 0x10 )
    {
        GM_SeSetMode( &work->control, 0xB3, 1 );
        work->body.objs->flag |= DG_FLAG_INVISIBLE;
        s07b_800CB9E8( work, 0xA0 );
        work->field_854 = s07b_800CDCAC;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_850 |= 0x200;
        s07b_800CC9E8( work, 0x18 );
        *(int *)( (char *)work->field_82C + 8 ) = 0;
    }
}
void s07b_800CC89C( Work *work, int a1 );
void s07b_800CC8D4( Work *work );
void s07b_800CB224( Work *work );
void s07b_800CF200( Work *work, int a1 );

void s07b_800CF130( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        *(int *)( (char *)work->field_82C + 8 ) = 1;
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        work->field_850 |= 1;
        if ( work->field_844 == 2 )
        {
            s07b_800CAD54( work, 0x80 );
        }
        s07b_800CC89C( work, 3 );
    }
    s07b_800CC8D4( work );
    s07b_800CB224( work );
    if ( a1 == *(u_short *)&s07b_dword_800C33A8 )
    {
        work->field_854 = s07b_800CF200;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800CEBAC( Work *work, int a1 );

void s07b_800CF200( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        s07b_800CC89C( work, 3 );
    }
    if ( GV_Time & 1 )
    {
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    }
    else
    {
        work->body.objs->flag |= DG_FLAG_INVISIBLE;
    }
    if ( a1 == 0x10 )
    {
        work->field_850 &= ~1;
        s07b_800CBCE8( work );
        if ( !( work->field_84C & 1 ) )
        {
            work->field_864 = 1;
        }
        work->field_854 = s07b_800CEBAC;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800CF304( Work *work, int a1 )
{
    SVECTOR diff;
    SVECTOR out;
    SVECTOR mov;
    SVECTOR player;

    if ( a1 == 0 )
    {
        s07b_800CC6CC();
        GM_SetSound( 0x1FFFF06, 0 );
        dword_800BDD28 = 0;
        dword_8009F444 = 0;
        dword_8009F434 = 0;
        dword_8009F49C = 0;
        dword_8009F480 = 0;
        work->field_84C |= 0x10;
        GM_GameStatus |= 0x100A0000;
        GM_PlayerStatus |= 0x4000000;
        work->field_850 &= ~8;
        s07b_800CC9E8( work, 0 );
        s07b_800CBCE8( work );
        s07b_800CB068( 0 );
        s07b_800CB0B4( work, 0 );
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        if ( work->body.action != 0x16 )
        {
            GM_ConfigObjectAction( &work->body, 0x16, 0, 4 );
        }
        s07b_800CAD54( work, 0x89 );
        mov = work->control.mov;
        mov.vy = 0x5DC;
        player = GM_PlayerPosition;
        player.vy = 0x5DC;
        GV_SubVec3( &mov, &player, &diff );
        GV_LenVec3( &diff, &out, GV_VecLen3( &diff ), 0x5DC );
        GV_SubVec3( &mov, &out, &work->field_A6C );
        work->control.step = DG_ZeroVector;
    }
    if ( work->body.height < 0x3E8 )
    {
        work->field_8A0 = 1;
    }
    if ( work->body.height < 0x1F4 )
    {
        work->field_8A0 = 2;
    }
    if ( a1 == 0x21 || a1 == 0x2B || a1 == 0x37 )
    {
        GM_SeSetMode( &work->control, 0x33, 1 );
    }
    GM_Camera.first_person = 1;
    GM_SnakeCamera.position = work->field_A6C;
    GV_SubVec3( &work->control.mov, &GM_PlayerPosition, &diff );
    GM_PlayerControl->turn.vy = GV_VecDir2( &diff );
    GM_PlayerBody->objs->flag |= DG_FLAG_INVISIBLE;
    if ( work->field_A64 == 0 )
    {
        if ( work->body.is_end != 0 )
        {
            if ( work->body.action != 0x17 )
            {
                GM_ConfigObjectAction( &work->body, 0x17, 0, 4 );
            }
            work->field_A64++;
        }
    }
    else
    {
        if ( work->field_A64 == 0x20 )
        {
            NewFadeInOut( 0, 0x30 );
        }
        work->field_A64++;
        if ( work->field_A64 == 0x60 )
        {
            work->field_846 = -1;
            work->field_850 |= 0x10;
            s07b_800CC138( work, -1 );
            GM_PlayerStatus &= ~0x4000000;
        }
    }
}

void s07b_800CF684( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        work->field_8A0 = 0;
    }
}

void s07b_800CF6F0( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        GM_GameStatus |= STATE_PADRELEASE;
    }
    if ( a1 == 0x30 && GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0 )
    {
        work->field_84C &= ~0x10;
        s07b_800CC138( work, -1 );
    }
}
extern unsigned short GM_ItemTypes[];
extern unsigned short GM_WeaponTypes[];

void s07b_800CF768( Work *work, int a1 )
{
    SVECTOR diff;

    if ( a1 == 0 )
    {
        if ( GM_ItemTypes[ GM_Item + 1 ] & 2 )
        {
            GM_Item = -1;
        }
        if ( GM_WeaponTypes[ GM_CurrentWeaponId + 1 ] & 0x200 )
        {
            GM_CurrentWeaponId = -1;
        }
        s07b_800CC930();
        work->field_8A0 = 0;
        OpenCinemaScreen( 1, 0x7530 );
        GM_GameStatus |= 0x104A2000;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        GM_VoxQueue( work->field_ABC[ 3 ] );
        s07b_800CBCE8( work );
        s07b_800CB068( 0 );
        s07b_800CB0B4( work, 0 );
        work->field_850 &= ~1;
        s07b_800CB224( work );
        s07b_800CC9E8( work, 0 );
        work->field_868 = 0;
    }
    work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    if ( !( GM_PlayerStatus & 0x200 ) )
    {
        GV_SubVec3( &work->control.mov, &GM_PlayerPosition, &diff );
        GM_PlayerControl->turn.vy = GV_VecDir2( &diff );
    }
    switch ( work->field_A64 )
    {
    case 0:
        GM_SnakeCamera.position = work->control.mov;
        GM_SnakeCamera.track = 0xC80;
        if ( GM_VoxEnd() )
        {
            work->field_A64++;
        }
        break;

    case 1:
        s07b_800CBC20( work );
        work->field_854 = s07b_800CDCAC;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        break;
    }
}
void s07b_800CF9A0( Work *work, int a1 )
{
    SVECTOR mov;
    SVECTOR pos;
    int     action;

    if ( a1 == 0 )
    {
        GM_SeSetMode( &work->control, 0x81, 1 );
        action = work->body.action;
        if ( action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        action = 0x13;
        if ( work->body.action2 != action )
        {
            GM_ConfigObjectOverride( &work->body, action, 0, 4, 0x3FE );
        }
        s07b_800CC138( work, 7 );
    }

    switch ( work->field_A64 )
    {
    case 0:
        GM_PlayerBody->objs->flag |= DG_FLAG_INVISIBLE;
        GM_PlayerStatus |= PLAYER_NOT_SIGHT;
        mov = work->control.mov;
        pos.vx = GM_PlayerBody->objs->objs[ 6 ].world.t[ 0 ];
        pos.vy = GM_PlayerBody->objs->objs[ 6 ].world.t[ 1 ];
        pos.vz = GM_PlayerBody->objs->objs[ 6 ].world.t[ 2 ];
        s07b_800CC578( &mov, &pos, 0xFA0, &work->control.turn.vy, &GM_PlayerControl->turn.vy );
        if ( ++work->field_A66 == 0x78 )
        {
            CloseCinemaScreen();
            GM_Camera.first_person = 0;
            GM_GameStatus &= ~0x104A2000;
            if ( work->body.action2 )
            {
                GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
            }
            work->field_A64++;
            work->field_A66 = 0;
        }
        break;

    case 1:
        if ( ++work->field_A66 == 6 )
        {
            GM_PlayerStatus &= ~PLAYER_NOT_SIGHT;
            GM_PlayerBody->objs->flag &= ~DG_FLAG_INVISIBLE;
            GM_GameStatus &= ~0x104A2000;
            GM_GameStatus |= 0x400000;
            s07b_800CCA10( work );
            work->field_846 = 4;
            work->field_850 |= 0x10;
            work->field_84C &= ~0x10;
        }
        break;
    }
}
void sna_act_helper2_helper2_80033054( int name, SVECTOR *vec );
void ReadRotMatrix( MATRIX *mat );
int  GM_VoxQueue( int code );
int  GM_VoxCodeEnd( int code );
void OpenCinemaScreen( int type, int time );
void CloseCinemaScreen( void );
int  GM_StreamStatus( void );
void s07b_800CB068( int a0 );
void s07b_800CB0B4( Work *work, int mode );
void s07b_800CB264( Work *work );
void s07b_800CC138( Work *work, int a1 );
void s07b_800CC514( int a0, int a1 );
void s07b_800CC578( SVECTOR *from, SVECTOR *to, int len, short *angle1, short *angle2 );
void s07b_800CC790( Work *work, int a1 );
void s07b_800CC930( void );
void s07b_800CC970( SVECTOR *vec1, SVECTOR *vec2, int scale );
void s07b_800CC9E8( Work *work, int arg );
void s07b_800CCA10( Work *work );

static inline int s07b_dist_xz( SVECTOR *a, SVECTOR *b )
{
    SVECTOR bdiff;
    SVECTOR bvec;
    SVECTOR bvec2;

    bvec = *a;
    bvec.vy = 0;
    bvec2 = *b;
    bvec2.vy = 0;
    GV_SubVec3( &bvec, &bvec2, &bdiff );
    return GV_VecLen3( &bdiff );
}

void s07b_800CFBF8( Work *work, int a1 )
{
    MATRIX   mat;
    SVECTOR  vec;
    SVECTOR  diff;
    SVECTOR  vec2;
    int      type;
    int      type2;
    SVECTOR *dst;
    int      i;

    if ( a1 == 0 )
    {
        if ( GM_ItemTypes[ GM_CurrentItemId + 1 ] & 0x2 )
        {
            GM_CurrentItemId = -1;
        }
        if ( GM_WeaponTypes[ GM_CurrentWeaponId + 1 ] & 0x200 )
        {
            GM_CurrentWeaponId = -1;
        }
        GM_GameStatus |= 0x104A2000;
        GM_PlayerStatus |= 0x4000000;
        s07b_800CCA10( work );
        s07b_800CC9E8( work, 0 );
        if ( work->body.action2 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        work->control.step = DG_ZeroVector;
        s07b_800CB068( 0 );
        s07b_800CB0B4( work, 0 );
        OpenCinemaScreen( 1, 0x7530 );
        s07b_800CC930();
        if ( s07b_dist_xz( &GM_PlayerPosition, (SVECTOR *)&s07b_dword_800E5BB8 ) < 0x9C5 )
        {
            type = 0;
            if ( ( (SVECTOR *)&s07b_dword_800E5BB8 )->vx < -0x157C )
            {
                type = 1;
            }
            else if ( ( (SVECTOR *)&s07b_dword_800E5BB8 )->vx >= 0xFA1 )
            {
                type = 2;
            }
            else if ( ( (SVECTOR *)&s07b_dword_800E5BB8 )->vz < -0xCB2 )
            {
                type = 3;
            }
            else if ( ( (SVECTOR *)&s07b_dword_800E5BB8 )->vz >= 0xCB3 )
            {
                type = 4;
            }
            dst = &GM_PlayerPosition;
            type2 = 0;
            if ( dst->vx < -0x157C )
            {
                type2 = 1;
            }
            else if ( dst->vx >= 0xFA1 )
            {
                type2 = 2;
            }
            else if ( dst->vz < -0xCB2 )
            {
                type2 = 3;
            }
            else if ( dst->vz >= 0xCB3 )
            {
                type2 = 4;
            }
            if ( type == type2 && type != 0 )
            {
                work->field_850 |= 0x800;
            }
        }
    }
    if ( a1 < 0x40 )
    {
        return;
    }
    if ( a1 == 0x40 )
    {
        s07b_800CC514( 0, 2 );
        work->field_850 &= ~0x20;
    }
    sna_act_helper2_helper2_80033054( GV_StrCode( s07b_dword_800E5020 ), &work->adjust[ 6 ] );
    if ( GM_VoxCodeEnd( work->field_ABC[ 0 ] ) )
    {
        GM_ConfigMotionAdjust( &work->body, NULL );
        for ( i = 0; i < 0x10; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
    }
    switch ( work->field_A64 )
    {
    case 0:
        if ( work->field_A66 == 0 )
        {
            if ( work->body.action )
            {
                GM_ConfigObjectAction( &work->body, 0, 0, 4 );
            }
            GM_VoxQueue( work->field_ABC[ 0 ] );
            work->field_A66 = 1;
            return;
        }
        if ( GM_StreamStatus() == 2 )
        {
            GM_ConfigMotionAdjust( &work->body, work->adjust );
            s07b_800CC138( work, 5 );
            work->field_A64 = 1;
            work->field_A66 = 0;
            work->field_A6C.vx = work->body.objs->objs[ 6 ].world.t[ 0 ];
            work->field_A6C.vy = work->body.objs->objs[ 6 ].world.t[ 1 ];
            work->field_A6C.vz = work->body.objs->objs[ 6 ].world.t[ 2 ];
            work->field_A74.vx = GM_PlayerBody->objs->objs[ 6 ].world.t[ 0 ];
            work->field_A74.vy = GM_PlayerBody->objs->objs[ 6 ].world.t[ 1 ];
            work->field_A74.vz = GM_PlayerBody->objs->objs[ 6 ].world.t[ 2 ];
        }
        return;
    case 1:
        if ( !( work->field_850 & 0x800 ) )
        {
            s07b_800CC578( &work->field_A6C, &work->field_A74, 0x7D0,
                           &work->control.turn.vy,
                           &GM_PlayerControl->turn.vy );
            GM_SnakeCamera.rotate2.vx = -0xA0;
            GM_SnakeCamera.position.vy -= 0x2EE;
        }
        else
        {
            GM_Camera.first_person = 1;
            s07b_800CC970( &DG_ZeroVector, &work->control.mov, 0x7D0 );
            GM_SnakeCamera.position.vy = 0x5DC;
            GM_SnakeCamera.rotate2.vy = GV_VecDir2( &work->control.mov );
        }
        s07b_800CC790( work, 1 );
        if ( ++work->field_A66 == 0xC2 )
        {
            if ( work->body.action != 0x13 )
            {
                GM_ConfigObjectAction( &work->body, 0x13, 0, 4 );
            }
        }
        if ( work->field_A66 >= 0xC3 )
        {
            s07b_800CB264( work );
        }
        if ( work->field_A66 == 0xF5 )
        {
            work->field_A64 = 2;
        }
        return;
    case 2:
        if ( !( work->field_850 & 0x800 ) )
        {
            *(SVECTOR *)&vec = *(SVECTOR *)&s07b_dword_800E5BB8;
            diff.vx = GM_PlayerBody->objs->objs[ 6 ].world.t[ 0 ];
            diff.vy = GM_PlayerBody->objs->objs[ 6 ].world.t[ 1 ];
            diff.vz = GM_PlayerBody->objs->objs[ 6 ].world.t[ 2 ];
            vec2.vy = 0;
            vec2.vz = 0;
            vec2.vx = 0x7D0;
            ReadRotMatrix( &mat );
            DG_SetPos2( &diff, &GM_PlayerControl->rot );
            DG_RotVector( &vec2, &vec2, 1 );
            GV_AddVec3( &diff, &vec2, &diff );
            DG_SetPos( &mat );
            s07b_800CC578( &vec, &diff, 0x7D0, NULL, NULL );
            GM_SnakeCamera.rotate2.vx = 0x12C;
            GM_SnakeCamera.position.vy += 0x2EE;
        }
        else
        {
            GM_Camera.first_person = 1;
            s07b_800CC970( &DG_ZeroVector, (SVECTOR *)&s07b_dword_800E5BB8, 0x3E8 );
            GM_SnakeCamera.position.vy = 0x5DC;
            GM_SnakeCamera.rotate2.vx = 0x2D0;
            GM_SnakeCamera.rotate2.vy = GV_VecDir2( (SVECTOR *)&s07b_dword_800E5BB8 );
        }
        s07b_800CC790( work, 0 );
        s07b_800CC790( work, 1 );
        if ( ++work->field_A66 == 0x126 )
        {
            **(int **)&s07b_dword_800E5BB0 |= 0x200;
        }
        if ( work->field_A66 == 0x162 )
        {
            work->field_A6C = *(SVECTOR *)&s07b_dword_800E5BB8;
            work->field_A64 = 3;
        }
        return;
    case 3:
    case 4:
        if ( !( work->field_850 & 0x800 ) )
        {
            *(SVECTOR *)&vec = work->field_A6C;
            diff.vx = GM_PlayerBody->objs->objs[ 6 ].world.t[ 0 ];
            diff.vy = GM_PlayerBody->objs->objs[ 6 ].world.t[ 1 ];
            diff.vz = GM_PlayerBody->objs->objs[ 6 ].world.t[ 2 ];
            vec2.vx = 0x7D0;
            vec2.vy = 0;
            vec2.vz = 0x12C;
            ReadRotMatrix( &mat );
            DG_SetPos2( &diff, &GM_PlayerControl->rot );
            DG_RotVector( &vec2, &vec2, 1 );
            GV_AddVec3( &diff, &vec2, &diff );
            DG_SetPos( &mat );
            s07b_800CC578( &vec, &diff, 0x3E8, NULL, NULL );
            GM_SnakeCamera.rotate2.vx = -0x1A4;
            GM_SnakeCamera.position.vy -= 0x12C;
        }
        else
        {
            GM_Camera.first_person = 1;
            s07b_800CC970( &DG_ZeroVector, (SVECTOR *)&s07b_dword_800E5BB8, 0x2EE );
            GM_SnakeCamera.position.vy = 0x5DC;
            GM_SnakeCamera.rotate2.vy = GV_VecDir2( (SVECTOR *)&s07b_dword_800E5BB8 );
        }
        s07b_800CC790( work, 0 );
        s07b_800CC790( work, 1 );
        if ( work->field_A64 == 3 )
        {
            if ( !( **(int **)&s07b_dword_800E5BB0 & 0x200 ) )
            {
                GM_VoxQueue( work->field_ABC[ 1 ] );
                work->field_A64 = 4;
                work->field_A66 = 0;
            }
            return;
        }
        if ( ++work->field_A66 == 0x3A )
        {
            work->field_A64 = 5;
            work->field_A66 = 0;
        }
        return;
    case 5:
        if ( !( work->field_850 & 0x800 ) )
        {
            **(int **)&s07b_dword_800E5BB0 |= 0x2000;
            vec.vx = GM_PlayerBody->objs->objs[ 6 ].world.t[ 0 ];
            vec.vy = GM_PlayerBody->objs->objs[ 6 ].world.t[ 1 ];
            vec.vz = GM_PlayerBody->objs->objs[ 6 ].world.t[ 2 ];
            vec2.vy = 0;
            vec2.vx = 0;
            vec2.vz = 0x3E8;
            ReadRotMatrix( &mat );
            DG_SetPos2( &vec, &GM_PlayerControl->rot );
            DG_RotVector( &vec2, &diff, 1 );
            GV_AddVec3( &vec, &diff, &diff );
            DG_SetPos( &mat );
            s07b_800CC970( &DG_ZeroVector, (SVECTOR *)&s07b_dword_800E5BB8, 0x5DC );
            s07b_800CC578( &vec, &diff, 0x5DC, &GM_PlayerControl->turn.vy, NULL );
        }
        else
        {
            GM_Camera.first_person = 1;
            s07b_800CC970( &DG_ZeroVector, &GM_PlayerPosition, 0x2EE );
            GM_SnakeCamera.position.vy = 0x5DC;
            GM_SnakeCamera.rotate2.vy = GV_VecDir2( &GM_PlayerPosition );
        }
        s07b_800CC790( work, 0 );
        GM_PlayerBody->objs->flag &= ~DG_FLAG_INVISIBLE;
        if ( GM_VoxCodeEnd( work->field_ABC[ 1 ] ) )
        {
            s07b_800CCA10( work );
            work->field_846 = 6;
            work->field_850 |= 0x30;
            GCL_ExecProc( work->field_ACC[ 4 ], NULL );
            **(int **)&s07b_dword_800E5BB0 |= 0x400;
            GM_GameStatus &= 0xEFB5DFFF;
            GM_GameStatus |= 0x400000;
            CloseCinemaScreen();
            GM_PlayerStatus &= ~0x4000000;
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
            work->field_84C &= ~0x10;
            GM_Camera.first_person = 0;
        }
        return;
    }
}

extern unsigned short GM_ItemTypes[];
extern unsigned short GM_WeaponTypes[];
int GM_VoxQueue( int code );
int GM_VoxEnd( void );

void s07b_800D0774( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( GM_ItemTypes[ GM_Item + 1 ] & 2 )
        {
            GM_Item = -1;
        }
        if ( GM_WeaponTypes[ GM_CurrentWeaponId + 1 ] & 0x200 )
        {
            GM_CurrentWeaponId = -1;
        }
        GM_GameStatus |= 0x104A2000;
        s07b_800CCA10( work );
        s07b_800CC9E8( work, 0 );
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_850 &= ~0x20;
        OpenCinemaScreen( 1, 0x7530 );
        work->control.step = DG_ZeroVector;
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        s07b_800CB068( 0 );
        s07b_800CB0B4( work, 0 );
        GM_VoxQueue( work->field_ABC[ 2 ] );
        s07b_800CC930();
    }
    GM_SnakeCamera.position = work->control.mov;
    GM_SnakeCamera.track = 0xC80;
    if ( GM_VoxEnd() )
    {
        GM_GameStatus = ( GM_GameStatus & 0xEFB5DFFF ) | 0x400000;
        s07b_800CCA10( work );
        CloseCinemaScreen();
        work->field_846 = 8;
        work->field_850 |= 0x20;
        work->field_84C &= ~0x10;
        work->field_850 |= 0x10;
    }
}
void s07b_800D098C( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        work->field_854 = s07b_800CDBA4;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800CC89C( work, 1 );
    }
    s07b_800CB2A4( work );
    if ( ( *(int *)s07b_dword_800E5BB0 & 0x1008 ) == 0x1000 && GM_GameOverTimer == 0 )
    {
        work->field_846 = 1;
        work->field_854 = s07b_800CF6F0;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_84C |= 0x10;
        work->field_850 |= 0x10;
    }
}
void s07b_800CB2A4( Work *work );

void s07b_800D0A4C( Work *work )
{
    s07b_800CB2A4( work );
}
void s07b_800CED04( Work *work, int a1 );
void s07b_800CCBFC( Work *work );
void s07b_800CF768( Work *work, int a1 );

void s07b_800D0A6C( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        work->field_854 = s07b_800CED04;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    s07b_800CB2A4( work );
    s07b_800CCBFC( work );
    if ( *(short *)&work->field_7E0[ 0x13 ] <= *(u_short *)( (char *)&s07b_dword_800C3390 + 2 ) )
    {
        GM_GameStatus |= STATE_PADRELEASE;
        if ( !( work->field_84C & 4 ) )
        {
            work->field_850 |= 0x10;
            work->field_846 = 3;
            s07b_800CC6CC();
            work->field_854 = s07b_800CF768;
            work->field_858 = 0;
            work->field_A66 = 0;
            work->field_A64 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->field_84C |= 0x10;
        }
    }
}

void s07b_800D0B40( Work *work )
{
    /* do nothing */
}

void s07b_800CFBF8( Work *work, int a1 );

void s07b_800D0B48( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        s07b_800CC138( work, 4 );
        work->field_854 = s07b_800CDBA4;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800CC89C( work, 1 );
    }
    s07b_800CCBFC( work );
    s07b_800CB2A4( work );
    if ( ( *(int *)s07b_dword_800E5BB0 & 0x1000 ) ||
         ((TARGET *)work->field_7E0)->vital <= *(u_short *)&s07b_dword_800C3394 )
    {
        GM_GameStatus |= 0x10000000;
        if ( !( work->field_84C & 4 ) )
        {
            if ( !( *(int *)s07b_dword_800E5BB0 & 0x800 ) )
            {
                s07b_800CC138( work, 8 );
            }
            if ( ((TARGET *)work->field_7E0)->vital < *(u_short *)&s07b_dword_800C3394 )
            {
                ((TARGET *)work->field_7E0)->vital = *(u_short *)&s07b_dword_800C3394;
            }
            work->field_846 = 5;
            work->field_854 = s07b_800CFBF8;
            work->field_858 = 0;
            work->field_A66 = 0;
            work->field_A64 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->field_84C |= 0x10;
            work->field_850 |= 0x10;
        }
    }
}

void s07b_800D0C8C( Work *work )
{
    /* do nothing */
}


void s07b_800D0774( Work *work, int a1 );

void s07b_800D0C94( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        work->field_854 = s07b_800CDBA4;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800CC89C( work, 2 );
    }
    s07b_800CB2A4( work );
    s07b_800CCBFC( work );
    if ( ( *(int *)s07b_dword_800E5BB0 & 0x800 ) ||
         ((TARGET *)work->field_7E0)->vital <= *(u_short *)( (char *)&s07b_dword_800C3394 + 2 ) )
    {
        GM_GameStatus |= 0x10000000;
        if ( !( work->field_84C & 4 ) )
        {
            if ( !( *(int *)s07b_dword_800E5BB0 & 0x800 ) )
            {
                s07b_800CC138( work, 8 );
            }
            if ( ((TARGET *)work->field_7E0)->vital < *(u_short *)( (char *)&s07b_dword_800C3394 + 2 ) )
            {
                ((TARGET *)work->field_7E0)->vital = *(u_short *)( (char *)&s07b_dword_800C3394 + 2 );
            }
            work->field_846 = 7;
            work->field_854 = s07b_800D0774;
            work->field_858 = 0;
            work->field_A66 = 0;
            work->field_A64 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->field_84C |= 0x10;
            work->field_850 |= 0x10;
        }
    }
}

void s07b_800D0DCC( Work *work )
{
    /* do nothing */
}

void s07b_800D0DD4( Work *work, int a1 )
{
    u_short *p;

    if ( a1 == 0 )
    {
        p = (u_short *)&s07b_dword_800C3390;
        if ( p[ 3 ] < ((TARGET *)work->field_7E0)->vital )
        {
            ((TARGET *)work->field_7E0)->vital = p[ 3 ];
            work->field_900 = p[ 3 ];
        }
        work->field_854 = s07b_800CEFF0;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800CCA10( work );
        work->field_8EC = 1;
        s07b_800CC89C( work, 3 );
    }
    s07b_800CB2A4( work );
    s07b_800CCBFC( work );
    if ( a1 < 0x20 )
    {
        GM_SnakeCamera.position = work->control.mov;
        GM_SnakeCamera.track = 0xC80;
    }
    if ( ((TARGET *)work->field_7E0)->vital <= *(u_short *)&s07b_dword_800C3398 &&
         !( work->field_84C & 4 ) )
    {
        work->field_846 = 9;
        work->field_850 |= 0x10;
        s07b_800CBCE8( work );
        if ( !( work->field_84C & 1 ) )
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
            work->field_864 = 1;
        }
        s07b_800CB6B0( work, -0x1F4, -0x4E2, 0xA0 );
        s07b_800CCA10( work );
        work->field_854 = s07b_800CDCAC;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_8EC = 9;
        s07b_800CC89C( work, 4 );
    }
    s07b_800CB2A4( work );
}
void s07b_800CCBFC( Work *work );

void s07b_800D0F94( Work *work )
{
    s07b_800CB2A4( work );
    s07b_800CCBFC( work );
}

void s07b_800D0FC0( Work *work, int arg1 )
{
    if ( arg1 == 0 )
    {
        CloseCinemaScreen();
        GM_Camera.first_person = 0;
        work->field_864 = 1;
        work->field_84C &= ~0x4;
        DG_VisibleObjs( GM_PlayerBody->objs );
        work->field_854 = s07b_800CF684;
        work->field_858 = 0;
        work->field_A66 = 0;
        work->field_A64 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800CB0B4( work, 0 );
        s07b_800CB068( 0 );
    }
}

void s07b_800CBFB0( Work *work );
void s07b_800D0DD4( Work *work, int a1 );

void s07b_800D105C( Work *work )
{
    void (*cb)( Work * );
    int count;

    s07b_800CAFC8( work );
    s07b_800CC50C( work );
    count = work->field_848;
    if ( count <= 0x270FF )
    {
        work->field_848 = count + 1;
    }
    switch ( work->field_844 )
    {
    case 0:
        s07b_800D098C( work, count );
        break;
    case 1:
        s07b_800D0A4C( work );
        break;
    case 2:
        s07b_800D0A6C( work, count );
        break;
    case 3:
        s07b_800D0B40( work );
        break;
    case 4:
        s07b_800D0B48( work, count );
        break;
    case 5:
        s07b_800D0C8C( work );
        break;
    case 6:
        s07b_800D0C94( work, count );
        break;
    case 7:
        s07b_800D0DCC( work );
        break;
    case 8:
        s07b_800D0DD4( work, count );
        break;
    case 9:
        s07b_800D0F94( work );
        break;
    case 10:
    case10:
        s07b_800D0FC0( work, count );
        break;
    }
    if ( GM_GameOverTimer != 0 || GM_SnakeCurrentHealth == 0 || ( *(int *)s07b_dword_800E5BB0 & 8 ) )
    {
        if ( work->field_844 != 10 )
        {
            work->field_844 = 10;
            work->field_848 = 1;
            count = 0;
            goto case10;
        }
    }
    s07b_800CC67C( work );
    s07b_800CBDA0( work );
    s07b_800CC468( work );
    if ( work->field_84C & 4 )
    {
        count = work->field_860;
        cb = (void (*)(Work *))work->field_85C;
        if ( count < 0x3E80 )
        {
            work->field_860 = count + 1;
        }
    }
    else
    {
        count = work->field_858;
        cb = (void (*)(Work *))work->field_854;
        if ( count < 0x3E80 )
        {
            work->field_858 = count + 1;
        }
    }
    cb( work );
    s07b_800CC704( work );
    s07b_800CBFB0( work );
}

const char s07b_dword_800E5070[] = "メリル";
const char s07b_dword_800E5078[] = "hideo_b";
const char s07b_dword_800E5080[] = "hideo_s";
const char s07b_dword_800E5088[] = "hideo";


void s07b_800CD86C( Work *work );

void s07b_800D1254( Work *work )
{
    int      mask;
    TARGET  *target;
    TARGET  *target2;

    mask = ( (u_char)work->field_850 >> 7 ) ? 0 : 6;
    if ( GV_PauseLevel & mask )
    {
        return;
    }

    if ( GM_PlayerStatus & STATE_PADMASK )
    {
        work->field_A80 = &GV_PadData[ 1 ];
    }
    else
    {
        work->field_A80 = &GV_PadData[ 0 ];
    }

    GM_ActMotion( &work->body );
    work->control.hzd_height = work->control.levels[ 0 ] + s07b_dword_800C33F4[ work->field_8A0 ];
    GM_ActControl( &work->control );
    s07b_800CAE00( work );
    GM_ActObject( &work->body );
    DG_GetLightMatrix2( &work->control.mov, work->light );
    GM_MoveTarget( (TARGET *)work->field_7E0, &work->control.mov );

    /*
     * PARKED BARRIER (see docs/parked-s07b-s03d.md): the loop notes of this
     * do/while keep the height store before the target load. Without it the
     * scheduler hoists "lw 0x7E0" into the load delay slot of "lhu 0xB4".
     * Tried: plain statements, a CONTROL * local (orders correctly but stores
     * go through $s0 instead of $s2), a static inline helper for the prologue.
     * Upstream FoxdieTeam Act() keeps the same barrier.
     */
    do {
        work->control.height = work->body.height;
    } while ( 0 );

    target = (TARGET *)work->field_7E0;
    work->control.turn.vz = 0;
    *(u_short *)&s07b_dword_800C33F0 = target->vital;
    s07b_800D105C( work );

    target2 = (TARGET *)work->field_7E0;
    target2->force = work->control.step;
    GM_PushTarget( target2 );
    s07b_800CD86C( work );
    s07b_dword_800E5BE0 = work->control.mov;
}
void s07b_800D1254( Work *work );

extern int dword_800BDD28;
extern int dword_8009F444;
extern int dword_8009F434;
void s07b_800D13C4( Work *work )
{
    s07b_800CBCE8( work );
    if ( work->field_7D8 != 0 )
    {
        GV_DestroyOtherActor( work->field_7D8 );
    }
    if ( work->field_830 != 0 )
    {
        GV_DestroyOtherActor( work->field_830 );
    }
    if ( work->field_834 != 0 )
    {
        GV_DestroyOtherActor( work->field_834 );
    }
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
    GM_FreeTarget( work->field_7E0 );
    dword_800BDD28 = 0;
    dword_8009F444 = 0;
    dword_8009F434 = 0;
    dword_8009F49C = 0;
    dword_8009F480 = 0;
    GM_FreeHomingTarget( work->field_82C );
    GM_VoxInit();
}
void s07b_800D13C4( Work *work );

int s07b_800D1484( Work *work )
{
    int i;
    int n;
    u_short *p;
    TARGET *target;

    if ( GCL_GetOption( 'l' ) )
    {
        GCL_GetNextInt();
    }
    if ( GCL_GetOption( 'x' ) )
    {
        n = linkvarbuf[ 1 ];
        if ( n < 0 )
        {
            n = 0;
        }
        for ( i = 0; i < n * 5; i++ )
        {
            GCL_GetNextInt();
        }
        for ( i = 0, p = (u_short *)&s07b_dword_800C3390; i < 5; i++, p++ )
        {
            *p = GCL_GetNextInt();
        }
    }
    if ( GCL_GetOption( 'y' ) )
    {
        n = linkvarbuf[ 1 ];
        if ( n < 0 )
        {
            n = 0;
        }
        for ( i = 0; i < n * 7; i++ )
        {
            GCL_GetNextInt();
        }
        for ( i = 0, p = (u_short *)&s07b_dword_800C339C; i < 7; i++, p++ )
        {
            *p = GCL_GetNextInt();
        }
    }
    target = GM_AllocTarget();
    work->field_7E0 = target;
    if ( target == 0 )
    {
        return -1;
    }
    GM_SetTarget( target, 0x9D, 2, (SVECTOR *)&s07b_dword_800C3400 );
    GM_SetPowerTarget( target, 1, -1, *(u_short *)&s07b_dword_800C3390, 0, &DG_ZeroVector );
    work->field_82C = GM_AllocHomingTarget( (char *)work->body.objs + 0x270, &work->control );
    *(int *)( (char *)work->field_82C + 8 ) = 1;
    *(u_short *)&s07b_dword_800C33F0 = target->vital;
    return 0;
}
int s07b_800D1484( Work *work );

extern void *s07b_dword_800E5BD8;

void s07b_800D1638( Work *work )
{
    int     i;
    u_char *lock;

    s07b_dword_800E5BD8 = &work->field_84C;
    work->field_84C = 0;
    work->field_850 = 0;
    work->field_870 = DG_ZeroVector;
    work->field_880 = DG_ZeroVector;
    work->field_878 = DG_ZeroVector;
    work->pos = work->control.mov;
    work->rot = work->control.rot;
    work->field_A60 = 0;
    work->field_A62 = 0;
    work->field_A63 = 0;
    work->field_A66 = 0;
    work->field_A64 = 0;
    work->field_A6A = 0;
    work->field_A68 = 0;
    work->field_A6C = DG_ZeroVector;
    work->field_A80 = (GV_PAD *)GV_PadData;
    work->field_A84 = &GV_PadData[ 1 ];
    work->field_830 = 0;
    work->field_834 = 0;
    if ( GCL_GetOption( 'm' ) )
    {
        work->field_844 = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->field_844 = 0;
    }
    work->field_848 = 0;
    work->field_846 = -1;
    if ( GCL_GetOption( 'n' ) )
    {
        work->field_840 = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->field_840 = GV_StrCode( s07b_dword_800E5070 );
    }
    work->field_83C = -1;
    if ( GCL_GetOption( 'k' ) && GCL_StrToInt( GCL_NextStr() ) != 0 )
    {
        s07b_800CBD4C( work );
    }
    if ( GCL_GetOption( 'g' ) && GCL_StrToInt( GCL_NextStr() ) != 0 )
    {
        work->field_850 |= 0x20;
    }
    /*
     * PARKED (see docs/parked-s07b-s03d.md): the retail loop keeps two
     * induction variables, a counter and a byte pointer "work + i" stored
     * through at +0xA88. "work->weapon_lock[ i ] = 0" (for/while/do forms)
     * compiles to a non-strength-reduced "addu" per iteration; a u_char *
     * into weapon_lock folds the start to "work + 0xA8F". Same form as
     * upstream FoxdieTeam s07b_800D1638.
     */
    i = 7;
    lock = (u_char *)work + i;
    for ( ; i >= 0; i-- )
    {
        lock[ 0xA88 ] = 0;
        lock--;
    }
    work->field_8A0 = 0;
    work->control.hzd_height = s07b_dword_800C33F4[ 0 ];
    work->field_8F0 = 0;
}
void s07b_800D1638( Work *work );

int s07b_800D187C( HZD_PAT *patrol, int *count, SVECTOR *data )
{
    int n_points;
    HZD_PTP *point;

    n_points = *count = patrol->n_points;
    point = patrol->points;
    while ( --n_points >= 0 )
    {
        data->vx = point->x;
        data->vy = point->y;
        data->vz = point->z;
        data->pad = point->command;
        point++;
        data++;
    }

    return 0;
}

int s07b_800D18E0( Work *work )
{
    int route_no;
    HZD_HDL *hzd;
    HZD_PAT *route;

    if ( GCL_GetOption( 'r' ) )
    {
        route_no = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        route_no = 0;
    }

    hzd = work->control.map->hzd;
    route = hzd->def->routes;
    route += route_no;

    if ( s07b_800D187C( route, &work->n_points, work->points ) < 0 ) return -1;
    return 0;
}

static void s07b_800D195C( Work *work )
{
    DG_TEX   *tex_b;
    DG_TEX   *tex_s;
    int       i;
    POLY_FT4 *poly;
    POLY_F4  *tile;

    tex_b = DG_GetTexture( GV_StrCode( s07b_dword_800E5078 ) );
    tex_s = DG_GetTexture( GV_StrCode( s07b_dword_800E5080 ) );
    work->hideo_tex = DG_GetTexture( GV_StrCode( s07b_dword_800E5088 ) );

    for ( i = 0; i < 2; i++ )
    {
        poly = &work->hideo[ i ];
        setPolyFT4( poly );
        poly->r0 = poly->g0 = poly->b0 = 128;
        poly->x0 = poly->x2 = 224;
        poly->x1 = poly->x3 = 296;
        poly->y0 = poly->y1 = 8;
        poly->y2 = poly->y3 = 40;
        DG_SetPacketTexture( poly, work->hideo_tex );
        poly->tpage = work->hideo_tex->tpage;
        poly->clut = work->hideo_tex->clut;

        poly = &work->hideo_b[ i ];
        setPolyFT4( poly );
        poly->r0 = poly->g0 = poly->b0 = 128;
        poly->x0 = poly->x2 = 192;
        poly->x1 = poly->x3 = 312;
        poly->y0 = poly->y1 = 8;
        poly->y2 = poly->y3 = 36;
        DG_SetPacketTexture4( poly, tex_b );

        poly = &work->hideo_s[ i ];
        setPolyFT4( poly );
        poly->r0 = poly->g0 = poly->b0 = 128;
        poly->x0 = poly->x2 = 252;
        poly->x1 = poly->x3 = 312;
        poly->y0 = poly->y1 = 8;
        poly->y2 = poly->y3 = 22;
        DG_SetPacketTexture4( poly, tex_s );

        tile = &work->black_screen[ i ];
        setPolyF4( tile );
        tile->r0 = tile->g0 = tile->b0 = 0;
        tile->x0 = tile->x2 = 0;
        tile->x1 = tile->x3 = 320;
        tile->y0 = tile->y1 = 0;
        tile->y2 = tile->y3 = 224;

        tile = &work->white_screen[ i ];
        tile->r0 = tile->g0 = tile->b0 = 255;
        setPolyF4( tile );
        tile->x0 = tile->x2 = 0;
        tile->x1 = tile->x3 = 320;
        tile->y0 = tile->y1 = 0;
        tile->y2 = tile->y3 = 224;
    }

    work->picture_count = 0;
    work->field_A5C = 0;
}



void s07b_800D1C80( Work *work )
{
    int i;
    int *data;
    char *str;

    if ( GCL_GetOption( 't' ) )
    {
        i = 0;
        data = work->field_ABC;
        while ( ( str = GCL_NextStr() ) != NULL )
        {
            if ( i == 4 ) break;
            *data = GCL_StrToInt( str );
            data++;
            i++;
        }
    }
}

void s07b_800D1CF8( Work *work )
{
    int i;
    int *data;
    char *str;

    if ( GCL_GetOption( 'c' ) )
    {
        i = 0;
        data = work->field_ACC;
        while ( ( str = GCL_NextStr() ) != NULL )
        {
            if ( i == 6 ) break;
            *data = GCL_StrToInt( str );
            data++;
            i++;
        }
    }
}

void s07b_800D1D70( Work *work )
{
    int i;
    char *data, *str;

    if ( GCL_GetOption( 'f' ) )
    {
        i = 0;
        data = work->field_AE4;
        while ( ( str = GCL_NextStr() ) != NULL )
        {
            if ( i == 4 ) break;
            *data = GCL_StrToInt( str );
            data++;
            i++;
        }
    }
}

int s07b_800D1DE8( Work *work, int name, int where )
{
    CONTROL *control;
    OBJECT *body;

    control = &work->control;
    if ( GM_InitControl( control, name, where ) < 0 ) return -1;
    GM_ConfigControlString( control, GCL_GetOption( 'p' ), GCL_GetOption( 'd' ) );
    GM_ConfigControlHazard( control, 750, 300, 300 );
    control->seg_flag = HZD_SEG_NO_NAVIGATE;
    GM_ConfigControlTrapCheck( control );

    body = &work->body;
    GM_InitObject( body, BODY_DATA, BODY_FLAG, MOTION_DATA );
    GM_ConfigObjectJoint( body );
    GM_ConfigMotionControl( body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots );
    GM_ConfigObjectLight( body, work->light );
    GM_ConfigObjectAction( body, 0, 0, 0 );

    if ( GCL_GetOption( 'e' ) )
    {
        work->proc_id = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->proc_id = -1;
    }

    work->body.objs->light->t[ 0 ] = 0;
    work->body.objs->light->t[ 1 ] = 0;
    work->body.objs->light->t[ 2 ] = 0;

    if ( s07b_800D18E0( work ) < 0 ) return -1;
    if ( s07b_800D1484( work ) < 0 ) return -1;
    if ( s07b_800CDA04( work ) < 0 ) return - 1;

    s07b_800CAF54( work );
    s07b_800D1638( work );
    s07b_800D195C( work );
    s07b_800D1CF8( work );
    s07b_800D1C80( work );
    s07b_800D1D70( work );

    NagivateInit( &work->navi, control->map->hzd, &control->mov );

    work->field_AB4 = GM_SnakeCamera.track;
    work->field_AB8 = 0;
    work->field_8EC = 0;
    work->field_8EE = 0;

    GM_PlayerStatus |= PLAYER_SECOND_AVAILABLE;
    GM_GameStatus |= STATE_RADAR_OFF;

    NewPadManager();

    s07b_dword_800E5BE0 = control->mov;
    return 0;
}

void *NewPsychoMantis( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_AFTER2, sizeof(Work) );
    if ( work == NULL ) return NULL;

    GV_SetNamedActor(work, s07b_800D1254, s07b_800D13C4, "psyco.c" );
    if ( s07b_800D1DE8( work, name, where ) < 0 )
    {
        GV_DestroyActor( work );
        return NULL;
    }

    return (void *)work;
}
