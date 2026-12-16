#include "game/game.h"
#include "libgcl/libgcl.h"
#include "game/navi.h"
#include "anime/animconv/anime.h"
#include "takabe/sepia.h"
#include "takabe/cineutil.h"
#include "okajima/blood.h"
#include "linkvar.h"

#ifdef MGS_PC_PORT
void s07b_800C5B14();
void sna_act_helper2_helper2_80033054( int id, SVECTOR *vec );
#endif

extern int s07b_dword_800C33F0;
void GM_VoxInit( void );
void GM_VoxQueueDelay( int code, int delay );
int GM_VoxCodeEnd( int code );

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    /* 0x00 */ GV_ACT    actor;
    /* 0x20 */ CONTROL   control;
    /* 0x9C */ OBJECT    body;
    /* 0x180 */ char      pad180[ 0x6 ];
    /* 0x186 */ short     field_186;
    /* 0x188 */ char      pad188[ 0x10 ];
    /* 0x198 */ short     field_198;
    /* 0x19A */ char      pad19A[ 0x4FE ];
    /* 0x698 */ SVECTOR   rots[ 16 ];
    /* 0x718 */ SVECTOR   adjust[ 16 ];
    /* 0x798 */ MATRIX    light[ 2 ];
    /* 0x7D8 */ void     *field_7D8;
    /* 0x7DC */ u_short *field_7DC;
    /* 0x7E0 */ char      pad7E0[ 0x4C ];
    /* 0x82C */ int       field_82C;
    /* 0x830 */ void     *field_830;
    /* 0x834 */ int       field_834;
    /* 0x838 */ short     field_838;
    /* 0x83A */ short     field_83A;
    /* 0x83C */ void     *field_83C;
    /* 0x840 */ u_short   field_840;
    /* 0x842 */ u_short   field_842;
    /* 0x844 */ u_short   field_844;
    /* 0x846 */ u_short   field_846;
    /* 0x848 */ int       field_848;
    /* 0x84C */ int       field_84C;
    /* 0x850 */ int       field_850;
    /* 0x854 */ void     *field_854;
    /* 0x858 */ char      pad858[ 0x8 ];
    /* 0x860 */ int       field_860;
    /* 0x864 */ SVECTOR   field_864;
    /* 0x86C */ short     field_86C;
    /* 0x86E */ short     field_86E;
    /* 0x870 */ SVECTOR   field_870;
    /* 0x878 */ int       field_878;
    /* 0x87C */ NAVIGATE  navi;
    /* 0x89C */ MENU_BAR_CONF field_89C;
    /* 0x8A8 */ int       field_8A8;
    /* 0x8AC */ int       field_8AC;
    /* 0x8B0 */ int       field_8B0;
    /* 0x8B4 */ u_short   field_8B4[ 5 ];
    /* 0x8BE */ u_short   field_8BE;
    /* 0x8C0 */ u_short   field_8C0;
    /* 0x8C2 */ short     field_8C2;
    /* 0x8C4 */ short     field_8C4;
    /* 0x8C6 */ short     field_8C6;
    /* 0x8C8 */ short     field_8C8;
    /* 0x8CA */ short     field_8CA;
    /* 0x8CC */ short     field_8CC;
    /* 0x8CE */ char      pad8CE[ 0x2 ];
    /* 0x8D0 */ int       field_8D0;
    /* 0x8D4 */ SVECTOR   field_8D4;
    /* 0x8DC */ u_short  *field_8DC;
    /* 0x8E0 */ int       field_8E0;
    /* 0x8E4 */ int       field_8E4[ 18 ];
    /* 0x92C */ int       field_92C;
    /* 0x930 */ int       field_930[ 11 ];
    /* 0x95C */ int       field_95C[ 8 ];
} Work;

typedef struct _Name6 {
    char chars[ 6 ];
} Name6;

int s07b_dword_800C32F8 = 0x000001C0;
int s07b_dword_800C32FC = 0x000002EE;
int s07b_dword_800C3300 = 0x000000FA;
int s07b_dword_800C3304 = 0x000004FF;
int s07b_dword_800C3308 = 0x00000000;
int s07b_dword_800C330C = 0x00000064;
int s07b_dword_800C3310 = 0x0000FC00;
int s07b_dword_800C3314 = 0x00000000;
int s07b_dword_800C3318 = 0xFE8E0014;
int s07b_dword_800C331C = 0x0000003C;
int s07b_dword_800C3320 = 0x00000000;
int s07b_dword_800C3324 = 0x0000012C;
int s07b_dword_800C3328 = 0x0258012C;
int s07b_dword_800C332C = 0x0000012C;

const char s07b_dword_800E4B4C[] = "スネーク";
const char s07b_dword_800E4B58[] = "go_motion";
const char s07b_dword_800E4B64[] = "stance";
const char s07b_dword_800E4B6C[] = "run_move";
const char s07b_dword_800E4B78[] = "set voice %d\n";

const char s07b_dword_800E4B88[] = {0x0, 0x0, 0x0, 0x0};


/* TODO: split out psyco.c data */
char SECTION(".bss") s07b_dword_800E5BA0[ 4 ];
int SECTION(".bss") s07b_dword_800E5BA4;
int SECTION(".bss") s07b_dword_800E5BA8;
int SECTION(".bss") s07b_dword_800E5BAC;
int SECTION(".bss") s07b_dword_800E5BB0;
int SECTION(".bss") s07b_dword_800E5BB4;
int SECTION(".bss") s07b_dword_800E5BB8;
int SECTION(".bss") s07b_dword_800E5BBC;
int SECTION(".bss") s07b_dword_800E5BC0;
int SECTION(".bss") s07b_dword_800E5BC4;
int SECTION(".bss") s07b_dword_800E5BC8;
int SECTION(".bss") s07b_dword_800E5BCC;
int SECTION(".bss") s07b_dword_800E5BD0;
int SECTION(".bss") s07b_dword_800E5BD4;
int SECTION(".bss") s07b_dword_800E5BD8;
int SECTION(".bss") s07b_dword_800E5BDC;

/*---------------------------------------------------------------------------*/

int s07b_800C46F0( char *table, int value, int enabled )
{
    int count;
    u_short *p;

    if ( enabled == 0 )
    {
        return 0;
    }
    count = *(short *)( table + 0x16 );
    p = (u_short *)( table + 0x18 );
    while ( count > 0 )
    {
        if ( *p++ == value )
        {
            return 1;
        }
        count--;
    }
    return 0;
}
void s07b_800C77A8( Work *work, int a1 );

int s07b_800C473C( Work *work )
{
    int enabled;
    u_short value;
    CONTROL **pp = &GM_PlayerControl;

    value = work->field_8B4[ 1 ];
    enabled = 0;
    if ( work->field_854 != s07b_800C77A8 && GM_Camera.first_person == 0 )
    {
        if ( *work->field_8DC & 0x4000 )
        {
            enabled = 1;
        }
    }
    if ( s07b_800C46F0( (char *)*pp, value, enabled ) != 0 )
    {
        work->field_850 |= 0x20000;
        return 1;
    }
    return 0;
}
void s07b_800C796C( Work *work, int a1 );

int s07b_800C47D4( Work *work )
{
    int enabled;
    u_short value;
    CONTROL **pp = &GM_PlayerControl;

    value = work->field_8B4[ 4 ];
    enabled = 0;
    if ( work->field_854 != s07b_800C796C
         && ( *work->field_8DC & 0x4000 )
         && GM_Camera.first_person == 0 )
    {
        enabled = GM_Item == 0x11;
    }
    return s07b_800C46F0( (char *)*pp, value, enabled ) != 0;
}
void s07b_800C4854( Work *work )
{
    SVECTOR diff;
    SVECTOR p2;
    SVECTOR p1;

    p1 = GM_PlayerPosition;
    p1.vy = GM_PlayerControl->levels[ 0 ];
    p2 = work->control.mov;
    p2.vy = work->control.levels[ 0 ];
    GV_SubVec3( &p1, &p2, &diff );
    work->field_878 = GV_VecLen3( &diff );
    work->field_870 = diff;
    if ( GV_Time % 120 == 0 )
    {
        work->navi.addr = -1;
    }
    work->navi.addr = HZD_GetAddress( work->control.map->hzd, &work->control.mov, work->navi.addr );
}
void s07b_800C4974( Work *work )
{
    int diff;

    diff = GV_DiffDirS( *(short *)( (char *)work + 0x6E ),
                        *(short *)( (char *)work + 0x2A ) );
    if ( diff > 0x80 )
    {
        diff = 0x80;
    }
    else if ( diff < -0x80 )
    {
        diff = -0x80;
    }
    *(short *)( (char *)work + 0x70 ) = diff;
}
void s07b_800C49CC( int a0 )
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
void s07b_800C4A18( Work *work, int mode )
{
    if ( mode != 0 )
    {
        if ( GM_Item != IT_NVG && GM_Item != IT_ThermG && work->field_83C == 0 )
        {
            work->field_83C = NewSepia_800C5214();
        }
    }
    else
    {
        if ( work->field_83C != 0 )
        {
            GV_DestroyOtherActor( work->field_83C );
        }
        work->field_83C = 0;
    }
}
void s07b_800C4A94( Work *work )
{
    if ( work->field_86C != 0 )
    {
        if ( work->field_86C > 0 )
        {
            if ( !( work->field_84C & 1 ) )
            {
                work->field_86C--;
                if ( work->field_86C == 0 )
                {
                    work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
                    s07b_800C4A18( work, 0 );
                    s07b_800C49CC( 0 );
                }
            }
        }
        else
        {
            if ( work->field_84C & 1 )
            {
                work->field_86C++;
                if ( work->field_86C == 0 )
                {
                    work->body.objs->flag |= DG_FLAG_INVISIBLE;
                    s07b_800C4A18( work, 1 );
                    s07b_800C49CC( 1 );
                }
            }
        }
    }
}
void s07b_800C4B58( Work *work )
{
    extern int dword_8009F46C;
    extern u_short GM_WeaponTypes[];
    extern u_short GM_ItemTypes[];

    s07b_800C4A94( work );

    if ( !( work->field_84C & 1 ) )
    {
        if ( !( 0x10 & ( *( u_short * )( ( char * )work->field_8DC + 2 ) ) ) )
        {
            return;
        }

        if ( dword_8009F46C != 0 )
        {
            return;
        }

        if ( GM_WeaponTypes[ linkvarbuf[ 0xE ] + 1 ] & 0x200 )
        {
            return;
        }

        if ( GM_ItemTypes[ linkvarbuf[ 0xF ] + 1 ] & 2 )
        {
            return;
        }

        if ( GM_PlayerStatus & 0x800 )
        {
            return;
        }

        if ( linkvarbuf[ 0x5F ] == 0 )
        {
            goto first_person_check;
        }

        if ( linkvarbuf[ 0x5F ] != 1 )
        {
            return;
        }

        if ( !( GM_PlayerStatus & 0x400 ) )
        {
            return;
        }

    first_person_check:
        if ( GM_Camera.first_person == 0 )
        {
            return;
        }

        work->field_84C |= 1;
        SetPadMask( -0x11 );
        work->field_86C = -1;
        GM_PlayerStatus |= 0x4000000;

        if ( GM_PlayerStatus & 0x10000 )
        {
            ClearPadMask( 0xF000 );
        }

        return;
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

        GM_PlayerBody->objs->flag &= ~DG_FLAG_INVISIBLE;

        GM_SnakeCamera.position.vx = work->body.objs->objs[ 6 ].world.t[ 0 ];
        GM_SnakeCamera.position.vy = work->body.objs->objs[ 6 ].world.t[ 1 ];
        GM_SnakeCamera.position.vz = work->body.objs->objs[ 6 ].world.t[ 2 ];
        GM_SnakeCamera.rotate2 = work->control.rot;

        if ( *( int * )( ( char * )work->body.objs + 0x3C ) != 0 )
        {
            GM_SnakeCamera.rotate2.vx += work->adjust[ 6 ].vx;
        }

        GM_SnakeCamera.rotate2.vy = GV_VecDir2( &work->field_870 );
        GM_Camera.zoom = 0x140;
        GM_PlayerControl->turn.vy = GM_PlayerControl->rot.vy;
        GM_PlayerControl->step.vx = 0;
        GM_PlayerControl->step.vz = 0;
        GM_PlayerControl->rot.vx = 0;
        GM_PlayerControl->rot.vz = 0;
        GM_PlayerControl->turn.vx = 0;
        GM_PlayerControl->turn.vz = 0;

        if ( ( *( u_short * )work->field_8DC & 0x10 ) != 0 )
        {
            if ( GM_Camera.first_person != 0 )
            {
                return;
            }
        }

        work->field_84C &= ~1;
        ClearPadMask( -0x11 );

        if ( GM_Camera.first_person != 0 )
        {
            GM_PlayerBody->objs->flag |= DG_FLAG_INVISIBLE;
            GM_SnakeCamera.position = GM_PlayerPosition;
        }

        GM_PlayerStatus &= ~0x4000000;
        work->field_86C = 1;
    }
}
void s07b_800C4E90( Work *work )
{
    SVECTOR diff;
    int angle;

    GV_SubVec3( &GM_PlayerPosition, &work->control.mov, &diff );
    angle = GV_VecDir2( &diff ) & 0xFFF;
    if ( work->body.objs->adjust == 0 )
    {
        work->adjust[ 6 ].vy = 0;
        work->control.turn.vy = angle;
        work->control.interp = 8;
        return;
    }
    angle = GV_DiffDirS( angle, work->control.rot.vy );
    if ( (unsigned)( angle + 0x2FF ) < 0x5FF )
    {
        work->adjust[ 6 ].vy = GV_NearExp8( work->adjust[ 6 ].vy, -angle );
    }
    else
    {
        work->adjust[ 6 ].vy = 0;
        work->control.turn.vy = GV_VecDir2( &diff ) & 0xFFF;
        work->control.interp = 8;
    }
    s07b_800C5B14( work, 0 );
}
void s07b_800C4F50( Work *work, int obj_idx )
{
    MATRIX mat;

    DG_SetPos( &work->body.objs->objs[ obj_idx ].world );
    DG_MovePos( &s07b_dword_800C3308 );
    DG_RotatePos( &s07b_dword_800C3310 );
    ReadRotMatrix( &mat );
    NewBlood( &mat, 1 );
}
void s07b_800C4FB8( Work *work )
{
    DG_OBJS *objs;
    MATRIX world;

    objs = work->body.objs;
    DG_SetPos( &objs->objs[ 4 ].world );
    DG_MovePos( (SVECTOR *)&s07b_dword_800C3318 );
    ReadRotMatrix( &world );
    AN_SocomFlash( &objs->objs[ 4 ].world, &world, 0 );
}
void s07b_800C500C( Work *work )
{
    GCL_ARGS args;
    long data[ 4 ];

    if ( work->field_850 & 0x100 )
    {
        work->field_850 &= ~0x100;
        if ( (short)work->field_846 < 0 )
        {
            if ( work->field_8E0 >= 0 && GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0 )
            {
                args.argc = 4;
                args.argv = &data;
                data[ 0 ] = *(short *)&work->field_7DC[ 0x13 ];
                data[ 1 ] = *(short *)&s07b_dword_800C33F0;
                data[ 2 ] = work->control.mov.vx;
                data[ 3 ] = work->control.mov.vz;
                GCL_ExecProc( work->field_8E0, &args );
            }
        }
        else
        {
            work->field_844 = work->field_846;
            work->field_848 = 0;
        }
    }
}
void s07b_800C50D8( Work *work )
{
    GV_MSG msg;

    if ( GM_SnakeCurrentHealth != 0 && ( work->field_840 == 2 || work->field_840 == 3 ) )
    {
        msg.address = GV_StrCode( s07b_dword_800E4B4C );
        msg.message_len = 6;
        msg.message[ 0 ] = GV_StrCode( s07b_dword_800E4B58 );
        msg.message[ 1 ] = 0;
        msg.message[ 2 ] = 0xFFFF;
        msg.message[ 3 ] = 0xFFFF;
        msg.message[ 4 ] = 1;
        msg.message[ 5 ] = 0x572;
        GV_SendMessage( &msg );
    }
}
void s07b_800C5160( int a0, int a1 )
{
    GV_MSG msg;

    if ( GM_SnakeCurrentHealth != 0 )
    {
        msg.address = GV_StrCode( s07b_dword_800E4B4C );
        msg.message_len = 4;
        msg.message[ 0 ] = GV_StrCode( s07b_dword_800E4B64 );
        msg.message[ 1 ] = a0;
        msg.message[ 2 ] = 0xFFFF;
        msg.message[ 3 ] = a1 | 0x400;
        GV_SendMessage( &msg );
    }
}
void s07b_800C51DC( Work *work )
{
    GV_MSG msg;

    if ( linkvarbuf[ 0xB ] == 0 )
    {
        return;
    }
    if ( work->field_840 >= 2 && work->field_840 < 4 )
    {
        s07b_800C5160( 0, 0x1E );
        msg.address = GV_StrCode( s07b_dword_800E4B4C );
        msg.message_len = 7;
        msg.message[ 0 ] = GV_StrCode( s07b_dword_800E4B6C );
        msg.message[ 1 ] = work->control.mov.vx;
        msg.message[ 2 ] = work->control.mov.vy;
        msg.message[ 3 ] = work->control.mov.vz;
        msg.message[ 4 ] = 0x5DC;
        msg.message[ 5 ] = 0x41E;
        s07b_800C4854( work );
        if ( work->field_878 < 0x5DC )
        {
            msg.message[ 6 ] = work->control.turn.vy + 0x400;
        }
        else
        {
            msg.message[ 6 ] = 0xFFFF;
        }
        GV_SendMessage( &msg );
    }
}
void s07b_800C52B8( Work *work )
{
    GM_VoxInit();
    if ( linkvarbuf[ 0xB ] == 0 )
    {
        return;
    }
    GM_ConfigMotionAdjust( &work->body, work->adjust );
    switch ( work->field_840 )
    {
    case 0:
    case 1:
    case 4:
        GM_VoxQueueDelay( work->field_8E4[ GV_RandU( 8 ) % 3 + 0xB ], 4 );
        break;

    case 2:
        GM_VoxQueueDelay( work->field_8E4[ 8 ], 4 );
        break;

    case 3:
        GM_VoxQueueDelay( work->field_8E4[ 3 ], 4 );
        printf( s07b_dword_800E4B78, work->field_8E4[ 3 ] );
        break;
    }
}

const char s07b_dword_800E4BA0[] = "MERYL";

const char s07b_dword_800E4BA8[] = {0x0, 0x0, 0x0, 0x0};


void s07b_800C7C64( Work *work, int a1 );

void s07b_800C53A0( Work *work )
{
    if ( work->field_844 < 2 )
    {
        if ( !( GM_PlayerStatus & PLAYER_WATCH ) )
        {
            work->field_8C0 = 0;
        }
        else
        {
            if ( work->field_878 < 0xFA1 )
            {
                if ( GV_DiffDirAbs( GM_PlayerControl->rot.vy, GV_VecDir2( &work->field_870 ) ) >= 0x709 )
                {
                    work->field_8C0++;
                    if ( (short)work->field_8C0 >= 0x97 )
                    {
                        if ( (short)work->field_8BE < 4 )
                        {
                            work->field_8BE++;
                        }
                        work->field_8C0 = 0;
                        work->field_854 = s07b_800C7C64;
                        work->field_860 = 0;
                        work->field_8C6 = 0;
                        work->field_8C4 = 0;
                        work->control.turn.vz = 0;
                        work->control.turn.vx = 0;
                    }
                }
            }
        }
    }
}
void s07b_800C5490( void )
{
    if ( GM_GameOverTimer == 0 && GM_SnakeCurrentHealth != 0 )
    {
        GM_GameOverTimer = -2;
    }
}
void s07b_800C54C0( Work *work, int arg )
{
    work->field_84C |= 2;
    work->field_8C2 = arg;
    *work->field_7DC &= 0xFF69;
}
void s07b_800C54E8( Work *work )
{
    work->field_84C &= -3;
    work->field_8C2 = 0;
    *work->field_7DC |= 0x9E;
}
void s07b_800C5514( Work *work )
{
    if ( work->field_8C2 != 0 )
    {
        work->field_8C2--;
        if ( work->field_8C2 == 0 )
        {
            s07b_800C54E8( work );
        }
    }
}
void s07b_800C5554( CONTROL *ctrl )
{
    ctrl->mov.pad &= 0xFF79;
    ctrl->radar_param.dis = 0;
    ctrl->evt.mov.vz = 0;
    *(SVECTOR *)&ctrl->map = DG_ZeroVector;
}
void s07b_800C5598( Work *work )
{
    extern void s07b_800C5514( Work *work );
    extern void s07b_800C5554( CONTROL *ctrl );
    extern void s07b_800C4F50( Work *work, int obj_idx );
    extern void s07b_800C52B8( Work *work );
    extern void s07b_800C5490( void );
    extern void s07b_800C73F0( Work *work, int a1 );
    extern void s07b_800C60F0( Work *work, int a1 );
    extern void s07b_800C61D8( Work *work, int a1 );
    extern void s07b_800C714C( Work *work, int a1 );
    extern void s07b_800C627C( Work *work, int a1 );
    extern void s07b_800C63F4( Work *work, int a1 );
    extern void s07b_800C6538( Work *work, int a1 );
    extern void s07b_800C6B8C( Work *work, int a1 );
    TARGET *target;
    int i;

    if ( work->field_84C & 2 )
    {
        s07b_800C5514( work );
        return;
    }

    if ( GM_GameStatus & 0x10000000 )
    {
        if ( ((TARGET *)work->field_7DC)->damage > 0 )
        {
            ((TARGET *)work->field_7DC)->vital += ((TARGET *)work->field_7DC)->damage;
        }

        s07b_800C5554( work->field_7DC );
        return;
    }

    target = (TARGET *)work->field_7DC;

    if ( target->damaged & TARGET_POWER )
    {
        if ( !( work->field_850 & 1 ) )
        {
        if ( target->a_mode == 3 )
        {
            target->vital -= 9;

            if ( (short)target->vital <= 0 )
            {
                work->field_854 = s07b_800C714C;
            }
            else if ( target->faint <= 0 )
            {
                work->field_854 = s07b_800C61D8;
            }
            else
            {
                work->field_854 = s07b_800C60F0;
            }

            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            do
            {
                GM_SeSet( &work->control, 0x34 );
            } while ( 0 );
            GM_SeSet( &work->control, 0x8A );
        }
        else if ( target->a_mode == 4 )
        {
            target->vital -= 0xE;
            work->field_864 = *(SVECTOR *)&target->force;
            work->field_854 = s07b_800C627C;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_SeSet( &work->control, 0x35 );
            GM_SeSet( &work->control, 0x8B );
        }
        else if ( target->a_mode == 1 )
        {
            if ( (short)target->vital <= 0 )
            {
                work->field_854 = s07b_800C714C;
            }
            else if ( target->faint <= 0 )
            {
                work->field_854 = s07b_800C61D8;
            }
            else
            {
                work->field_854 = s07b_800C60F0;
            }

            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            do
            {
                s07b_800C4F50( work, 6 );
            } while ( 0 );
            GM_SeSet( &work->control, 0x8A );
        }
        else
        {
            work->field_864 = *(SVECTOR *)&target->force;
            work->field_854 = s07b_800C627C;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            s07b_800C4F50( work, 6 );
        }

        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }

        GM_VoxInit();
        ((TARGET *)work->field_7DC)->class &= ~TARGET_DOWN;
        }
        else
        {
            if ( target->damage > 0 )
            {
                s07b_800C4F50( work, 6 );
            }

            GM_SeSet( &work->control, 0x8A );

            if ( (short)target->vital <= 0 && linkvarbuf[ 0xB ] != 0 )
            {
                GM_VoxInit();
                work->field_84C |= 8;

                if ( work->field_840 < 2 || work->field_840 == 4 )
                {
                    GM_VoxQueueDelay( work->field_8E4[ GV_RandU( 8 ) % 3 + 0xB ], 4 );
                }
                else
                {
                    s07b_800C52B8( work );
                }

                work->field_854 = s07b_800C73F0;
                work->field_860 = 0;
                work->field_8C6 = 0;
                work->field_8C4 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                goto tail;
            }

            GM_VoxInit();
            ((TARGET *)work->field_7DC)->class &= ~TARGET_DOWN;
        }

    tail:
        work->field_84C &= ~0x10;
        GM_ConfigMotionAdjust( &work->body, 0 );

        for ( i = 0; i < 0x10; i++ )
        {
            work->adjust[ i ] = *(SVECTOR *)&DG_ZeroVector;
        }

        s07b_800C5554( (CONTROL *)target );
        work->field_850 &= ~4;

        if ( target->vital <= 0 )
        {
            s07b_800C5490();
        }
    }
    else if ( target->damaged & TARGET_CAPTURE )
    {
        if ( target->a_mode == 0x24 )
        {
            work->field_854 = s07b_800C63F4;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            s07b_800C5554( (CONTROL *)target );
        }
        else if ( !( work->field_850 & 4 ) )
        {
            work->field_850 |= 4;
            GM_VoxInit();
            ((TARGET *)work->field_7DC)->captured = 1;
            work->field_82C = 0;
            work->field_854 = s07b_800C6B8C;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }

        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
    }
    else if ( ( GM_GameStatus & STATE_STUN ) && !( work->field_850 & 1 ) )
    {
        s07b_800C5554( (CONTROL *)target );
        GM_VoxInit();
        GM_SeSet( &work->control, 0x8A );
        work->field_854 = s07b_800C6538;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;

        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
    }
}
void s07b_800C5B14( Work *work, int a1 )
{
    SVECTOR diff;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR vec;
    SVECTOR *adj;
    int ang;

    p1.vx = GM_PlayerBody->objs->objs[ 5 ].world.t[ 0 ];
    p1.vy = GM_PlayerBody->objs->objs[ 5 ].world.t[ 1 ];
    p1.vz = GM_PlayerBody->objs->objs[ 5 ].world.t[ 2 ];
    p2.vx = work->body.objs->objs[ 5 ].world.t[ 0 ];
    p2.vy = work->body.objs->objs[ 5 ].world.t[ 1 ];
    p2.vz = work->body.objs->objs[ 5 ].world.t[ 2 ];
    GV_SubVec3( &p1, &p2, &diff );
    vec.vz = SquareRoot0( diff.vx * diff.vx + diff.vz * diff.vz );
    vec.vx = diff.vy;
    ang = -GV_VecDir2( &vec );
    if ( ang < -0x800 )
    {
        ang += 0x1000;
    }
    adj = work->adjust;
    adj[ 6 ].vx = GV_NearExp4( adj[ 6 ].vx, ang );
    if ( a1 != 0 )
    {
        p2.vx = work->body.objs->objs[ 2 ].world.t[ 0 ];
        p2.vy = work->body.objs->objs[ 2 ].world.t[ 1 ];
        p2.vz = work->body.objs->objs[ 2 ].world.t[ 2 ];
        GV_SubVec3( &p1, &p2, &diff );
        vec.vz = SquareRoot0( diff.vx * diff.vx + diff.vz * diff.vz );
        vec.vx = diff.vy;
        ang = -GV_VecDir2( &vec );
        if ( ang < -0x800 )
        {
            ang += 0x1000;
        }
        adj[ 2 ].vx = GV_NearExp4( adj[ 2 ].vx, ang );
        adj[ 7 ].vx = GV_NearExp4( adj[ 7 ].vx, ang );
    }
}
void s07b_800C5DC4( Work *work, int a1 );

void s07b_800C5CFC( Work *work, int a1 )
{
    int action;
    u_long mask;

    if ( a1 == 0 )
    {
        if ( work->body.action != 0 )
        {
            GM_ConfigObjectAction( &work->body, 0, 0, 4 );
        }
        action = 2;
        mask = 0x3FE;
        if ( work->body.action2 != action )
        {
            GM_ConfigObjectOverride( &work->body, action, 0, 4, mask );
        }
        work->field_83A = 1;
        GM_ConfigMotionAdjust( &work->body, work->adjust );
    }
    s07b_800C4854( work );
    work->control.turn.vy = GV_VecDir2( &work->field_870 );
    if ( a1 == 0x64 )
    {
        work->field_854 = s07b_800C5DC4;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800C7F48( Work *work, int a1 );
void s07b_800C6000( Work *work, int a1 );

void s07b_800C5DC4( Work *work, int a1 )
{
    int action;
    u_long mask;
    int state;
    int i;

    if ( a1 == 0 )
    {
        if ( work->body.action != 0 )
        {
            GM_ConfigObjectAction( &work->body, 0, 0, 4 );
        }
        action = 2;
        mask = 0x3FE;
        if ( work->body.action2 != action )
        {
            GM_ConfigObjectOverride( &work->body, action, 0, 4, mask );
        }
        work->field_83A = 1;
        GM_ConfigMotionAdjust( &work->body, work->adjust );
    }
    s07b_800C4854( work );
    if ( work->field_878 >= 0xBB9 )
    {
        work->field_854 = s07b_800C7F48;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        GM_ConfigMotionAdjust( &work->body, 0 );
        for ( i = 0; i < 16; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
        return;
    }
    if ( work->field_838 == 0 )
    {
        work->field_854 = s07b_800C6000;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }
    s07b_800C5B14( work, 1 );
    state = 1;
    if ( work->field_83A == 1 )
    {
        work->field_8C4++;
        if ( (short)work->field_8C4 >= 0x21 )
        {
            int a;
            u_long m;

            a = 3;
            m = 0x3FE;
            if ( work->body.action2 != a )
            {
                GM_ConfigObjectOverride( &work->body, a, 0, 4, m );
            }
            state = 3;
            work->field_83A = 2;
            work->field_8C4 = 0;
            work->field_838--;
        }
    }
    else
    {
        if ( work->body.time2 != 0 )
        {
            int a;
            u_long m;

            a = 2;
            m = 0x3FE;
            if ( work->body.action2 != a )
            {
                GM_ConfigObjectOverride( &work->body, a, 0, 4, m );
            }
            work->field_83A = 1;
            work->field_8C4 = 0;
        }
    }
    work->field_834 = state;
    work->control.turn.vy = GV_VecDir2( &work->field_870 );
}
void s07b_800C6000( Work *work, int a1 )
{
    int action;
    u_long mask;
    int i;

    if ( a1 == 0 )
    {
        action = 4;
        mask = 0xFFFF;
        if ( work->body.action2 != action )
        {
            GM_ConfigObjectOverride( &work->body, action, 0, 4, mask );
        }
        GM_ConfigMotionAdjust( &work->body, 0 );
        for ( i = 0; i < 16; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
        work->field_838 = 7;
    }
    if ( a1 == 0x7E )
    {
        GM_SeSetMode( &work->control.mov, 0x2F, 1 );
    }
    if ( work->body.time2 != 0 )
    {
        work->field_854 = s07b_800C5DC4;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800C7F48( Work *work, int a1 );
void s07b_800C8510( Work *work, int a1 );
void s07b_800C7D88( Work *work, int a1 );
void s07b_800C8140( Work *work, int a1 );

void s07b_800C60F0( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( GV_Time & 1 )
        {
            a1 = 5;
        }
        else
        {
            a1 = 6;
        }
        work->body.action = -1;
        if ( a1 != -1 )
        {
            GM_ConfigObjectAction( &work->body, a1, 0, 4 );
        }
    }
    if ( work->body.is_end )
    {
        switch ( work->field_844 )
        {
        case 0:
        case 1:
            work->field_854 = s07b_800C8510;
            break;

        case 4:
            work->field_854 = s07b_800C7F48;
            break;

        case 6:
            work->field_854 = s07b_800C8140;
            break;

        default:
            work->field_854 = s07b_800C7D88;
            break;
        }
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800C6634( Work *work, int a1 );

void s07b_800C61D8( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        s07b_800C54C0( work, 0 );
        if ( work->body.action != 7 )
        {
            GM_ConfigObjectAction( &work->body, 7, 0, 4 );
        }
    }
    if ( a1 == 0x24 )
    {
        GM_SeSetMode( &work->control.mov, 0x33, 1 );
    }
    if ( work->body.is_end )
    {
        work->field_8C8 = 3;
        work->field_854 = s07b_800C6634;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800C627C( Work *work, int a1 )
{
    int angle;

    if ( a1 == 0 )
    {
        if ( work->body.action != 9 )
        {
            GM_ConfigObjectAction( &work->body, 9, 0, 4 );
        }
        angle = GV_VecDir2( &work->field_864 ) + 0x800;
        work->control.turn.vy = angle;
        work->control.rot.vy = angle;
        s07b_800C54C0( work, 0 );
        GM_SeSetMode( &work->control.mov, 0x8B, 1 );
        if ( ((TARGET *)work->field_7DC)->vital <= 0 )
        {
            work->field_84C |= 8;
            if ( work->field_840 >= 2 && work->field_840 < 4 )
            {
                s07b_800C52B8( work );
            }
        }
    }
    if ( work->body.is_end )
    {
        work->field_854 = s07b_800C6634;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_8C8 = 1;
        return;
    }
    if ( work->control.height < 0x1F4 )
    {
        work->field_86E = 1;
        ((TARGET *)work->field_7DC)->class |= TARGET_DOWN;
    }
    if ( a1 == 0x10 )
    {
        GM_SeSetMode( &work->control.mov, 0x33, 1 );
    }
    if ( a1 >= 0x11 )
    {
        GV_NearExp8V( &work->field_864, &DG_ZeroVector, 3 );
    }
    work->control.step.vx += work->field_864.vx;
    work->control.step.vz += work->field_864.vz;
}
void s07b_800C63F4( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 0xD )
        {
            GM_ConfigObjectAction( &work->body, 0xD, 0, 4 );
        }
        work->control.turn.vy = GM_PlayerControl->turn.vy + 0x800;
        s07b_800C54C0( work, 0 );
    }
    if ( work->control.height < 0x1F4 )
    {
        work->field_86E = 1;
        ((TARGET *)work->field_7DC)->class |= TARGET_DOWN;
    }
    if ( a1 == 0x14 )
    {
        GM_SeSetMode( &work->control.mov, 0x33, 1 );
        if ( ((TARGET *)work->field_7DC)->vital <= 0 )
        {
            work->field_84C |= 8;
            if ( work->field_840 >= 2 && work->field_840 < 4 )
            {
                s07b_800C52B8( work );
            }
            else
            {
                GM_SeSetMode( &work->control.mov, 0x8B, 1 );
            }
        }
        else
        {
            GM_SeSetMode( &work->control.mov, 0x8A, 1 );
        }
    }
    if ( work->body.is_end )
    {
        work->field_854 = s07b_800C6634;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_8C8 = 2;
    }
}
void s07b_800C6538( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 0x1E )
        {
            GM_ConfigObjectAction( &work->body, 0x1E, 0, 4 );
        }
        s07b_800C54C0( work, 0 );
    }
    if ( work->control.height < 0x1F4 )
    {
        work->field_86E = 1;
        ((TARGET *)work->field_7DC)->class |= TARGET_DOWN;
    }
    if ( work->body.is_end )
    {
        work->field_854 = s07b_800C6634;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_8C8 = 1;
        ((TARGET *)work->field_7DC)->faint = 0;
        return;
    }
    if ( a1 == 0x35 )
    {
        GM_SeSetMode( &work->control.mov, 0x51, 1 );
    }
    if ( a1 == 0x4B )
    {
        GM_SeSetMode( &work->control.mov, 0x33, 1 );
    }
}
void s07b_800C6634( Work *work, int a1 )
{
    extern void AN_Piyopiyo( SVECTOR *pos );
    extern void s07b_800C6964( Work *work, int a1 );
    extern void s07b_800C73F0( Work *work, int a1 );
    SVECTOR pos;
    int se;

    if ( a1 != 0 )
    {
        goto a1block;
    }
    s07b_800C54C0( work, 0 );
    if ( ( *(u_char *)( (char *)&work->field_84C + 1 ) & 1 ) || work->field_844 == 6 )
    {
        s07b_dword_800E5BC0++;
    }
    work->field_850 |= 1;
    work->field_84C |= 4;
    switch ( work->field_8C8 )
    {
    case 1:
        se = 0xA;
        break;

    case 2:
        se = 0xE;
        break;

    default:
        se = 8;
        work->field_8C8 = 2;
        break;
    }
    if ( work->field_840 == 3 )
    {
        s07b_800C54C0( work, 0 );
    }
    if ( work->body.action != se )
    {
        GM_ConfigObjectAction( &work->body, se, 0, 4 );
    }
    if ( ((TARGET *)work->field_7DC)->faint > 0 )
    {
        goto faint;
    }
    ((TARGET *)work->field_7DC)->faint = ( work->field_840 == 3 ) ? 0xC : 0x14;
    if ( work->field_840 < 2 || work->field_840 == 4 )
    {
        work->field_8C4 = 0x3C;
    }
    else if ( ((TARGET *)work->field_7DC)->vital > 0 )
    {
        pos.vx = *(u_short *)&work->body.objs->objs[ 6 ].world.t[ 0 ];
        pos.vy = *(u_short *)&work->body.objs->objs[ 6 ].world.t[ 1 ];
        pos.vz = *(u_short *)&work->body.objs->objs[ 6 ].world.t[ 2 ];
        AN_Piyopiyo( &pos );
        work->field_8C4 = 0xA0;
    }
    work->field_84C |= 0x1000;
    if ( ((TARGET *)work->field_7DC)->vital <= 0 )
    {
        goto damage;
    }
    if ( work->field_840 == 2 || work->field_840 == 3 )
    {
        GM_SeSetMode( &work->control, 0x8C, 1 );
    }
    goto vital2;
faint:
    work->field_8C4 = 4;
vital2:
    if ( ((TARGET *)work->field_7DC)->vital > 0 )
    {
        goto a1block;
    }
damage:
    work->field_84C |= 8;
    if ( work->field_840 < 2 || work->field_840 == 4 )
    {
        GM_VoxInit();
        if ( linkvarbuf[ 0xB ] )
        {
            GM_VoxQueueDelay( work->field_8E4[ GV_RandU( 8 ) % 3 + 0xB ], 4 );
        }
    }
    work->field_854 = s07b_800C73F0;
    work->field_860 = 0;
    work->field_8C6 = 0;
    work->field_8C4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    return;
a1block:
    if ( work->field_844 == 6 && ( work->field_84C & 0x1000 ) )
    {
        work->field_84C |= 0x800;
    }
    else
    {
        if ( a1 < work->field_8C4 )
        {
            return;
        }
        work->field_854 = s07b_800C6964;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_850 &= ~1;
        work->field_84C &= ~0x1000;
    }
}
void s07b_800C6964( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        s07b_800C54E8( work );
        if ( work->field_8C8 == 1 )
        {
            a1 = 0x13;
        }
        else
        {
            a1 = 0x14;
        }
        if ( work->body.action != a1 )
        {
            GM_ConfigObjectAction( &work->body, a1, 0, 4 );
        }
    }
    if ( work->control.height >= 0x1F5 )
    {
        work->field_86E = 0;
    }
    if ( work->body.is_end )
    {
        work->field_84C &= ~0x4;
        work->field_8C8 = 0;
        if ( work->field_840 == 3 )
        {
            s07b_800C54E8( work );
        }
        ((TARGET *)work->field_7DC)->class &= ~TARGET_DOWN;
        switch ( work->field_844 )
        {
        case 0:
        case 1:
            work->field_854 = s07b_800C8510;
            break;

        case 4:
            work->field_854 = s07b_800C7F48;
            break;

        case 6:
            work->field_854 = s07b_800C8140;
            break;

        default:
            work->field_854 = s07b_800C7D88;
            break;
        }
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800C6C5C( Work *work, int a1 );
void s07b_800C6D80( Work *work, int a1 );
void s07b_800C6E54( Work *work, int a1 );
void s07b_800C7040( Work *work, int a1 );

int s07b_800C6AA4( Work *work, int a1 )
{
    TARGET *target;
    int event;

    target = (TARGET *)work->field_7DC;

    if ( !( target->damaged & TARGET_CAPTURE ) )
    {
        target->captured = 0;
        s07b_800C5554( work->field_7DC );
        work->field_854 = s07b_800C6C5C;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    event = GM_PlayerAction;
    if ( event == a1 )
    {
        return 0;
    }

    switch ( event )
    {
    case 0x26:
        work->field_854 = s07b_800C6D80;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;

    case 0x27:
        work->field_854 = s07b_800C6E54;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;

    case 0xD:
        work->field_854 = s07b_800C7040;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    return 0;
}
void s07b_800C6B8C( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 0xF )
        {
            GM_ConfigObjectAction( &work->body, 0xF, 0, 4 );
        }
        work->control.turn.vy = GM_PlayerControl->turn.vy;
        GM_SeSetMode( &work->control.mov, 0xBE, 1 );
    }
    work->field_82C++;
    if ( work->field_82C >= 0x33 )
    {
        if ( work->body.action != 0x23 )
        {
            GM_ConfigObjectAction( &work->body, 0x23, 0, 4 );
        }
        if ( ( work->field_82C & 7 ) == 0 )
        {
            NewPadVibration( (unsigned char *)&s07b_dword_800C3304, 2 );
        }
    }
    s07b_800C6AA4( work, -1 );
}
void s07b_800C6C5C( Work *work, int a1 )
{
    SVECTOR rot;

    if ( a1 == 0 )
    {
        ((TARGET *)work->field_7DC)->class |= TARGET_DOWN;
        if ( work->body.action != 0x12 )
        {
            GM_ConfigObjectAction( &work->body, 0x12, 0, 4 );
        }
        s07b_800C54C0( work, 0 );
    }
    if ( a1 == 0xA )
    {
        GM_SeSetMode( &work->control.mov, 0x51, 1 );
    }
    if ( a1 == 0x22 )
    {
        GM_SeSetMode( &work->control.mov, 0x33, 1 );
    }
    if ( work->control.height < 0x1F4 )
    {
        work->field_86E = 1;
    }
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = 0x10;
    DG_RotVector( &rot, &work->control.step, 1 );
    if ( work->body.is_end )
    {
        work->field_8C8 = 2;
        work->field_854 = s07b_800C6634;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_850 &= ~0x4;
    }
}
void s07b_800C6B8C( Work *work, int a1 );
void s07b_800C6E54( Work *work, int a1 );

void s07b_800C6D80( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 0x10 )
        {
            GM_ConfigObjectAction( &work->body, 0x10, 0, 4 );
        }
        GM_SeSetMode( &work->control.mov, 0xBE, 1 );
        work->field_82C = 0;
    }
    if ( work->body.is_end )
    {
        if ( ((TARGET *)work->field_7DC)->vital <= 0 )
        {
            s07b_800C5490();
            work->field_854 = s07b_800C6E54;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }
        work->field_854 = s07b_800C6B8C;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    s07b_800C6AA4( work, 0x26 );
}
void s07b_800C52B8( Work *work );
void s07b_800C73F0( Work *work, int a1 );

void s07b_800C6E54( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 0x11 )
        {
            GM_ConfigObjectAction( &work->body, 0x11, 0, 4 );
        }
        ((TARGET *)work->field_7DC)->vital = 0;
        ((TARGET *)work->field_7DC)->damage = 0;
        ((TARGET *)work->field_7DC)->captured = 0;
        s07b_800C5554( work->field_7DC );
        ((TARGET *)work->field_7DC)->class |= TARGET_DOWN;
        GM_GameStatus |= 0x10000000;
        work->field_84C |= 8;
        s07b_800C5490();
        GM_SeSetMode( &work->control.mov, 0xBF, 1 );
        if ( work->field_840 >= 2 && work->field_840 < 4 )
        {
            GM_VoxQueueDelay( work->field_8E4[ 13 ], 4 );
        }
    }
    if ( a1 == 0x3A )
    {
        GM_SeSetMode( &work->control.mov, 0x51, 1 );
    }
    if ( a1 == 0x47 )
    {
        GM_SeSetMode( &work->control.mov, 0x33, 1 );
    }
    if ( a1 >= 0x31 && a1 < 0x3C )
    {
        SVECTOR local;

        local.vy = 0;
        local.vx = 0;
        local.vz = 0x60;
        DG_RotVector( &local, &work->control.step, 1 );
    }
    if ( work->control.height < 0x1F4 )
    {
        work->field_86E = 1;
    }
    if ( work->body.is_end )
    {
        if ( work->body.action != 0xE )
        {
            GM_ConfigObjectAction( &work->body, 0xE, 0, 4 );
        }
        work->field_86E = 1;
        work->field_854 = s07b_800C73F0;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_850 &= ~0x4;
        if ( work->field_840 < 2 || work->field_840 == 4 )
        {
            s07b_800C52B8( work );
        }
    }
}
void s07b_800C7040( Work *work, int a1 )
{
    SVECTOR local;
    MATRIX mtx;

    if ( a1 == 0 )
    {
        if ( work->body.action != 0xF )
        {
            GM_ConfigObjectAction( &work->body, 0xF, 0, 4 );
        }
    }
    work->field_82C++;
    if ( work->field_82C >= 0x33 )
    {
        if ( work->body.action != 0x23 )
        {
            GM_ConfigObjectAction( &work->body, 0x23, 0, 4 );
        }
        if ( ( work->field_82C & 7 ) == 0 )
        {
            NewPadVibration( (unsigned char *)&s07b_dword_800C3304, 2 );
        }
    }
    if ( s07b_800C6AA4( work, 0xD ) == 0 )
    {
        work->control.turn.vy = GM_PlayerControl->turn.vy;
        DG_SetPos2( (SVECTOR *)GM_PlayerControl, &GM_PlayerControl->rot );
        DG_MovePos( (SVECTOR *)&s07b_dword_800C3320 );
        ReadRotMatrix( &mtx );
        local.vx = mtx.t[ 0 ];
        local.vy = mtx.t[ 1 ];
        local.vz = mtx.t[ 2 ];
        GV_SubVec3( &local, &work->control.mov, &work->control.step );
    }
}
extern u_short GM_ItemTypes[];
extern u_short GM_WeaponTypes[];
void s07b_800C51DC( Work *work );

void s07b_800C714C( Work *work, int a1 )
{
    SVECTOR rot;

    if ( a1 == 0 )
    {
        GM_SeSetMode( &work->control.mov, 0x8B, 1 );
        if ( work->body.action != 0x20 )
        {
            GM_ConfigObjectAction( &work->body, 0x20, 0, 4 );
        }
        work->field_84C |= 0xC;
        s07b_800C54C0( work, 0 );
        GM_GameStatus |= 0x10000000;
        s07b_800C52B8( work );
        if ( linkvarbuf[ 0xB ] )
        {
            if ( GM_ItemTypes[ linkvarbuf[ 0xF ] + 1 ] & 2 )
            {
                linkvarbuf[ 0xF ] = -1;
            }
            if ( GM_WeaponTypes[ linkvarbuf[ 0xE ] + 1 ] & 0x200 )
            {
                linkvarbuf[ 0xE ] = -1;
            }
            GCL_ExecProc( work->field_930[ 8 ], 0 );
            GCL_ExecProc( work->field_930[ 7 ], 0 );
        }
        GM_ConfigMotionAdjust( &work->body, work->adjust );
        s07b_800C4854( work );
        if ( !( GM_PlayerStatus & 0x340 ) )
        {
            GM_PlayerControl->turn.vy = GV_VecDir2( &work->field_870 ) + 0x800;
        }
    }
    sna_act_helper2_helper2_80033054( work->control.name, &work->adjust[ 6 ] );
    if ( GM_Camera.first_person == 0 )
    {
        if ( linkvarbuf[ 0xB ] )
        {
            GM_SnakeCamera.position = work->control.mov;
            GM_CameraSetTrack( 0x9C4 );
            rot.vx = 0x280;
            rot.vy = 0x800;
            rot.vz = 0;
            if ( work->control.mov.vz >= 0x2711 )
            {
                rot.vy = 0;
            }
            GM_CameraSetRotation( &rot );
        }
    }
    if ( a1 == 0x35 )
    {
        GM_SeSetMode( &work->control.mov, 0x51, 1 );
    }
    if ( a1 == 0x46 )
    {
        GM_SeSetMode( &work->control.mov, 0x33, 1 );
    }
    switch ( work->field_8C4 )
    {
    case 0:
        if ( work->body.is_end )
        {
            work->field_198 = 0;
            work->field_86E = 1;
            work->field_8C4++;
        }
        break;

    case 1:
        if ( GM_GameOverTimer == -2 )
        {
            GM_GameOverTimer = 0;
            s07b_800C51DC( work );
            s07b_800C50D8( work );
            GM_GameOver();
            work->field_8C4++;
        }
        break;
    }
}
void s07b_800C73F0( Work *work, int a1 )
{
    SVECTOR rot;

    if ( a1 == 0 )
    {
        work->field_84C |= 0xC;
        s07b_800C54C0( work, 0 );
        GM_GameStatus |= 0x10000000;
        if ( linkvarbuf[ 0xB ] )
        {
            if ( GM_ItemTypes[ linkvarbuf[ 0xF ] + 1 ] & 2 )
            {
                linkvarbuf[ 0xF ] = -1;
            }
            if ( GM_WeaponTypes[ linkvarbuf[ 0xE ] + 1 ] & 0x200 )
            {
                linkvarbuf[ 0xE ] = -1;
            }
            GCL_ExecProc( work->field_930[ 7 ], 0 );
            GCL_ExecProc( work->field_930[ 8 ], 0 );
        }
        GM_ConfigMotionAdjust( &work->body, work->adjust );
        s07b_800C4854( work );
        if ( !( GM_PlayerStatus & 0x340 ) )
        {
            GM_PlayerControl->turn.vy = GV_VecDir2( &work->field_870 ) + 0x800;
        }
    }
    sna_act_helper2_helper2_80033054( work->control.name, &work->adjust[ 6 ] );
    if ( GM_Camera.first_person == 0 && linkvarbuf[ 0xB ] )
    {
        GM_SnakeCamera.position = work->control.mov;
        GM_CameraSetTrack( 0x9C4 );
        rot.vx = 0x280;
        rot.vy = 0x800;
        rot.vz = 0;
        if ( work->control.mov.vz >= 0x2711 )
        {
            rot.vy = 0;
        }
        GM_CameraSetRotation( &rot );
    }
    if ( work->field_8C4 == 0 )
    {
        work->field_8C6++;
        if ( (short)work->field_8C6 >= 0x41 && GM_GameOverTimer == -2 )
        {
            s07b_800C51DC( work );
            s07b_800C50D8( work );
            GM_GameOverTimer = 0;
            GM_GameOver();
            work->field_8C4 = 1;
        }
    }
}
void s07b_800C7604( Work *work )
{
    int max;
    int vital;
    int diff;

    if ( work->field_850 & 0x400 )
    {
        vital = *(short *)&work->field_7DC[ 0x13 ];
        if ( vital < 0 )
        {
            vital = 0;
        }
        max = work->field_8A8;
        if ( max < vital )
        {
            max = vital;
        }
        MENU_DrawBar2( work->field_8B0, max, vital, GM_SnakeMaxHealth, &work->field_89C );
        diff = max - vital;
        if ( diff > 0 )
        {
            if ( diff >= 0x40 )
            {
                work->field_8A8 -= 0x40;
            }
            else
            {
                work->field_8A8 -= diff;
            }
        }
    }
}
int s07b_800C76C8( Work *work )
{
    char *p;

    if ( GCL_GetOption( 'h' ) )
    {
        work->field_8AC = GCL_StrToInt( GCL_NextStr() );
        work->field_8B0 = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->field_8AC = 0x10;
        work->field_8B0 = 0x28;
    }
    work->field_8A8 = ((TARGET *)work->field_7DC)->vital;
    *(Name6 *)s07b_dword_800E5BA0 = *(Name6 *)s07b_dword_800E4BA0;
    work->field_89C.name = s07b_dword_800E5BA0;
    p = (char *)work + 0x89C;
    p[ 4 ] = 0x1F;
    p[ 5 ] = 0xBF;
    p[ 6 ] = 0x5F;
    p[ 7 ] = 0x1F;
    p[ 8 ] = 0xBF;
    p[ 9 ] = 0x5F;
    *(short *)( p + 0xA ) = 1;
    return 0;
}
void s07b_800C7AA8( Work *work, int a1 );

void s07b_800C77A8( Work *work, int a1 )
{
    int i;
    int offset;
    int mask1;
    int mask2;

    if ( a1 == 0 )
    {
        offset = GV_RandU( 16 ) % 3;
        if ( work->body.action != 0x1A )
        {
            GM_ConfigObjectAction( &work->body, 0x1A, 0, 4 );
        }
        work->field_8D0 = work->field_8E4[ offset ];
        GM_VoxInit();
        if ( linkvarbuf[ 0xB ] )
        {
            GM_VoxQueueDelay( work->field_8E4[ offset ], 4 );
        }
        GM_ConfigMotionAdjust( &work->body, work->adjust );
    }
    sna_act_helper2_helper2_80033054( work->control.name, &work->adjust[ 6 ] );
    if ( GM_VoxCodeEnd( work->field_8D0 ) != 0 )
    {
        switch ( work->field_844 )
        {
        case 0:
        case 2:
            work->field_854 = s07b_800C7D88;
            break;

        case 1:
            work->field_854 = s07b_800C7AA8;
            break;

        default:
            work->field_854 = s07b_800C7AA8;
            break;
        }
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        do
        {
            mask1 = 0xFFFDFFFF;
            work->field_850 &= mask1;
            s07b_800C54E8( work );
        } while ( 0 );
        mask2 = 0xEFFFFFFF;
        GM_GameStatus &= mask2;
        GM_ConfigMotionAdjust( &work->body, 0 );
        for ( i = 0; i < 16; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
    }
    s07b_800C4854( work );
    s07b_800C4E90( work );
}
void s07b_800C7D88( Work *work, int a1 );
void s07b_800C4E90( Work *work );
void sna_act_helper2_helper2_80033054( int id, SVECTOR *vec );

void s07b_800C796C( Work *work, int a1 )
{
    int i;

    if ( a1 == 0 )
    {
        GV_RandU( 16 );
        if ( work->body.action != 0x1A )
        {
            GM_ConfigObjectAction( &work->body, 0x1A, 0, 4 );
        }
        work->field_8D0 = work->field_92C;
        GM_VoxInit();
        if ( linkvarbuf[ 0xB ] )
        {
            GM_VoxQueueDelay( work->field_92C, 4 );
        }
        GM_ConfigMotionAdjust( &work->body, work->adjust );
    }
    sna_act_helper2_helper2_80033054( work->control.name, &work->adjust[ 6 ] );
    if ( GM_VoxCodeEnd( work->field_8D0 ) != 0 )
    {
        work->field_854 = s07b_800C7D88;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800C54E8( work );
        GM_GameStatus &= 0xEFFFFFFF;
        GM_ConfigMotionAdjust( &work->body, 0 );
        for ( i = 0; i < 16; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
    }
    s07b_800C4854( work );
    s07b_800C4E90( work );
}
void s07b_800C7AA8( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 0x19 )
        {
            GM_ConfigObjectAction( &work->body, 0x19, 0, 4 );
        }
        NavigateSetTarget( &work->navi, work->control.map->hzd, &work->field_8D4 );
        if ( work->field_8CC == 0 )
        {
            GCL_ExecProc( work->field_930[ 1 ], 0 );
        }
    }
    s07b_800C4854( work );
    switch ( work->field_8C4 )
    {
    case 0:
        if ( !( GM_PlayerStatus & 0x2204 ) && work->field_8CC == 0
             && GM_PlayerPosition.vz > work->control.mov.vz )
        {
            SVECTOR local;
            int vx;
            int vz;

            local = work->field_870;
            vx = local.vx;
            vz = local.vz;
            local.vx = -vx;
            local.vz = -vz;
            GM_PlayerControl->turn.vy = GV_VecDir2( &local );
        }
        GM_ZoneNavi( &work->navi, &work->control.mov );
        if ( NavigateGetTargetDist( &work->navi, &work->control.mov ) < 0x1F4 )
        {
            work->field_8C4 = 1;
            GM_GameStatus &= 0xEFFFFFFF;
            s07b_800C54E8( work );
            if ( work->body.action != 0x18 )
            {
                GM_ConfigObjectAction( &work->body, 0x18, 0, 4 );
            }
            work->field_8CC = 1;
        }
        break;

    case 1:
        s07b_800C4E90( work );
        break;
    }
}
void s07b_800C7C64( Work *work, int a1 )
{
    int level;

    if ( a1 == 0 )
    {
        level = (short)work->field_8BE;
        if ( work->body.action != 0x18 )
        {
            GM_ConfigObjectAction( &work->body, 0x18, 0, 4 );
        }
        GM_ConfigMotionAdjust( &work->body, work->adjust );
        GM_VoxInit();
        if ( linkvarbuf[ 0xB ] )
        {
            GM_VoxQueueDelay( work->field_8E4[ level + 0xE ], 4 );
        }
    }
    sna_act_helper2_helper2_80033054( work->control.name, &work->adjust[ 6 ] );
    s07b_800C4854( work );
    s07b_800C4E90( work );
    if ( work->field_8C4 == 0 )
    {
        if ( a1 >= 5 && GM_StreamStatus() == 2 )
        {
            work->field_8C4 = 1;
        }
        if ( work->field_8C4 == 0 )
        {
            return;
        }
    }
    if ( GM_StreamStatus() != 2 )
    {
        work->field_854 = s07b_800C7D88;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800C7D88( Work *work, int a1 );
void s07b_800C7E98( Work *work, int a1 );

void s07b_800C7D88( Work *work, int a1 )
{
    int i;

    if ( a1 == 0 )
    {
        if ( work->body.action != 0x18 )
        {
            GM_ConfigObjectAction( &work->body, 0x18, 0, 4 );
        }
        GM_ConfigMotionAdjust( &work->body, work->adjust );
    }
    s07b_800C4854( work );
    if ( work->field_878 >= 0xBB9 )
    {
        work->field_8C4++;
        if ( (short)work->field_8C4 >= 5 )
        {
            GM_ConfigMotionAdjust( &work->body, 0 );
            for ( i = 0; i < 16; i++ )
            {
                work->adjust[ i ] = DG_ZeroVector;
            }
            work->field_854 = s07b_800C7E98;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }
    }
    else
    {
        work->field_8C4 = 0;
    }
    s07b_800C4E90( work );
    s07b_800C53A0( work );
}
void s07b_800C4854( Work *work );
void s07b_800C7D88( Work *work, int a1 );

void s07b_800C7E98( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 0x19 )
        {
            GM_ConfigObjectAction( &work->body, 0x19, 0, 4 );
        }
        work->navi.target_next = -1;
    }
    if ( work->field_878 < 0x7D1 )
    {
        work->field_854 = s07b_800C7D88;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else
    {
        s07b_800C4854( work );
        NavigateSetTargetPlayer( &work->navi );
        GM_ZoneNavi( &work->navi, &work->control );
        s07b_800C4974( work );
    }
}
void s07b_800C7F48( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 1 )
        {
            GM_ConfigObjectAction( &work->body, 1, 0, 4 );
        }
        work->navi.target_next = -1;
    }
    s07b_800C4854( work );
    if ( work->field_878 < 0x7D1 )
    {
        if ( work->body.action != 0 )
        {
            GM_ConfigObjectAction( &work->body, 0, 0, 4 );
        }
        work->field_854 = s07b_800C5DC4;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }
    NavigateSetTargetPlayer( &work->navi );
    GM_ZoneNavi( &work->navi, &work->control.mov );
}
void s07b_800C8010( Work *work, int a1 )
{
    int action;

    if ( a1 == 0 )
    {
        int act;

        act = work->body.action;
        if ( act != 0xA && act != 0xE && act != 8 )
        {
            if ( act != 7 )
            {
                GM_ConfigObjectAction( &work->body, 7, 0, 4 );
            }
        }
        else
        {
            work->field_86E = 1;
            if ( act == 0xA )
            {
                work->field_8C8 = 1;
            }
            else
            {
                work->field_8C8 = 2;
            }
            work->field_84C |= 4;
        }
        s07b_800C54C0( work, 0 );
    }
    action = work->body.action;
    if ( action == 7 )
    {
        if ( a1 == 0x24 )
        {
            GM_SeSetMode( &work->control, 0x33, 1 );
        }
        if ( work->body.action == action && work->body.is_end != 0 )
        {
            work->field_86E = 1;
            work->field_8C8 = 2;
            work->field_84C |= 4;
            if ( work->body.action != 8 )
            {
                GM_ConfigObjectAction( &work->body, 8, 0, 4 );
            }
        }
    }
}
void s07b_800C8140( Work *work, int a1 )
{
    int i;

    if ( a1 == 0 )
    {
        work->field_850 &= ~1;

        if ( work->body.action != 0x15 )
        {
            GM_ConfigObjectAction( &work->body, 0x15, 0, 4 );
        }

        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }

        work->field_8C8 = 0;
        s07b_800C4E90( work );
    }

    switch ( work->field_8C4 )
    {
    case 0:
        if ( work->field_8C6 == 0x18 )
        {
            work->field_8C8++;

            if ( work->field_8C8 == 2 )
            {
                GM_SeSetMode( &work->control, 0x49, 1 );
                s07b_800C4FB8( work );
                s07b_800C4F50( work, 6 );

                i = linkvarbuf[ 1 ];
                if ( i < 0 )
                {
                    i = 0;
                }
                i++;
                work->field_7DC[ 0x13 ] -= i * 0x70;

                if ( (short)work->field_7DC[ 0x13 ] <= 0 )
                {
                    s07b_800C54C0( work, 0 );
                    GM_VoxInit();

                    if ( linkvarbuf[ 0xB ] != 0 )
                    {
                        GM_VoxQueueDelay( work->field_8E4[ 3 ], 4 );
                        GM_GameStatus |= 0x10000000;
                    }

                    GM_GameOverTimer = -2;
                }
                else
                {
                    GM_SeSetMode( &work->control, 0x8B, 1 );
                }

                work->field_8C4 = 1;
                work->field_8C8 = 0;

                if ( work->body.action != 0x16 )
                {
                    GM_ConfigObjectAction( &work->body, 0x16, 0, 4 );
                }
            }
        }

        if ( work->body.is_end != 0 )
        {
            work->field_8C6 = -1;
        }
        break;

    case 1:
        s07b_800C54C0( work, 0 );
        work->field_7DC[ 0 ] |= 0x20;
        work->field_8C4 = 2;
        break;

    case 2:
        if ( work->field_8C6 == 0x39 )
        {
            GM_SeSetMode( &work->control, 0x51, 1 );
        }

        if ( work->field_8C6 == 0x6C )
        {
            GM_SeSetMode( &work->control, 0x33, 1 );
        }

        if ( work->body.is_end != 0 )
        {
            work->field_84C |= 4;

            if ( work->body.action != 0x17 )
            {
                GM_ConfigObjectAction( &work->body, 0x17, 0, 4 );
            }

            if ( (short)work->field_7DC[ 0x13 ] <= 0 )
            {
                work->field_854 = s07b_800C73F0;
                work->field_860 = 0;
                work->field_8C6 = 0;
                work->field_8C4 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                return;
            }

            work->field_8C6 = -1;
            work->field_8C4 = 3;
        }
        break;

    case 3:
        if ( work->field_8C6 >= 0x41 )
        {
            if ( work->body.action != 0x13 )
            {
                GM_ConfigObjectAction( &work->body, 0x13, 0, 4 );
            }

            work->field_8C4 = 4;
        }
        break;

    case 4:
        if ( work->body.is_end != 0 )
        {
            s07b_800C4E90( work );
            s07b_800C54E8( work );
            work->field_84C &= ~4;
            work->field_7DC[ 0 ] &= ~0x20;
            work->field_850 &= ~4;
            work->field_8C6 = -1;

            if ( work->body.action != 0x15 )
            {
                GM_ConfigObjectAction( &work->body, 0x15, 0, 4 );
            }

            work->field_8C4 = 0;
        }
        break;
    }

    work->field_8C6++;
}

const char s07b_dword_800E4BC0[] = {0x0, 0x0, 0x0, 0x0};
void s07b_800C8140( Work *work, int a1 );
void s07b_800C8510( Work *work, int a1 )
{
    SVECTOR vec;
    TARGET target;
    int vx;
    int vz;
    int vy;
    int i;
    int mask;

    if ( a1 == 0 )
    {
        if ( (short)work->field_8BE >= 2 )
        {
            work->field_8BE -= 2;
        }
        else if ( (short)work->field_8BE == 1 )
        {
            work->field_8BE = 0;
        }

        work->field_8C0 = 0;

        if ( work->body.action != 0x19 )
        {
            GM_ConfigObjectAction( &work->body, 0x19, 0, 4 );
        }

        if ( GM_GameOverTimer != 0 || linkvarbuf[ 0xB ] == 0 )
        {
            work->field_854 = s07b_800C7D88;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }

        work->field_84C |= 0x10;
        s07b_800C5160( 0, 2 );
        GM_ConfigMotionAdjust( &work->body, work->adjust );
        work->navi.target_next = -1;
    }

    s07b_800C4854( work );
    GM_GameStatus |= 0x10000000;
    sna_act_helper2_helper2_80033054( work->control.name, &work->adjust[ 6 ] );

    switch ( work->field_8C4 )
    {
    case 0:
        NavigateSetTargetPlayer( &work->navi );
        GM_ZoneNavi( &work->navi, &work->control );

        if ( work->field_878 < 0x3E8 )
        {
            work->field_8C4++;
        }
        break;

    case 1:
        s07b_800C4E90( work );

        if ( !( GM_PlayerStatus & PLAYER_ACT_ONLY ) )
        {
            work->field_8C4++;
        }
        break;

    case 2:
        s07b_800C4E90( work );

        if ( work->field_8C6 < 0x66 )
        {
            vec = *(SVECTOR *)&work->field_870;
            vec.vx = -( vx = vec.vx );
            vec.vy = -( vy = vec.vy );
            vec.vz = -( vz = vec.vz );
            GM_PlayerControl->turn.vy = GV_VecDir2( &vec );
        }

        if ( work->body.action != 0x1C )
        {
            GM_ConfigObjectAction( &work->body, 0x1C, 0, 4 );
        }

        work->field_8C6++;

        if ( !( GM_PlayerStatus & ( PLAYER_INVINCIBLE | PLAYER_DAMAGED | PLAYER_DOWNED ) ) && linkvarbuf[ 0xB ] > 0 )
        {
            if ( work->field_8C6 == 0x64 )
            {
                GM_SeSetMode( &work->control, 0xBD, 1 );
            }

            if ( work->field_8C6 == 0x66 )
            {
                TARGET *t;

                t = &target;
                vec.vx = 0x7D0;
                vec.vy = 0x7D0;
                vec.vz = 0x7D0;
                GM_SetTarget( t, 4, 2, &vec );
                GM_SetPowerTarget( t, 3, 4, 0x10, 1, &DG_ZeroVector );
                GM_MoveTarget( t, &work->control );
                GM_PowerTarget( t );
                GM_SeSetMode( &work->control, 0xB0, 1 );

                if ( !sna_ration_available_8004FB4C() && linkvarbuf[ 0xB ] < 0x11 )
                {
                    GCL_ExecProc( work->field_930[ 9 ], 0 );
                }
            }
        }

        if ( work->body.is_end != 0 )
        {
            work->field_84C &= ~0x10;
            GM_VoxInit();
            GM_VoxQueueDelay( work->field_8E4[ GV_RandU( 8 ) % 2 + 9 ], 4 );

            if ( work->body.action != 0x18 )
            {
                GM_ConfigObjectAction( &work->body, 0x18, 0, 4 );
            }

            work->field_8C4++;
        }
        break;

    case 3:
        if ( GM_VoxEnd() == 0 )
        {
            break;
        }

        switch ( work->field_844 )
        {
        case 0:
        case 2:
            work->field_854 = s07b_800C7D88;
            break;

        case 1:
        default:
            work->field_854 = s07b_800C7AA8;
            break;
        }

        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        do
        {
            mask = 0xFFFDFFFF;
            work->field_850 &= mask;
            GM_ConfigMotionAdjust( &work->body, 0 );
        } while ( 0 );

        for ( i = 0; i < 0x10; i++ )
        {
            work->adjust[ i ] = *(SVECTOR *)&DG_ZeroVector;
        }

        GM_GameStatus &= 0xEFFFFFFF;
        break;
    }
}
extern u_short GM_ItemTypes[];
extern u_short GM_WeaponTypes[];

void s07b_800C89E0( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( GM_ItemTypes[ linkvarbuf[ 0xF ] + 1 ] & 2 )
        {
            linkvarbuf[ 0xF ] = -1;
        }
        if ( GM_WeaponTypes[ linkvarbuf[ 0xE ] + 1 ] & 0x200 )
        {
            linkvarbuf[ 0xE ] = -1;
        }
        GM_GameStatus |= 0x104A2000;
        s07b_800C54C0( work, 0 );
        if ( work->body.action != 0x1A )
        {
            GM_ConfigObjectAction( &work->body, 0x1A, 0, 4 );
        }
        GM_VoxQueue( work->field_8E4[ 4 ] );
        GCL_ExecProc( work->field_930[ 0 ], 0 );
        GM_ConfigMotionAdjust( &work->body, work->adjust );
        OpenCinemaScreen( 1, 0x2710 );
    }
    if ( GM_VoxCodeStart( work->field_8E4[ 4 ] ) )
    {
        GCL_ExecProc( work->field_930[ 10 ], 0 );
        work->field_8C6 = 1;
    }
    sna_act_helper2_helper2_80033054( work->control.name, &work->adjust[ 6 ] );
    if ( work->body.is_end != 0 && work->body.action == 0x1A )
    {
        GM_ConfigObjectAction( &work->body, 0x1B, 0, 4 );
    }
    if ( work->field_8C6 > 0 )
    {
        work->field_8C6++;
        if ( work->field_8C6 == 0x7E )
        {
            work->field_854 = s07b_800C7D88;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            s07b_800C54E8( work );
            GM_GameStatus &= ~0x2000;
            work->field_850 |= 0x400;
            CloseCinemaScreen();
        }
    }
}

void s07b_800C8BB4( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        work->field_7DC[ 0x21 ] = 0;

        if ( work->body.action != 0x19 )
        {
            GM_ConfigObjectAction( &work->body, 0x19, 0, 4 );
        }

        NavigateSetTarget( &work->navi, work->control.map->hzd, &work->field_8D4 );
        GM_GameStatus |= 0x104A2000;
        OpenCinemaScreen( 1, 0x2710 );
    }

    switch ( work->field_8C4 )
    {
    case 0:
        GM_SnakeCamera.position = work->control.mov;
        s07b_800C4854( work );
        GM_ZoneNavi( &work->navi, &work->control );
        GM_PlayerControl->turn.vy = ( GV_VecDir2( &work->field_870 ) + 0x800 ) & 0xFFF;

        if ( NavigateGetTargetDist( &work->navi, &work->control ) < 0x1F4 )
        {
            if ( work->body.action != 0x18 )
            {
                GM_ConfigObjectAction( &work->body, 0x18, 0, 4 );
            }

            work->control.turn.vy = 0x800;
            GM_Camera.first_person = 0;
            work->field_8C4++;
        }
        break;

    case 1:
        s07b_800C4E90( work );
        work->field_8C6++;

        if ( work->field_8C6 >= 0x18 )
        {
            if ( GM_ItemTypes[ linkvarbuf[ 0xF ] + 1 ] & 2 )
            {
                linkvarbuf[ 0xF ] = -1;
            }

            if ( GM_WeaponTypes[ linkvarbuf[ 0xE ] + 1 ] & 0x200 )
            {
                linkvarbuf[ 0xE ] = -1;
            }

            if ( linkvarbuf[ 0xF ] == 5 || linkvarbuf[ 0xF ] == 6 )
            {
                linkvarbuf[ 0xF ] = -1;
            }

            work->field_850 &= ~0x400;
            GCL_ExecProc( work->field_930[ 3 ], 0 );
            work->control.turn.vy = 0x800;

            if ( work->body.action != 0x1F )
            {
                GM_ConfigObjectAction( &work->body, 0x1F, 0, 4 );
            }

            GM_VoxQueue( work->field_8E4[ 7 ] );
            NewBlurSet( 1, 0, 0 );
            work->field_8C6 = 0;
            work->field_8C4++;
        }
        else
        {
            GM_SnakeCamera.position = work->control.mov;
            return;
        }
        break;

    case 2:
    {
        int v;

        work->field_8C6++;
        v = work->field_8C6;

        if ( v < 0x40 && ( v & 3 ) == 0 && GV_RandS( 0x40 ) > 0 )
        {
            if ( work->field_83C == 0 )
            {
                work->field_83C = NewSepia_800C5214();
            }
            else
            {
                GV_DestroyOtherActor( work->field_83C );
                work->field_83C = 0;
            }
        }

        if ( v == 0x58 )
        {
            GM_SeSetMode( &work->control, 9, 1 );
        }

        if ( work->body.is_end != 0 )
        {
            if ( work->field_83C != 0 )
            {
                GV_DestroyOtherActor( work->field_83C );
            }
            work->field_83C = 0;

            if ( work->body.action != 2 )
            {
                GM_ConfigObjectAction( &work->body, 2, 0, 0xC );
            }

            s07b_800C4854( work );
            work->field_8C6 = 0;
            work->field_8C4++;
        }
        break;
    }

    case 3:
        work->field_8C6++;

        if ( work->field_8C6 == 0x3C )
        {
            *(short *)&work->field_846 = -1;
            work->field_850 |= 0x100;
        }
        break;
    }
}
void s07b_800C4E90( Work *work );

void s07b_800C8F9C( Work *work, int a1 )
{
    if ( a1 == 0 )
    {
        if ( work->body.action != 0x13 )
        {
            GM_ConfigObjectAction( &work->body, 0x13, 0, 4 );
        }
    }
    if ( (short)work->field_8C4 == 0 )
    {
        if ( work->body.is_end )
        {
            work->field_84C &= ~4;
            if ( work->body.action != 0 )
            {
                GM_ConfigObjectAction( &work->body, 0, 0, 4 );
            }
            work->field_8C4 += 1;
        }
    }
    else
    {
        s07b_800C4E90( work );
    }
}
void s07b_800C9044( Work *work, int a1 )
{
    SVECTOR dir;
    int action;
    int vx;
    int vz;
    int vy;

    if ( a1 == 0 )
    {
        s07b_800C54E8( work );
        work->field_850 &= ~0x405;
        action = work->body.action;
        if ( action != 0xA && action != 0xE )
        {
            if ( action != 0xA )
            {
                GM_ConfigObjectAction( &work->body, 0xA, 0, 4 );
            }
            work->field_8C8 = 1;
        }
        work->control.step = DG_ZeroVector;
    }
    switch ( work->field_8C4 )
    {
    case 0:
        s07b_800C4854( work );
        s07b_800C4E90( work );
        if ( work->field_84C & 0x200 )
        {
            dir = *(SVECTOR *)&work->field_870;
            dir.vx = -(vx = dir.vx);
            dir.vy = -(vy = dir.vy);
            dir.vz = -(vz = dir.vz);
            GM_PlayerControl->turn.vy = GV_VecDir2( &dir );
            action = 0x14;
            if ( work->field_8C8 == 1 )
            {
                action = 0x13;
            }
            if ( work->body.action != action )
            {
                GM_ConfigObjectAction( &work->body, action, 0, 4 );
            }
            work->field_8C4 = 1;
        }
        break;

    case 1:
        if ( work->body.is_end != 0 )
        {
            if ( work->body.action != 0x15 )
            {
                GM_ConfigObjectAction( &work->body, 0x15, 0, 4 );
            }
            work->field_8C4 = 2;
        }
        break;

    case 2:
        (*(u_short *)&work->field_8C6)++;
        if ( (short)work->field_8C6 == 0x40 )
        {
            work->field_84C &= ~0x200;
        }
        if ( work->field_84C & 0x2000 )
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
        if ( work->field_84C & 0x400 )
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
            work->field_846 = 6;
            work->field_850 |= 0x500;
            work->field_84C &= ~0x3404;
            s07b_800C5554( (CONTROL *)work->field_7DC );
            work->field_7DC[ 0 ] &= ~0x20;
            work->field_7DC[ 0 ] |= 2;
            work->field_7DC[ 0x15 ] = 5;
        }
        break;
    }
}
void s07b_800C9304( Work *work )
{
    int i;
    u_short *p;
    u_short *q;
    int value;
    int flag;
    int action;

    if ( work->control.n_msg != 0 )
    {
        i = work->control.n_msg;
        q = (u_short *)&work->control.msg[ i ];
        if ( i > 0 )
        {
            value = -1;
            flag = 0x10000;
            action = 0x18;
            p = q - 7;
            do
            {
                switch ( p[ -1 ] )
                {
                case 0x491D:
                    if ( (u_short)( p[ 0 ] + 1 ) < 0xA )
                    {
                        work->field_846 = p[ 0 ];
                        work->field_850 |= 0x100;
                    }
                    break;

                case 0xA7DE:
                    *(short *)&work->field_846 = value;
                    work->field_850 |= 0x100;
                    break;

                case 0x5E8B:
                    work->field_850 |= flag;
                    if ( work->body.action != action )
                    {
                        GM_ConfigObjectAction( &work->body, 0x18, 0, 4 );
                    }
                    break;

                case 0x9A1F:
                    work->field_850 &= 0xFFFEFFFF;
                    break;
                }
                i--;
                p -= 10;
            }
            while ( i > 0 );
        }
    }
}
void s07b_800C9454(Work *work, int a1)
{
  int i;
  if (a1 == 0)
  {
    GM_ConfigMotionAdjust(&(*work).body, work->adjust);
    work->field_854 = s07b_800C7D88;
    work->field_860 = 0;
    work->field_8C6 = 0;
    work->field_8C4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
  }
  switch (work->field_840)
  {
    case 0:
      if (s07b_800C46F0(GM_PlayerControl, work->field_8B4[2], work->field_854 != s07b_800C7C64))
    {
      GM_GameStatus |= 0x10000000;
      if ((work->field_854 == s07b_800C7D88) || (work->field_854 == s07b_800C7E98))
      {
        s07b_800C54C0(work, 0);
        s07b_800C5554(work->field_7DC);
        GM_ConfigMotionAdjust(&work->body, 0);
        for (i = 0; i < 16; i++)
        {
          work->adjust[i] = DG_ZeroVector;
        }

        work->field_854 = s07b_800C7AA8;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_846 = 1;
        work->field_850 |= 0x100;
        break;
      }
    }
      if (!s07b_800C473C(work))
    {
      break;
    }
      if (work->field_854 == s07b_800C7C64)
    {
      break;
    }
      GM_GameStatus |= 0x10000000;
      if ((work->field_854 != s07b_800C7D88) && (work->field_854 != s07b_800C7E98))
    {
      break;
    }
      s07b_800C54C0(work, 0);
      s07b_800C5554(work->field_7DC);
      work->field_854 = s07b_800C77A8;
      work->field_860 = 0;
      work->field_8C6 = 0;
      work->field_8C4 = 0;
      work->control.turn.vz = 0;
      work->control.turn.vx = 0;
      break;

    case 4:
      if (!s07b_800C47D4(work))
    {
      break;
    }
      if (work->field_854 == s07b_800C7C64)
    {
      break;
    }
      GM_GameStatus |= 0x10000000;
      if ((work->field_854 != s07b_800C7D88) && (work->field_854 != s07b_800C7E98))
    {
      break;
    }
      s07b_800C54C0(work, 0);
      s07b_800C5554(work->field_7DC);
      work->field_854 = s07b_800C796C;
      work->field_860 = 0;
      work->field_8C6 = 0;
      work->field_8C4 = 0;
      work->control.turn.vz = 0;
      work->control.turn.vx = 0;
      break;

    default:
      break;

  }

}
void s07b_800C96B8( Work *work )
{
    if ( s07b_800C473C( work ) != 0 )
    {
        GM_GameStatus |= STATE_PADRELEASE;
        if ( work->body.action == 0x18 )
        {
            s07b_800C54C0( work, 0 );
            s07b_800C5554( work->field_7DC );
            work->field_854 = s07b_800C77A8;
            work->field_860 = 0;
            work->field_8C6 = 0;
            work->field_8C4 = 0;
            *(short *)( (char *)work + 0x70 ) = 0;
            *(short *)( (char *)work + 0x6C ) = 0;
        }
    }
}
extern int dword_8009F470;
void s07b_800C89E0( Work *work, int a1 );
void s07b_800C8BB4( Work *work, int a1 );

void s07b_800C9738( Work *work, int a1 )
{
    int i;

    if ( a1 == 0 )
    {
        GM_ConfigMotionAdjust( &work->body, work->adjust );
        work->field_854 = s07b_800C89E0;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    if ( s07b_800C46F0( (char *)GM_PlayerControl, work->field_8B4[ 0 ], 1 ) != 0
         && s07b_800C46F0( (char *)&work->control.mov, work->field_8B4[ 0 ], 1 ) != 0 )
    {
        if ( work->field_8CA < 0x2710 )
        {
            work->field_8CA++;
        }
        if ( work->field_8CA >= 0x12C )
        {
            if ( work->field_854 == s07b_800C7D88 || work->field_854 == s07b_800C7E98 )
            {
                if ( GM_Camera.first_person == 0
                     || ( linkvarbuf[ 0x5F ] != 0 && ( GM_PlayerStatus & 0x40000 ) ) )
                {
                    if ( !( GM_PlayerStatus & 0x300 )
                         && dword_8009F470 == 0
                         && s07b_800C46F0( (char *)GM_PlayerControl, work->field_8B4[ 3 ], 1 ) != 0
                         && GM_GameOverTimer == 0
                         && linkvarbuf[ 0xB ] != 0 )
                    {
                        work->field_8CA = 0;
                        work->field_846 = 3;
                        work->field_850 |= 0x100;
                        s07b_800C54C0( work, 0 );
                        s07b_800C5554( work->field_7DC );
                        GM_GameStatus |= 0x10000000;
                        GM_ConfigMotionAdjust( &work->body, 0 );
                        for ( i = 0; i < 16; i++ )
                        {
                            work->adjust[ i ] = DG_ZeroVector;
                        }
                        work->field_854 = s07b_800C8BB4;
                        work->field_860 = 0;
                        work->field_8C6 = 0;
                        work->field_8C4 = 0;
                        work->control.turn.vz = 0;
                        work->control.turn.vx = 0;
                    }
                }
            }
        }
    }
    s07b_800C4B58( work );
}

void s07b_800C9954( Work *work )
{
    if ( GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0 )
    {
        s07b_800C4B58( work );
    }
}
void s07b_800C5CFC( Work *work, int a1 );

void s07b_800C9994( Work *work, int a1 )
{
    int i;

    if ( a1 == 0 )
    {
        GM_ConfigMotionAdjust( &work->body, 0 );
        for ( i = 0; i < 16; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
        work->field_850 |= 0x400;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_854 = s07b_800C5CFC;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800C54E8( work );
    }
}
void s07b_800C8010( Work *work, int a1 );

void s07b_800C9A58( Work *work, int a1 )
{
    int i;

    if ( a1 == 0 )
    {
        GM_ConfigMotionAdjust( &work->body, 0 );
        for ( i = 0; i < 16; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_854 = s07b_800C8010;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800C54C0( work, 0 );
        s07b_800C5554( work->field_7DC );
    }
}
void s07b_800C9B24( Work *work, int a1 )
{
    if ( GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0 && a1 == 0 )
    {
        s07b_800C54C0( work, 0 );
        work->field_854 = s07b_800C8F9C;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        *(short *)( (char *)work + 0x70 ) = 0;
        *(short *)( (char *)work + 0x6C ) = 0;
    }
}
void s07b_800C9044( Work *work, int a1 );

void s07b_800C9B94( Work *work, int a1 )
{
    int i;

    if ( GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0 && a1 == 0 )
    {
        GM_ConfigMotionAdjust( &work->body, 0 );
        for ( i = 0; i < 16; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
        work->field_84C &= ~4;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_854 = s07b_800C9044;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s07b_800C9C74( Work *work, int a1 )
{
    int i;

    if ( a1 == 0 )
    {
        GM_ConfigMotionAdjust( &work->body, 0 );
        for ( i = 0; i < 16; i++ )
        {
            work->adjust[ i ] = DG_ZeroVector;
        }
        work->field_84C &= ~4;
        if ( work->body.action2 != 0 )
        {
            GM_ConfigObjectOverride( &work->body, 0, 0, 4, 0 );
        }
        work->field_854 = s07b_800C8140;
        work->field_860 = 0;
        work->field_8C6 = 0;
        work->field_8C4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        s07b_800C54E8( work );
        s07b_dword_800E5BC0 = 0;
    }
}
void s07b_800C9D44(Work *work)
{
  int index;
  int *new_var;
  int act;
  int snd;
  register int snd_a asm("v1");
  register int snd_b asm("t0");
  long new_var2;
  void (*cb)(Work *);
  s07b_800C9304(work);
  if (work->field_850 & 0x10000)
  {
    return;
  }
  s07b_800C500C(work);
  GM_VoxTick();
  snd = work->field_848;
  if (snd < 0x3E80)
  {
    work->field_848++;
  }
  switch (work->field_844)
  {
    case 0:
      ((void (*)(Work *)) s07b_800C9454)(work);
      break;

    case 1:
      s07b_800C96B8(work);
      break;

    case 2:
      ((void (*)(Work *)) s07b_800C9738)(work);
      break;

    case 3:
      s07b_800C9954(work);
      break;

    case 4:
      ((void (*)(Work *)) s07b_800C9994)(work);
      break;

    case 5:
      ((void (*)(Work *)) s07b_800C9B94)(work);
      break;

    case 6:
      ((void (*)(Work *)) s07b_800C9C74)(work);
      break;

    case 7:
      ((void (*)(Work *)) s07b_800C9B24)(work);
      break;

    case 8:
      ((void (*)(Work *)) s07b_800C9A58)(work);
      break;

  }

  s07b_800C5598(work);
  cb = (void (*)(Work *)) work->field_854;
  new_var2 = 0x3E80;
  if ((snd = work->field_860) < new_var2)
  {
    work->field_860++;
  }
  cb(work);
  work->control.step.vy = work->field_864.vy;
  if (work->field_844 >= 2)
  {
    index = 0;
  }
  else
  {
    snd_b = ((short) work->field_8BE) * 5;
    index = snd_b;
  }
  work->light[0].t[0] += *(new_var = &index);
  if (work->control.grounded & 1)
  {
    index = work->control.vecs[0].pad & 3;
    act = work->body.action;
    new_var2 = work->field_186;
    snd_a = work->field_95C[index * 2];
    snd_b = work->field_95C[(index * 2) + 1];
    snd = 0;
    if (act == 1)
    {
      goto arm1;
    }
    if (act == 0x19)
    {
      goto arm2;
    }
    goto store;
    arm1:
    if (new_var2 == 0)
    {
      goto sndA;
    }
    goto sndB;
    arm2:
    if (new_var2 != 0)
    {
      goto sndB2;
    }
    goto sndA;
    sndA:
    snd = snd_a;
    goto store;
    sndB:
    if (new_var2 != 0x19)
    {
      goto store;
    }
    snd = snd_b;
    goto store;
    sndB2:
    if (new_var2 != 0x9)
    {
      goto store;
    }
    snd = snd_b;
    store:
    if (snd != 0)
    {
      GM_SeSetMode(&(*work).control.mov, snd, 1);
    }
  }
}

const char s07b_dword_800E4BE8[] = "meryl";
const char s07b_dword_800E4BF0[] = "mel_07b";
const char s07b_dword_800E4BF8[] = "meryl07b.c";

void s07b_800C9D44( Work *work );
void s07b_800C7604( Work *work );

void s07b_800C9F50( Work *work )
{
    TARGET *target;
    int height;
    u_short raw;

    if ( GM_PlayerStatus & PLAYER_SECOND_CONTROLLER )
    {
        work->field_8DC = &GV_PadData[ 1 ].status;
    }
    else
    {
        work->field_8DC = &GV_PadData[ 0 ].status;
    }

    GM_ActMotion( &work->body );
    GM_ActControl( &work->control );
    GM_ActObject( &work->body );
    DG_GetLightMatrix2( &work->control.mov, work->light );
    GM_MoveTarget( work->field_7DC, &work->control.mov );

    raw = *(u_short *)&work->body.height;
    work->control.height = raw;
    height = ( raw << 16 ) >> 16;
    if ( height < 0x1F4 )
    {
        height = 0x1F4;
    }
    work->field_7DC[ 9 ] = height;

    work->control.hzd_height = *(u_short *)( (char *)&s07b_dword_800C32FC + *(u_short *)&work->field_86E * 4 ) + *(u_short *)&work->control.levels[ 0 ];

    if ( work->field_864.vy < 0 )
    {
        if ( work->control.grounded != 0 )
        {
            work->field_864.vy = 0;
        }
    }
    work->control.turn.vz = 0;
    work->field_864.vy -= 0x20;

    *(SVECTOR *)&s07b_dword_800E5BB8 = work->control.mov;
    work->field_834 = 0;
    s07b_800C9D44( work );

    target = (TARGET *)work->field_7DC;
    target->force = work->control.step;
    GM_PushTarget( target );

    s07b_800C7604( work );

    work->control.step.vy += work->field_864.vy;
    work->control.turn.vx &= 0xFFF;
    if ( work->control.turn.vx >= 0x801 )
    {
        work->control.turn.vx -= 0x1000;
    }
}
void s07b_800CA0F0( Work *work )
{
    GCL_ARGS args;
    long data[ 4 ];

    if ( work->field_840 < 2 )
    {
        s07b_dword_800C32F8 = *(short *)&work->field_7DC[ 0x13 ];
    }
    else if ( work->field_840 == 4 )
    {
        args.argc = 4;
        args.argv = &data;
        data[ 0 ] = *(short *)&work->field_7DC[ 0x13 ];
        data[ 1 ] = *(short *)&s07b_dword_800C33F0;
        data[ 2 ] = work->control.mov.vx;
        data[ 3 ] = work->control.mov.vz;
        GCL_ExecProc( work->field_8E0, &args );
    }
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
    GM_FreeTarget( work->field_7DC );
    if ( work->field_7D8 != 0 )
    {
        GV_DestroyOtherActor( work->field_7D8 );
    }
    if ( work->field_830 != 0 )
    {
        GV_DestroyOtherActor( work->field_830 );
    }
    if ( work->field_83C != 0 )
    {
        GV_DestroyOtherActor( work->field_83C );
    }
    CloseCinemaScreen();
    GM_VoxInit();
}
int s07b_800CA1FC( Work *work )
{
    int vital;
    int faint;
    TARGET *target;

    if ( GCL_GetOption( 'l' ) )
    {
        vital = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        vital = linkvarbuf[ 0xC ];
    }
    if ( work->field_840 >= 1 && work->field_840 < 3 )
    {
        vital = s07b_dword_800C32F8;
    }
    if ( vital < 0x20 )
    {
        vital = 0x20;
    }
    target = GM_AllocTarget();
    work->field_7DC = target;
    GM_SetTarget( target, 0x9F, 2, (SVECTOR *)&s07b_dword_800C3328 );
    if ( work->field_840 == 3 )
    {
        faint = 0xC;
    }
    else
    {
        faint = 0x14;
    }
    GM_SetPowerTarget( target, 1, -1, vital, faint, &DG_ZeroVector );
    return 0;
}
extern u_short desert_damage;
void *NewDesertEagle( CONTROL *root_ctrl, OBJECT *root_obj, int unit, u_long *trigger, int side );

int s07b_800CA2EC( Work *work )
{
    int i;
    int n;

    work->field_830 = NewDesertEagle( &work->control, &work->body, 4, (u_long *)&work->field_834, 2 );
    if ( GCL_GetOption( 'x' ) )
    {
        n = linkvarbuf[ 1 ];
        if ( n < 0 )
        {
            n = 0;
        }
        for ( i = 0; i < n; i++ )
        {
            GCL_GetNextInt();
        }
        desert_damage = GCL_GetNextInt();
    }
    work->field_838 = 7;
    work->field_854 = s07b_800C7D88;
    work->field_860 = 0;
    work->field_8C6 = 0;
    work->field_8C4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    s07b_dword_800E5BB0 = &work->field_84C;
    NagivateInit( &work->navi, work->control.map->hzd, &work->control.mov );
    work->field_8DC = (u_short *)GV_PadData;
    work->control.hzd_height = 0x2EE;
    *(short *)&work->field_846 = -1;
    work->field_83C = 0;
    if ( GCL_GetOption( 'v' ) )
    {
        GCL_StrToSV( GCL_NextStr(), (short *)&work->field_8D4 );
    }
    if ( GCL_GetOption( 's' ) )
    {
        work->field_840 = GCL_StrToInt( GCL_NextStr() );
    }
    if ( GCL_GetOption( 'g' ) )
    {
        if ( GCL_StrToInt( GCL_NextStr() ) == 1 )
        {
            work->field_850 |= 0x400;
        }
    }
    if ( GCL_GetOption( 'm' ) )
    {
        work->field_844 = GCL_StrToInt( GCL_NextStr() );
    }
    if ( work->field_844 == 8 && work->body.action != 8 )
    {
        GM_ConfigObjectAction( &work->body, 8, 0, 0 );
    }
    if ( GCL_GetOption( 'e' ) )
    {
        work->field_8E0 = GCL_StrToInt( GCL_NextStr() );
    }
    else
    {
        work->field_8E0 = -1;
    }
    return 0;
}
void s07b_800CA4FC( Work *work )
{
    int i;
    u_short *data;
    char *str;

    if ( GCL_GetOption( 't' ) )
    {
        i = 0;
        data = work->field_8B4;

        while ( ( str = GCL_NextStr() ) != NULL )
        {
            if ( i == 5 ) break;
            *data = GCL_StrToInt( str );
            data++;
            i++;
        }
    }
    else
    {
        work->field_8B4[ 0 ] = 0xEC92;
        work->field_8B4[ 1 ] = 0x2FB7;
    }
}
void s07b_800CA584( Work *work )
{
    int i;
    int *data;
    char *str;

    if ( GCL_GetOption( 'c' ) )
    {
        i = 0;
        data = work->field_8E4;

        while ( ( str = GCL_NextStr() ) != NULL )
        {
            if ( i == 19 ) break;
            *data = GCL_StrToInt( str );
            data++;
            i++;
        }
    }
}
void s07b_800CA5FC( Work *work )
{
    int i;
    int *data;
    char *str;

    if ( GCL_GetOption( 'r' ) )
    {
        i = 0;
        data = work->field_930;

        while ( ( str = GCL_NextStr() ) != NULL )
        {
            if ( i == 11 ) break;
            *data = GCL_StrToInt( str );
            data++;
            i++;
        }
    }
}

void s07b_800CA674( Work *work )
{
    int i;
    int *data;
    char *str;

    if ( GCL_GetOption( 'f' ) )
    {
        i = 0;
        data = work->field_95C;

        while ( ( str = GCL_NextStr() ) != NULL )
        {
            if ( i == 8 ) break;
            *data = GCL_StrToInt( str );
            data++;
            i++;
        }
    }
}
int s07b_800CA6EC( Work *work, int name, int where )
{
    CONTROL *control;
    OBJECT *body;
    SVECTOR indices;

    control = &work->control;
    if ( GM_InitControl( control, name, where ) < 0 ) return -1;
    GM_ConfigControlString( control, GCL_GetOption( 'p' ), GCL_GetOption( 'd' ) );
    GM_ConfigControlHazard( control, 750, 450, 450 );
    control->seg_flag = 2;
    GM_ConfigControlAttribute( control, 1 );
    GM_ConfigControlTrapCheck( control );

    body = &work->body;
    GM_InitObject( body, GV_StrCode( s07b_dword_800E4BE8 ), 0x32D, GV_StrCode( s07b_dword_800E4BE8 ) );
    GM_ConfigObjectJoint( body );
    GM_ConfigMotionControl( body, (MOTION_CONTROL *)( (char *)work + 0x180 ), GV_StrCode( s07b_dword_800E4BF0 ), (MOTION_SEGMENT *)( (char *)work + 0x1D0 ), (MOTION_SEGMENT *)( (char *)work + 0x434 ), control, work->rots );
    GM_ConfigObjectLight( body, work->light );
    GM_ConfigObjectAction( body, 0x18, 0, 0 );

    work->body.objs->light->t[ 0 ] = 0;
    work->body.objs->light->t[ 1 ] = 0;
    work->body.objs->light->t[ 2 ] = 0;

    if ( s07b_800CA2EC( work ) < 0 ) return -1;
    if ( s07b_800CA1FC( work ) < 0 ) return -1;
    if ( s07b_800C76C8( work ) < 0 ) return -1;
    s07b_800CA584( work );
    s07b_800CA5FC( work );
    s07b_800CA674( work );
    s07b_800CA4FC( work );

    indices.vx = 0;
    indices.vy = 6;
    indices.vz = 0xC;
    indices.pad = 0xF;
    work->field_7D8 = NewShadow( control, body, indices );
    if ( work->field_7D8 == 0 )
    {
        return -1;
    }
    s07b_dword_800E5BC0 = 0;
    NewPadManager();
    return 0;
}

int s07b_800CA6EC( Work *work, int a0, int a1 );

void *s07b_800CA8F8( int a0, int a1 )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_AFTER, sizeof( Work ) );
    if ( work == 0 ) return 0;
    GV_SetNamedActor( work, s07b_800C9F50, s07b_800CA0F0, s07b_dword_800E4BF8 );
    if ( s07b_800CA6EC( work, a0, a1 ) < 0 )
    {
        GV_DestroyActor( work );
        return 0;
    }
    return work;
}
