#include "common.h"
#include "linkvar.h"
#include "anime/animconv/anime.h"
#include "chara/snake/shadow.h"
#include "game/game.h"
#include "game/camera.h"
#include "game/vibrate.h"
#include "libgcl/libgcl.h"
#include "menu/menuman.h"
#include "okajima/blood.h"

#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE | DG_FLAG_GBOUND | DG_FLAG_AMBIENT | DG_FLAG_IRTEXTURE )
#define BODY_DATA   GV_StrCode( "sne_nude" )
#define BODY_DATA2  GV_StrCode( "ippanhei" )
#define MOTION_DATA GV_StrCode( d18a_aSnevs_800DA744 )

typedef struct _Snake18Type
{
    char *str;
    char *str2;
    char *field_08;
    char *field_0C;
    char *field_10;
    char *field_14;
    char *field_18;
} Snake18Type;

typedef struct _Snake18Init
{
    short   f0;
    char    pad_2[2];
    short   f4;          // 0x8C8 in Snake18Work
    short   f6;
    short   f8;          // 0x8CC
    short   fA;
    short   fC;          // 0x8D0
    short   fE;          // 0x8D2
    short   f10;         // 0x8D4
    char    pad_12[2];
} Snake18Init;

typedef struct _Snake18Work
{
    GV_ACT         actor;         // 0x000
    CONTROL        control;       // 0x020
    OBJECT         body;          // 0x09C
    MOTION_CONTROL m_ctrl;        // 0x180
    MOTION_SEGMENT m_segs1[17];   // 0x1D0
    MOTION_SEGMENT m_segs2[17];   // 0x434
    SVECTOR        rots[16];      // 0x698
    SVECTOR        adjust;        // 0x718
    char           pad_720[0x728 - 0x720];
    short          f728;          // 0x728
    char           pad_72A[0x748 - 0x728 - sizeof(short)];
    short          f748;          // 0x748
    char           pad_74A[0x750 - 0x748 - sizeof(short)];
    short          f750;          // 0x750
    char           pad_752[0x798 - 0x750 - sizeof(short)];
    int            f798;          // 0x798
    MATRIX         light[2];      // 0x79C
    void          *shadow;        // 0x7DC
    int           *enable_shadow; // 0x7E0

    int     f7E4;        // 0x7E4
    short  *f7E8;        // 0x7E8 (pointer slot, used by 800CC8E0 etc.)
    TARGET  f7EC;        // 0x7EC
    char    pad_834[0x834 - 0x7EC - sizeof(TARGET)];
    TARGET *f834;       // 0x834
    SVECTOR f838;       // 0x838
    int     f840;        // 0x840
    char    pad_848[0x848 - 0x840 - sizeof(int)];
    SVECTOR f848;        // 0x848
    void   *f850;        // 0x850
    int     f854;        // 0x854
    int     f858;        // 0x858
    int     f85C;        // 0x85C
    short  *f860;        // 0x860
    int     f864;        // 0x864
    char    pad_868[0x868 - 0x864 - sizeof(int)];
    int     f868;        // 0x868
    short   f86C;        // 0x86C
    short   f86E;        // 0x86E
    DG_TEX *f870;       // 0x870
    DG_PRIM *f874;       // 0x874
    char    pad_878[0x898 - 0x878];
    int     f898;        // 0x898
    int     f89C;        // 0x89C
    int     f8A0;        // 0x8A0
    GV_PAD *pad;         // 0x8A4
    Snake18Type *f8A8;   // 0x8A8
    void   *f8AC;        // 0x8AC (callback pointer)
    int     f8B0;        // 0x8B0
    void   *f8B4;        // 0x8B4 (callback pointer)
    int     f8B8;        // 0x8B8
    void   *f8BC;        // 0x8BC (callback pointer)
    void   *f8C0;        // 0x8C0 (callback pointer)
    Snake18Init f8C4;    // 0x8C4 (20-byte init block; .f4=0x8C8 .f8=0x8CC .fC=0x8D0)
    unsigned short f8D8; // 0x8D8
    unsigned short f8DA[4]; // 0x8DA
    short   f8E2[4];     // 0x8E2
    short   f8EA;        // 0x8EA
    short   f8EC;        // 0x8EC
    short   f8EE;        // 0x8EE
    char    pad_8F0[0x8F0 - 0x8EE - sizeof(short)];
    int     f8F0;        // 0x8F0
    int     f8F4;        // 0x8F4
    short   f8F8;        // 0x8F8
    short   f8FA;        // 0x8FA
    char    pad_8FC[0x8FC - 0x8FA - sizeof(short)];
    char    f8FC;        // 0x8FC
    char    f8FD;        // 0x8FD
    short   f8FE;        // 0x8FE
    short   f900;        // 0x900
    short   f902;        // 0x902
    SVECTOR f904;        // 0x904 (hit force; .vy doubles as vertical speed)
    char    f90C;        // 0x90C
    char    f90D;        // 0x90D
    char    f90E;        // 0x90E
    char    pad_910[0x910 - 0x90E - sizeof(char)];
    short   f910;        // 0x910
    short   f912;        // 0x912
    SVECTOR f914;        // 0x914
    SVECTOR f91C;        // 0x91C (saved control.mov)
    char    pad_924[0x924 - 0x91C - sizeof(SVECTOR)];
    short   f924;        // 0x924
    short   f926;        // 0x926
    short   f928;        // 0x928 (saved control.mov.vy)
    unsigned short f92A; // 0x92A
    unsigned short f92C; // 0x92C
    short   f92E;        // 0x92E
    int     f930;        // 0x930
    int     f934;        // 0x934
    SVECTOR f938;        // 0x938
} Snake18Work;

typedef struct _PUNCH
{
    SVECTOR field_0;
    SVECTOR size;
    SVECTOR field_10;
    int     life;
    int     faint;
} PUNCH;

extern GM_CameraSystemWork GM_Camera;

extern int      d18a_dword_800C37E0;
extern short    d18a_dword_800C37F8;
extern char     d18a_dword_800C3800[];
extern char     d18a_dword_800C3804[];
extern char     d18a_dword_800C380C[];
extern char     d18a_dword_800C3810[];
extern int      d18a_dword_800C3A18;
extern SVECTOR  d18a_dword_800C3850;
extern SVECTOR  d18a_dword_800C3858;
extern char     d18a_dword_800C3860[];
extern char     d18a_dword_800C3864[];
extern int      d18a_dword_800DAEF0;
extern int      d18a_dword_800DAF08;
extern int      d18a_dword_800DAF0C;
extern int      d18a_dword_800DAEF4;
extern char    *d18a_dword_800DAEFC;
extern HZD_FLR *d18a_dword_800DAF00[2];
extern HZD_FLR *d18a_dword_800DAF10;

extern const char d18a_aSnevs_800DA744[]; // = "sne_18vs"
extern int d18a_dword_800DAEA0;
extern const char d18a_aErrerrerrliquidnearerr_800DA648[];
extern const char d18a_aSnakeposddd_800DA66C[];
extern const char d18a_aWorkheightdlevelsd_800DA684[];
extern const char d18a_aPosddd_800DA750[];
extern const char d18a_aCeilfloordd_800DA760[];
extern const char d18a_aStatusx_800DA774[];
extern const char d18a_aWeapond_800DA780[];
extern const char d18a_aItemd_800DA78C[];
extern const char d18a_aFlagx_800DA798[];
extern const char d18a_aStanced_800DA7A4[];
extern const char d18a_aKaze_800DA7B0[];
extern const char d18a_aFirst_800DA7B8[];
extern const char d18a_aSecond_800DA7C0[];
extern int d18a_dword_800C3950;

int  d18a_snake18_800CAEC0(Snake18Work *work, int state);
int  d18a_snake18_800CBBC8(Snake18Work *work);
void d18a_snake18_800CD9A8(Snake18Work *work, int arg1);
void d18a_snake18_800CB2EC(Snake18Work *work);
int  d18a_snake18_800CB710(Snake18Work *work, int a1);
void d18a_snake18_800CDFC8(Snake18Work *work);
void d18a_snake18_800CE210(Snake18Work *work);
void d18a_snake18_800CE8E0(Snake18Work *work, int arg1);
void d18a_snake18_800CE7BC(void);
void d18a_snake18_800D200C(Snake18Work *work, int arg1);
void d18a_snake18_800D20EC(Snake18Work *work, int arg1);
extern int d18a_dword_800C3900;
void d18a_snake18_800CE7C4(Snake18Work *work, int arg1);
void d18a_snake18_800CF718(int arg0, int arg1);
extern const char d18a_aWorkglobaldatad_800DA6AC[];
void d18a_snake18_800D3330(Snake18Work *work, int arg1);
void d18a_snake18_800D3218(Snake18Work *work, int arg1);
void d18a_snake18_800CF574(Snake18Work *work, int arg1);
void d18a_snake18_800D0AF8(Snake18Work *work);
void d18a_snake18_800D1814(Snake18Work *work);
void d18a_snake18_800CE6B0(Snake18Work *work, int arg1);
void d18a_snake18_800D1598(Snake18Work *work, int arg1);
int  d18a_snake18_800CC3C8(int arg0);
extern SVECTOR *d18a_dword_800DAEF8;
extern int counter_8009F448;
extern int dword_8009F46C;
extern SVECTOR svector_8009F478;
extern GM_SnakeCameraWork GM_SnakeCamera;
void d18a_snake18_800CED2C(Snake18Work *work, int arg1);
void d18a_snake18_800D0E3C(Snake18Work *work);
void d18a_snake18_800D1064(Snake18Work *work);
void d18a_snake18_800CF850(Snake18Work *work, int arg1);
void d18a_snake18_800CF990(Snake18Work *work, int arg1);
void d18a_snake18_800CFD18(Snake18Work *work, int arg1);
void d18a_snake18_800CFFD4(Snake18Work *work, int arg1);
void d18a_snake18_800D0054(Snake18Work *work, int arg1);
void d18a_snake18_800D01D8(Snake18Work *work, int arg1);
void d18a_snake18_800CFB04(Snake18Work *work, int arg1);
void d18a_snake18_800CFF5C(Snake18Work *work, int arg1);
void d18a_snake18_800D198C(Snake18Work *work, int amount);
extern int d18a_dword_800C37E4[];
void d18a_snake18_800D09B4(Snake18Work *work);
void d18a_snake18_800D0A10(Snake18Work *work);
void d18a_snake18_800D0B4C(Snake18Work *work);
void d18a_snake18_800D0B84(Snake18Work *work);
void d18a_snake18_800D1424(Snake18Work *work, int arg1);
void d18a_snake18_800D1750(Snake18Work *work);
void d18a_snake18_800D18EC(Snake18Work *work);
void d18a_snake18_800D24CC(Snake18Work *work);
void d18a_snake18_800D2660(Snake18Work *work, int arg1);
void d18a_snake18_800D26E4(Snake18Work *work);
void d18a_snake18_800D2D88(Snake18Work *work);
void d18a_snake18_800CEEAC(Snake18Work *work, int arg1);
void d18a_snake18_800CB030(Snake18Work *work);
void d18a_snake18_800CACD0(Snake18Work *work);
void d18a_snake18_800CC6CC(Snake18Work *work);
void d18a_snake18_800CBEC0(Snake18Work *work);
void d18a_snake18_800CBF98(Snake18Work *work);
void d18a_snake18_800CC008();
void d18a_snake18_800CC010(Snake18Work *work);
void d18a_snake18_800CCB50(Snake18Work *work);
void d18a_snake18_800CB888(Snake18Work *work);
void d18a_snake18_800CD040(Snake18Work *work);
void d18a_snake18_800CD4C0(Snake18Work *work);
void d18a_snake18_800CC90C(Snake18Work *work);
void d18a_snake18_800CEF44(Snake18Work *work, int arg1);
void d18a_snake18_800CF03C(Snake18Work *work, int arg1);
void d18a_snake18_800CF198(Snake18Work *work, int arg1);
void d18a_snake18_800CF39C(Snake18Work *work, int arg1);
void d18a_snake18_800D00E0(Snake18Work *work, int arg1);
void d18a_snake18_800CBE58(Snake18Work *work);
void d18a_snake18_800CB470(Snake18Work *work);
void d18a_snake18_800CC7F4(Snake18Work *work);
void d18a_snake18_800CBB34(Snake18Work *work);

void d18a_snake18_800CABEC( Snake18Work *work )
{
    GV_PAD *pad;
    u_char *analog;
    int i;

    work->f7E4 &= ~0x4000;

    pad = work->pad;
    if ( pad->analog != 0 && ( pad->status & PAD_UDLR ) != 0 )
    {
        analog = &pad->right_dx;
        for ( i = 0; i < 4; i++ )
        {
            if ( (u_char)( *analog - 80 ) > 96 )
            {
                work->f7E4 |= 0x4000;
                return;
            }
            analog++;
        }
    }
}

int d18a_snake18_800CAC68(int arg0, int arg1)
{
    int temp_v1;

    if (arg1 < 0)
    {
        return 0;
    }

    temp_v1 = (arg1 - arg0) & 0xFFF;

    if (temp_v1 < 0x800)
    {
        if (temp_v1 < 0x100)
        {
            return 1;
        }

        if (temp_v1 >= 0x501)
        {
            return 3;
        }

        return 4;
    }

    if (temp_v1 >= 0xF01)
    {
        return 1;
    }

    if (temp_v1 < 0xB00)
    {
        return 3;
    }

    return 2;
}

void d18a_snake18_800CACD0(Snake18Work *work)
{
    int         dir;
    int         iVar9;
    int         iVar10;
    int         diff;
    signed char n_touches;
    SVECTOR    *vec1;

    d18a_dword_800DAEF8 = NULL;
    d18a_dword_800DAEF4 = -1;
    d18a_dword_800DAF0C = 0;
    d18a_dword_800DAF10 = NULL;
    d18a_dword_800DAF08 = 0;
    d18a_dword_800DAEF0 = work->pad->dir;
    dir = d18a_dword_800DAEF0;
    d18a_dword_800DAF00[1] = NULL;
    d18a_dword_800DAF00[0] = NULL;

    if (work->control.r_sphere != -2)
    {
        HZD_GetLevelHazard(d18a_dword_800DAF00);

        if (d18a_dword_800DAF00[0])
        {
            d18a_dword_800DAF08 = d18a_dword_800DAF00[0]->p4.h;
        }
    }

    n_touches = work->control.n_touches;

    if (n_touches <= 0)
    {
        return;
    }

    d18a_dword_800DAEF8 = &work->control.vecs[0];
    d18a_dword_800DAEFC = &work->control.is_edge[0];
    d18a_dword_800DAEF4 = GV_VecDir2(&work->control.vecs[0]);
    d18a_dword_800DAF10 = (HZD_FLR *)work->control.segs[0];

    if (dir < 0)
    {
        return;
    }

    if (n_touches != 1)
    {
        vec1 = &work->control.vecs[1];
        iVar9 = GV_VecDir2(vec1);
        iVar10 = GV_DiffDirAbs(dir, d18a_dword_800DAEF4);

        if (GV_DiffDirAbs(dir, iVar9) < iVar10)
        {
            d18a_dword_800DAEF8 = vec1;
            d18a_dword_800DAEF4 = iVar9;
            d18a_dword_800DAF10 = (HZD_FLR *)work->control.segs[1];
            d18a_dword_800DAEFC++;
        }
    }

    if ((*d18a_dword_800DAEFC & 0x40) == 0)
    {
        diff = GV_DiffDirS(dir, d18a_dword_800DAEF4);

        if ((diff >= -896) && (diff <= 896))
        {
            d18a_dword_800DAF0C = 1;

            if (diff >= 0)
            {
                if (diff > 256)
                {
                    d18a_dword_800DAF0C = 4;
                }
            }
            else if (diff < -256)
            {
                d18a_dword_800DAF0C = 2;
            }
        }
    }
}
int d18a_snake18_800CAEC0(Snake18Work *work, int state)
{
    int base;
    int diff;

    if (*d18a_dword_800DAEFC & 0x40)
    {
        return state;
    }

    base = d18a_dword_800DAEF4;
    if (base >= 0)
    {
        diff = (state - base) & 0xFFF;
        if (diff < 0x400)
        {
            state = base + 0x400;
        }
        if (diff >= 0xC01)
        {
            state = base - 0x400;
        }
    }

    return state;
}

int d18a_snake18_800CAF20(Snake18Work *work)
{
    int      levels[2];
    SVECTOR  sp18;
    CONTROL *control;
    int      temp;

    control = &work->control;
    if ((control->levels[1] - control->mov.vy) >= 0x5DC)
    {
        sp18.vy = 0;
        sp18.vx = 0;
        sp18.vz = 0xC8;

        DG_PutVector(&sp18, &sp18, 1);
        levels[0] = 0;
        temp = 0x7FFF;
        levels[1] = temp;
        HZD_LevelHazardCheck(control->map->hzd, &sp18, HZD_CHK_FLOOR);
        HZD_GetLevelHeight(levels);

        if ((levels[1] - sp18.vy) >= 0x5DC)
        {
            sp18.vy = 0;
            sp18.vx = 0;
            sp18.vz = -0x3E8;

            DG_PutVector(&sp18, &sp18, 1);
            levels[0] = 0;
            levels[1] = temp;
            HZD_LevelHazardCheck(control->map->hzd, &sp18, HZD_CHK_FLOOR);
            HZD_GetLevelHeight(levels);

            return (levels[1] - sp18.vy) < 0x5DC;
        }
    }

    return 1;
}

void d18a_snake18_800CB030(Snake18Work *work)
{
    SVECTOR  vec;
    SVECTOR  sp18;
    short    temp_s1;
    int      temp_v0;
    int      var_v1;
    HZD_FLR *temp_a1;

    temp_s1 = work->f8FE;
    if (temp_s1 != 2)
    {
        work->f902 = 0;
        return;
    }

    vec.vy = 0;
    vec.vx = 0;
    vec.vz = 0x2EE;
    DG_PutVector(&vec, &vec, 1);

    temp_a1 = d18a_dword_800DAF00[0];

    if ((temp_a1 == NULL) || (temp_a1->b1.h == temp_s1))
    {
        work->f902 = 0;
        if (!(GM_PlayerStatus & PLAYER_WATCH))
        {
            work->control.turn.vx = 0;
        }
    }
    else
    {
        temp_v0 = HZD_SlopeFloorLevel(&vec, temp_a1) - work->control.levels[0];
        sp18.vx = temp_v0;
        sp18.vz = SquareRoot0(0x89544 - (temp_v0 * temp_v0));
        var_v1 = -GV_VecDir2(&sp18);

        if (var_v1 < -0x800)
        {
            var_v1 += 0x1000;
        }

        work->f902 = var_v1;

        if (!(GM_PlayerStatus & PLAYER_WATCH))
        {
            work->control.turn.vx = var_v1;
        }
    }
}

int d18a_snake18_800CB134(Snake18Work *work)
{
    int temp_s0;
    int temp_s0_2;
    int temp_s0_3;

    if (work->control.n_touches < 2)
    {
        return 0;
    }

    temp_s0 = GV_VecDir2(&work->control.vecs[0]);
    temp_s0_2 = GV_VecDir2(&work->control.vecs[1]);
    temp_s0_3 = GV_DiffDirAbs(d18a_dword_800DAEF0, temp_s0);

    if (((GV_DiffDirAbs(d18a_dword_800DAEF0, temp_s0_2) + 0x380) < 0x701U))
    {
        if (((temp_s0_3 + 0x380) < 0x701U))
        {
            return 1;
        }
    }

    return 0;
}

int d18a_snake18_800CB1C8(Snake18Work *work)
{
    char    *p;
    HZD_FLR *floor;
    int      min;
    int      max;
    int      cur;

    p = d18a_dword_800DAEFC;
    if (*p & 0x90)
    {
        return 0;
    }

    floor = d18a_dword_800DAF10;
    min = floor->b1.y;
    max = min + floor->b1.h;
    cur = work->control.mov.vy;

    if (cur > min && cur < max)
    {
        return 1;
    }
    return 0;
}

void d18a_snake18_800CB228(Snake18Work *work, int arg1)
{
    int var_v1;

    var_v1 = GV_DiffDirS(arg1, work->control.rot.vy);

    if (var_v1 >= 0x81)
    {
        var_v1 = 0x80;
    }
    else if (var_v1 < -0x80)
    {
        var_v1 = -0x80;
    }

    work->control.turn.vz = var_v1;
}

int d18a_snake18_800CB280(Snake18Work *work, int arg1)
{
    if (arg1 == 0)
    {
        return work->f8A8->str[0];
    }
    else if (arg1 == 1)
    {
        return work->f8A8->str[2];
    }
    else if (arg1 == 2)
    {
        return work->f8A8->str[3];
    }

    return -1;
}
extern Snake18Init d18a_dword_800C383C;

void d18a_snake18_800CB2EC(Snake18Work *work)
{
    work->f8C4 = d18a_dword_800C383C;
}

void d18a_snake18_800CB34C( Snake18Work *work )
{
    GM_Camera.first_person = 1;
    work->f926 = 0;
    work->f8F8 = -4;
    GM_PlayerStatus |= ( PLAYER_WATCH | PLAYER_MENU_DISABLE );
}
void d18a_snake18_800CB378(Snake18Work *work)
{
    GM_Camera.first_person = 0;
    work->f8F8 = 4;
    work->f926 = 0;
    GM_PlayerStatus &= ~1;
    if (work->f7E4 & 0x8000)
    {
        work->f7E4 &= ~0x8000;
        work->control.mov = work->f91C;
    }
}

void d18a_snake18_800CB3E8(Snake18Work *work)
{
    work->f7E4 |= 0x800;
    work->f900 = 0x1C2;
    GM_Camera.first_person = 1;
    work->f8F8 = -4;
    work->f8C4.f8 = d18a_dword_800C37E0;
    work->f8C4.fC = d18a_dword_800C37E0;
    work->f8C4.f4 = 0x140;
}

void d18a_snake18_800CB42C(Snake18Work *work)
{
    work->f900 = 0x1C2;
    work->f7E4 &= ~0x800;
    GM_Camera.first_person = 0;
    work->f8F8 = 4;
    d18a_snake18_800CB2EC(work);
}
void d18a_snake18_800CB470(Snake18Work *work)
{
    if (work->f8F8 == 0)
    {
        return;
    }
    if (work->f8F8 > 0)
    {
        if (GM_Camera.first_person != 0)
        {
            return;
        }
        work->f8F8 -= 1;
        if (work->f8F8 != 0)
        {
            return;
        }
        GM_PlayerStatus &= ~0x8000;
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    }
    else
    {
        if (GM_Camera.first_person == 0)
        {
            return;
        }
        work->f8F8 += 1;
        if (work->f8F8 != 0)
        {
            return;
        }
        work->body.objs->flag |= DG_FLAG_INVISIBLE;
    }
}
void d18a_snake18_800CB514(Snake18Work *work)
{
    extern GM_SnakeCameraWork GM_SnakeCamera;
    MATRIX   sp10;
    MATRIX   sp30;
    SVECTOR  sp50;
    MATRIX  *mat;
    int      angle;

    mat = &work->body.objs->objs[6].world;

    ReadRotMatrix(&sp10);
    DG_TransposeMatrix(&sp10, &sp30);
    MulMatrix0(&sp30, mat, &sp30);
    DG_MatrixRotZYX(&sp30, &sp50);
    SetRotMatrix(&sp10);

    angle = sp50.vx;
    if (angle < 0)
        angle += 0xF;
    angle &= 0xFFF0;

    GM_SnakeCamera.rotate2.vx = angle;
}

void d18a_snake18_800CB59C(Snake18Work *work)
{
    short temp_s0;

    if (d18a_dword_800DAEF0 >= 0)
    {
        temp_s0 = work->control.turn.vy;

        if (GV_DiffDirS(temp_s0, d18a_dword_800DAEF0) != 0)
        {
            work->control.turn.vy = GV_NearSpeed(GV_NearPhase(temp_s0, d18a_dword_800DAEF0), d18a_dword_800DAEF0, 0x40);
        }
    }
}

void d18a_snake18_800CB60C(Snake18Work *work)
{
    int turn;
    int diff;
    int action;

    turn = work->control.turn.vy;
    diff = GV_DiffDirS(turn, d18a_dword_800DAEF0);

    if (diff == 0)
    {
        GM_PlayerStatus &= ~0x10;
        action = work->f8A8->str[1];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        return;
    }
    else if (diff < 0)
    {
        action = work->f8A8->str2[0xA];
    }
    else
    {
        action = work->f8A8->str2[0xB];
    }

    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    turn = GV_NearPhase(turn, d18a_dword_800DAEF0);
    work->control.turn.vy = GV_NearSpeed(turn, d18a_dword_800DAEF0, 0x40);
}

int d18a_snake18_800CB710( Snake18Work *work, int a1 )
{
    MOTION_INFO *info;
    int action;

    info = ( a1 == 1 ) ? &work->m_ctrl.info1 : &work->m_ctrl.info2;
    action = ( a1 == 1 ) ? work->body.action : work->body.action2;

    if ( ( info->frames_left + info->frame ) == 1 )
    {
        return action;
    }

    return -1;
}

void d18a_snake18_800CB760( Snake18Work *work, int arg1 )
{
    if ( arg1 != work->m_ctrl.info1.mask )
    {
        work->m_ctrl.info2.mask = ~arg1;
        work->m_ctrl.info1.mask = arg1;

        if ( ( arg1 == 0xFFFF ) && ( d18a_snake18_800CB710( work, 2 ) >= 0 ) )
        {
            work->m_ctrl.interp = 4;
            work->m_ctrl.info2.field_14 = 2;
        }
    }
}

void d18a_snake18_800CB7BC(Snake18Work *work, int arg1)
{
    work->f854 = arg1;
    work->f858 = 0;
    work->f86E = 0;
    work->f86C = 0;
}

void d18a_snake18_800CB7D0(Snake18Work *work, int arg1)
{
    MATRIX *mat;
    MATRIX  sp10;

    mat = &work->body.objs->objs[arg1].world;

    DG_SetPos(mat);
    DG_MovePos(&d18a_dword_800C3850);
    DG_RotatePos(&d18a_dword_800C3858);
    ReadRotMatrix(&sp10);
    NewBlood(&sp10, 1);
}

void d18a_snake18_800CB838(Snake18Work *work)
{
    if (!(work->f868 & 4) && (GM_PlayerStatus & PLAYER_ATTACK) && (work->f86C != 3))
    {
        work->f85C = (int)(work->f85C | 9);
    }
}

void d18a_snake18_800CB888(Snake18Work *work)
{
    if (work->f90C != 0)
    {
        NewPadVibration(d18a_dword_800C3860, 1);
        work->f90C = (unsigned char)(work->f90C - 1);
    }

    if (work->f90D != 0)
    {
        NewPadVibration(d18a_dword_800C3864, 2);
        work->f90D = (unsigned char)(work->f90D - 1);
        return;
    }

    work->f90E = 0;
}

int d18a_snake18_800CB908(Snake18Work *work, PUNCH *arg1)
{
    TARGET *t = &work->f7EC;
    SVECTOR sp18;
    int     mode;

    GM_SetTarget(t, 4, work->f930, &arg1->size);
    DG_RotVector(&arg1->field_10, &sp18, 1);

    mode = arg1->faint;
    if (mode == 1)
        GM_SetPowerTarget(t, 3, 3, arg1->life, mode, &sp18);
    else
        GM_SetPowerTarget(t, 3, 4, arg1->life, mode, &sp18);

    DG_PutVector(&arg1->field_0, &sp18, 1);
    GM_MoveTarget(t, &sp18);
    return GM_PowerTarget(t);
}

int d18a_snake18_800CB9CC(Snake18Work *arg0, PUNCH *arg1)
{
    SVECTOR sp18;
    TARGET *temp_s1;
    TARGET *temp_v0;

    temp_s1 = &arg0->f7EC;
    GM_SetTarget(temp_s1, 2, arg0->f930, (SVECTOR *)((char *)arg1 + 0x8));
    GM_SetCaptureTarget(temp_s1, arg1->life, arg1->faint, &arg0->f840, &arg0->f848);
    DG_PutVector((SVECTOR *)arg1, &sp18, 1);
    GM_MoveTarget(temp_s1, &sp18);
    temp_v0 = GM_CaptureTarget(temp_s1);
    arg0->f834 = temp_v0;
    return temp_v0 != 0;
}
int d18a_snake18_800CBA64(Snake18Work *work, PUNCH *arg1)
{
    TARGET *target;
    SVECTOR vec;
    TARGET *t;

    target = &work->f7EC;
    GM_SetTarget(target, 0x40, work->f930, (SVECTOR *)((char *)arg1 + 0x8));
    GM_SetCaptureTarget(target, arg1->life, 0, &work->f840, &work->f848);
    DG_PutVector((SVECTOR *)arg1, &vec, 1);
    GM_MoveTarget(target, &vec);
    t = GM_C4Target(target);
    work->f834 = t;
    if (t == NULL)
    {
        return 0;
    }
    if (t->class & 0x20)
    {
        t->damaged &= ~0x40;
        work->f834 = 0;
        return 0;
    }
    return 1;
}
static inline int d18a_snake18_CBB34_check( Snake18Work *work )
{
    if ( work->f8C0 == d18a_snake18_800CE7BC || ( GM_PlayerStatus & ( PLAYER_WATCH | PLAYER_ACT_ONLY | PLAYER_ATTACK ) ) ||
         ( work->f7E4 & 4 ) || dword_8009F46C != 0 )
    {
        return 0;
    }

    return 1;
}

void d18a_snake18_800CBB34( Snake18Work *work )
{
    if ( ( work->pad->press & PAD_TRIANGLE ) && d18a_snake18_CBB34_check( work ) )
    {
        d18a_snake18_800CB34C( work );
    }
}
extern void d18a_snake18_800D3508(Snake18Work *work, int arg1);
void d18a_snake18_800D3774(Snake18Work *work, int arg1);
void d18a_snake18_800D3D0C(Snake18Work *work, int arg1);
extern void d18a_snake18_800D1A6C(Snake18Work *work, int arg1);
extern void d18a_snake18_800D1B3C(Snake18Work *work, int arg1);

static inline void d18a_snake18_StartAnim(Snake18Work *work, void *func)
{
    work->f8AC = func;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

int d18a_snake18_800CBBC8(Snake18Work *work)
{
    unsigned short press, input;
    int            flags;

    press = work->pad->press;
    flags = work->f868;
    input = press;

    if (!(flags & 0x100))
    {
        input = work->pad->status;
    }

    if (press & PAD_CIRCLE)
    {
        if ((work->f8A8->field_10[2] ^ 0x9E) != 0)
        {
            work->f8AC = d18a_snake18_800D3774;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->f7E4 |= 4;
        }
        return 1;
    }

    if (work->f864 >= 0 && *work->f860 == 0)
    {
        return 0;
    }

    if (input & PAD_SQUARE)
    {
        work->f858 = 0;

        if (flags & 0x10)
        {
            work->f8AC = (void *)work->f854;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->f7E4 |= 4;
            return 1;
        }

        if (flags & 0x8)
        {
            d18a_snake18_StartAnim(work, (GM_PlayerStatus & PLAYER_MOVE) ? d18a_snake18_800D1B3C : d18a_snake18_800D1A6C);
        }
        else
        {
            d18a_snake18_StartAnim(work, (input & PAD_CROSS) ? d18a_snake18_800D1B3C : d18a_snake18_800D1A6C);
        }

        GM_PlayerStatus |= PLAYER_ATTACK;
        return 1;
    }

    return 0;
}

void d18a_snake18_800CBD34( Snake18Work *work )
{
    if ( work->f864 != 6 && work->pad->press & PAD_CIRCLE )
    {
        work->f8B4 = d18a_snake18_800CF990;
        work->f8B8 = 0;
        work->f7E4 |= 0x100;
    }
}
extern int bakudan_count_8009F42C;
extern int d18a_dword_800DAEF4;
extern void d18a_snake18_800D22C8(Snake18Work *work, int a1);

void d18a_snake18_800CBD80(Snake18Work *work)
{
    if (work->f864 != 6)
    {
        return;
    }
    if (*work->f860 == 0)
    {
        return;
    }
    if (bakudan_count_8009F42C >= 0x10)
    {
        return;
    }
    if (!(GM_PlayerStatus & 0x10))
    {
        work->control.turn.vy = d18a_dword_800DAEF4;
    }
    if (!(work->pad->press & PAD_Y))
    {
        return;
    }
    if (work->f8B4 == d18a_snake18_800D22C8)
    {
        return;
    }
    if (d18a_snake18_800CB1C8(work) <= 0)
    {
        return;
    }

    work->f900 = 0x1C2;
    work->f8B4 = d18a_snake18_800D22C8;
    work->f8B8 = 0;
    work->f7E4 |= 0x100;
}

void d18a_snake18_800CBE58(Snake18Work *work)
{
    int state = work->f864;
    if (state == 5 || state == 6 || state == 2 || state == 7 || state == 8)
    {
        short *p = work->f860;
        if (*p == 0)
        {
            *p = -1;
            GM_CurrentWeaponId = -1;
            GM_WeaponChanged = 1;
        }
    }
}

static inline int d18a_snake18_CBEC0_check(Snake18Work *work)
{
    unsigned int i;

    if (!(GM_StatusEvent & 1))        return 0;
    if (GM_AlertMode != 0)            return 0;
    if (GM_PlayerStatus & 0x814)      return 0;
    if (GM_PlayerStatus & 0x11002)    return 1;

    for (i = 0; i < 3; i++)
    {
        if ((int)work->f8AC == d18a_dword_800C37E4[i])
        {
            return 1;
        }
    }

    return 0;
}

void d18a_snake18_800CBEC0(Snake18Work *work)
{
    if (d18a_snake18_CBEC0_check(work))
    {
        work->f92C++;
        if ((unsigned short)work->f92C >= 0x78)
        {
            work->f92C = 0;
            work->f8AC = d18a_snake18_800CFB04;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}

void d18a_snake18_800CBF98(Snake18Work *work)
{
    unsigned short counter;
    if (!(GM_StatusEvent & 2)) return;
    if (GM_PlayerStatus & PLAYER_ACT_ONLY) return;

    counter = work->f92E + 1;
    work->f92E = counter;
    if (counter < 300) return;

    work->f92E = 0;
    work->f8B4 = d18a_snake18_800CFD18;
    work->f8B8 = 0;
    work->f7E4 |= 0x100;
}

void d18a_snake18_800CC008()
{
    /* do nothing */
}

extern void d18a_snake18_800CE998(Snake18Work *work, int arg1);

void d18a_snake18_800CC010(Snake18Work *work)
{
    int      match;
    int      status;
    u_short *inside;
    int      n;

    if (!(work->f7E4 & 0x200) &&
        (work->body.action == ((unsigned char *)work->f8A8->str2)[3] ||
         work->body.action == ((unsigned char *)work->f8A8->str2)[4] ||
         work->body.action == ((unsigned char *)work->f8A8->field_08)[0]))
    {
        match = 1;
    }
    else
    {
        match = 0;
    }

    if (match)
    {
        status = GM_PlayerStatus;
        status &= ~2;

        inside = work->control.evt.inside;
        for (n = work->control.evt.n_inside; n > 0; n--)
        {
            if (*inside == (short)0x73D2)
            {
                status |= 2;
            }
            inside++;
        }

        if (status != GM_PlayerStatus)
        {
            if (GM_PlayerStatus & 2)
            {
                GM_PlayerStatus &= ~2;
            }
            else
            {
                if (work->body.action == ((unsigned char *)work->f8A8->field_08)[0] &&
                    work->body.action != ((unsigned char *)work->f8A8->str2)[3])
                {
                    GM_ConfigObjectAction(&work->body,
                                          ((unsigned char *)work->f8A8->str2)[3],
                                          0, 4);
                }

                GM_PlayerStatus |= 2;
                work->f8AC = d18a_snake18_800CE998;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
        }
    }
}

void d18a_snake18_800CC174(Snake18Work *work, GV_MSG *msg)
{
    int             index;
    unsigned short *slots;
    unsigned short *p2;
    int             valB;
    int             valA;
    int             len;

    if (GM_PlayerStatus & 0x4)
    {
        return;
    }
    if (work->f92A == 0)
    {
        return;
    }
    len = msg->message_len;
    if (len < 2)
    {
        return;
    }
    slots = &work->f8D8;
    index = work->f8D8;
    if (index == 4)
    {
        return;
    }

    valA = -1;
    valB = valA;

    slots[index + 1] = msg->message[1];
    p2 = &slots[index + 5];
    if (len < 3)
    {
        *p2 = valB;
    }
    else
    {
        *p2 = msg->message[2];
    }

    if (len < 4)
    {
        goto done;
    }
    valA = msg->message[3];
    if (len >= 5)
    {
        valB = msg->message[4];
    }
    if (len >= 6 && msg->message[5] == 1)
    {
        GM_PlayerStatus &= ~0x2;
        d18a_snake18_800CB42C(work);
    }

done:
    index += 1;
    slots[0] = index;
    slots[9] = valA;
    slots[10] = valB;
}
#ifndef MGS_PC_PORT
extern int printf(/* const char *format, ... */);
#endif
extern const char d18a_aClimbarea_800DA5A8[];
extern const char d18a_aClimbarea_800DA5B8[];
extern const char d18a_aClimbarea_800DA5C8[];
extern const char d18a_aClimbarea_800DA5D8[];
extern const char d18a_aClimbarea_800DA5E8[];
extern const char d18a_aClimbarea_800DA5F8[];
extern const char d18a_aClimbarea_800DA608[];
extern const char d18a_aClimbarea_800DA618[];

int d18a_snake18_800CC288(SVECTOR *pos, short *out)
{
    int vz = pos->vz;
    int vx = pos->vx;

    if (vz >= 0x128F)
    {
        printf(d18a_aClimbarea_800DA5A8);
        *out = 0x800;
        return 0;
    }
    if (vz < -0x4E2)
    {
        printf(d18a_aClimbarea_800DA5B8);
        *out = 0xFE8;
        return 4;
    }
    if (vx < -0x2EE)
    {
        printf(d18a_aClimbarea_800DA5C8);
        *out = 0x400;
        return 3;
    }
    if (vx < 0x4E2)
    {
        printf(d18a_aClimbarea_800DA5D8);
        *out = 0x6D2;
        return 2;
    }
    if (vx < 0x9C4)
    {
        printf(d18a_aClimbarea_800DA5E8);
        *out = 0x480;
        return 1;
    }
    if (vx < 0xCB2)
    {
        printf(d18a_aClimbarea_800DA5F8);
        *out = 0xB42;
        return 7;
    }
    else if (vx < 0x157C)
    {
        printf(d18a_aClimbarea_800DA608);
        *out = 0x911;
        return 6;
    }
    else
    {
        printf(d18a_aClimbarea_800DA618);
        *out = 0xBE8;
        return 5;
    }
}
int d18a_snake18_800CC3C8(int arg0)
{
    switch (arg0)
    {
    case 2:
    case 5:
    case 6:
    case 7:
        return 0;
    case 0:
    case 1:
    case 3:
        return 1;
    case 4:
        return 2;
    }
    return 0;
}

const char d18a_aErrerrerrliquidnearerr_800DA648[] = " Err Err Err Liquid Near Err !! \n";
const char d18a_aSnakeposddd_800DA66C[] = "snake pos1 %d %d %d \n";
const char d18a_aWorkheightdlevelsd_800DA684[] = "work->height %d levels%d \n";
const char d18a_aKore_800DA6A0[] = " kore5 \n ";
const char d18a_aWorkglobaldatad_800DA6AC[] = " work->global_data = %d \n ";
const char d18a_aForceactdirdactiondnactsd_800DA6C8[] = "force act dir=%d action=%d n_acts=%d\n";
const char d18a_aSnakeposddd_800DA6F0[] = "snake pos2 %d %d %d \n";
const char d18a_aSnakesetactiond_800DA708[] = " snake set action = %d \n";
const char d18a_aNextmotiondlocaldatad_800DA724[] = "next motion=%d  local_data=%d\n";
const char d18a_aSnevs_800DA744[] = "sne_18vs";
const char d18a_aPosddd_800DA750[] = "pos %d %d %d\n";
const char d18a_aCeilfloordd_800DA760[] = "ceil floor %d %d\n";
const char d18a_aStatusx_800DA774[] = "status %4x\n";
const char d18a_aWeapond_800DA780[] = "weapon %d\n";
const char d18a_aItemd_800DA78C[] = "item %d\n";
const char d18a_aFlagx_800DA798[] = "flag %4x\n";
const char d18a_aStanced_800DA7A4[] = "stance %d\n";
const char d18a_aKaze_800DA7B0[] = "kaze \n";
const char d18a_aFirst_800DA7B8[] = "first\n";
const char d18a_aSecond_800DA7C0[] = "second\n";
const char d18a_aLsight_800DA7C8[] = "lsight";
extern SVECTOR d18a_dword_800C3868;

int d18a_snake18_800CC410(Snake18Work *work)
{
    SVECTOR near;

    if (work->control.vecs[0].pad == 1)
    {
        return 1;
    }

    if (HZD_OnlineHazardCheck(work->control.map->hzd, &work->control.mov,
                              &d18a_dword_800C3868, HZD_CHK_F_SEGMENT, 4) == 0)
    {
        return 0;
    }

    HZD_GetOnlineVector(&near);

    if (near.vx == 0)
    {
        if (near.vz == 0)
        {
            return 0;
        }
    }
    return 1;
}
int d18a_snake18_800CC490(work)
    Snake18Work *work;
{
    SVECTOR      near;
    SVECTOR      unk;
    u_short      out;
    CONTROL     *ctrl;
    GV_MSG      *msg;
    Snake18Work *w;
    int          zone;
    int          flag;
    int          t;
    int          t2;
    int          t3;
    int          z;
    u_short      o;

    if (!(GM_PlayerStatus & 4))
    {
        if (ctrl || near.vy)
        {
            msg = (GV_MSG *)((int *)&d18a_dword_800DAEA0);
            work->control.msg = msg;
            w = work;
            ctrl = &work->control;
        }
        else
        {
            msg = (GV_MSG *)((int *)&d18a_dword_800DAEA0);
            work->control.msg = msg;
            w = work;
            ctrl = &work->control;
        }
        if (d18a_snake18_800CC410(w) != 0)
        {
            zone = d18a_snake18_800CC288(&ctrl->mov, (short *)&out);
            work->f8F0 = d18a_snake18_800CC3C8(zone);
            flag = (zone & 1) ? 0x20 : 0x10;

            if (HZD_NearHazardCheck(ctrl->map->hzd, &ctrl->mov, 0x1388, 4, flag) == 0)
            {
                printf(d18a_aErrerrerrliquidnearerr_800DA648);
            }
            else
            {
                HZD_GetNearVector(&near);
            }

            ctrl->mov.vx += near.vx;
            ctrl->mov.vy += near.vy;
            ctrl->mov.vz += near.vz;
            work->f938 = ctrl->mov;

            ctrl->step.vx = 0;
            ctrl->step.vz = 0;
            printf(d18a_aSnakeposddd_800DA66C, ctrl->mov.vx, ctrl->mov.vy, ctrl->mov.vz);
            printf(d18a_aWorkheightdlevelsd_800DA684, work->control.height, ctrl->levels[0]);

            if (ctrl->levels[0] < 0x1388)
            {
                ctrl->mov.vx = 0x9C4;
                ctrl->mov.vy = 0x2EE0;
                ctrl->mov.vz = -0x5DC;
                ctrl->levels[0] = 0x2580;
            }

            work->f8F4 = 0;
            *work->f7E8 &= ~8;

            msg->message_len = 5;
            msg->message[0] = 0x937A;
            o = out;
            t = work->f8F0;
            msg->message[2] = o;
            msg->message[3] = out;
            msg->message[4] = 0;
            msg->message[1] = t * 3 + 2;
            msg++;

            msg->message_len = 5;
            msg->message[0] = 0x937A;
            z = 0;
            t2 = work->f8F0 * 3 + 1;
            msg->message[2] = out;
            msg->message[3] = out;
            msg->message[1] = t2;
            msg->message[4] = z;
            msg++;

            msg->message_len = 5;
            msg->message[z] = 0x937A;
            t3 = work->f8F0 * 3;
            msg->message[2] = out;
            msg->message[3] = out;
            msg->message[4] = z;
            msg->message[1] = t3;

            ctrl->n_msg = 3;
            return 3;
        }
    }
    return 0;
}
void d18a_snake18_800CC6CC(Snake18Work *work)
{
    GV_MSG *msg;
    int     n;
    int     count;
    int     code;
    int     arg;

    n = work->control.n_msg;
    if (n == 0)
    {
        n = d18a_snake18_800CC490();
        if (n == 0)
        {
            return;
        }
    }

    count = n;
    msg = work->control.msg + count - 1;
    for (; count > 0; count--, msg--)
    {
        code = msg->message[0];
        arg = msg->message[7];
        switch (code)
        {
        case 0xC77A:
            if (arg >= 2 && (GM_PlayerStatus & PLAYER_INTRUDE))
            {
                d18a_dword_800C37E0 = msg->message[1];
                work->f8C4.f8 = d18a_dword_800C37E0;
                work->f8C4.fC = d18a_dword_800C37E0;
            }
            break;

        case 0xA7DE:
            GV_DestroyActor(&work->actor);
            break;

        case 0x937A:
            d18a_snake18_800CC174(work, msg);
            break;
        }
    }
}
void d18a_snake18_800CC7F4(Snake18Work *work)
{
    if (GM_PlayerStatus & 4)
    {
        return;
    }
    if (work->f92A == 0)
    {
        return;
    }
    if (work->f8D8 == 0)
    {
        return;
    }

    GM_ConfigMotionControl(&work->body, &work->m_ctrl, work->f92A,
                           work->m_segs1, work->m_segs2, &work->control, work->rots);

    work->f8AC = d18a_snake18_800D01D8;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    work->f8EE = work->control.height;
    GM_PlayerStatus |= 4;
    d18a_snake18_800CB378(work);
}

void d18a_snake18_800CC8B0(Snake18Work *work, char arg1)
{
    int    mask = PLAYER_INVINCIBLE;
    short *p    = work->f7E8;
    GM_PlayerStatus |= mask;
    work->f8FC = arg1;
    *p &= 0xFF61;
}

void d18a_snake18_800CC8E0(Snake18Work *arg0)
{
    short *p = arg0->f7E8;
    short v = *p;
    GM_PlayerStatus &= ~PLAYER_INVINCIBLE;
    *p = v | 0x9E;
}

static inline int d18a_snake18_CC90C_check(Snake18Work *work)
{
    if ((work->f7E4 & 1) || (GM_PlayerStatus & 3))
    {
        return 0;
    }
    return 1;
}

static inline int d18a_snake18_CC90C_check2(Snake18Work *work)
{
    if ((work->f7E4 & 2) ||
        (GM_PlayerStatus & 0x1002) ||
        (work->f868 & 0x200) ||
        (work->f89C == 1))
    {
        return 0;
    }
    return 1;
}

void d18a_snake18_800CC90C(Snake18Work *work)
{
    int frames;

    frames = work->f8FC;
    if (frames != 0)
    {
        if (--frames > 0)
        {
            if (d18a_snake18_CC90C_check(work))
            {
                if (frames & 3)
                {
                    work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
                }
                else
                {
                    work->body.objs->flag |= DG_FLAG_INVISIBLE;
                }
            }

            if (GM_Camera.first_person != 0)
            {
                if (!d18a_snake18_CC90C_check2(work))
                {
                    GM_SnakeCamera.position.vy += GV_RandU(16) * frames;
                }
            }
        }
        else
        {
            if (!(work->f7E4 & 0x10000))
            {
                d18a_snake18_800CC8E0(work);
                work->f7E4 &= ~1;
            }
        }

        work->f8FC = frames;
    }
    else
    {
        if (GM_Camera.first_person != 0)
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
        else
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
    }

    frames = work->f8FD;
    if (frames != 0)
    {
        if (--frames == 0)
        {
            d18a_snake18_800CC8E0(work);
            work->f7E4 &= ~0x10000;
        }

        work->f8FD = frames;
    }
}

void d18a_snake18_800CCB0C(TARGET *target)
{
    target->damaged &= ~(TARGET_CAPTURE | TARGET_POWER | TARGET_TOUCH);
    target->damage = 0;
    target->faint = 0;
    target->force = DG_ZeroVector;
}

void d18a_snake18_800CCB50(Snake18Work *work)
{
    int                    hit;
    TARGET                *target;
    int                    state;
    unsigned short         flags;

    if (GM_PlayerStatus & 0x800000)
    {
        d18a_snake18_800CC90C(work);
        return;
    }

    target = (TARGET *)work->f7E8;
    flags = target->damaged;
    if (flags & 6)
    {
        state = target->a_mode;
        if ((work->f7E4 & 2) || (GM_PlayerStatus & 0x1002) || (work->f868 & 0x200) || work->f89C == 1)
        {
            hit = 0;
        }
        else
        {
            hit = 1;
        }

        if (hit)
        {
            GM_PlayerStatus |= 0x100;
            if (work->f834 != NULL)
            {
                work->f834->damaged &= ~2;
                work->f834 = NULL;
                work->f924 = 0;
            }

            d18a_snake18_800CB838(work);
            work->f874->type |= 0x100;
            GM_ConfigMotionAdjust(&work->body, 0);
            GM_ExitBehindCamera();

            if (GM_PlayerStatus & 4)
            {
                work->f8AC = d18a_snake18_800D00E0;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
            else if (flags & 2)
            {
                work->f8AC = d18a_snake18_800CEF44;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
            else if (state == 1 || state == 3)
            {
                work->f8AC = (void *)d18a_snake18_800CF03C;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                GM_SeSet(&work->control.mov, 0x26);

                if (!(GM_GameStatus & 2))
                {
                    NewPadVibration(d18a_dword_800C3800, 1);
                    NewPadVibration(d18a_dword_800C3804, 2);
                }

                work->f7E4 &= ~4;
            }
            else
            {
                work->f904 = target->force;
                work->f8AC = (void *)d18a_snake18_800CF198;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                d18a_snake18_800CB378(work);
                work->f7E4 |= 4;
                GM_SeSet(&work->control.mov, 0x19);

                if (!(GM_GameStatus & 2))
                {
                    NewPadVibration(d18a_dword_800C380C, 1);
                    NewPadVibration(d18a_dword_800C3810, 2);
                }
            }

            work->f900 = 0x1C2;
            GM_PlayerStatus &= 0xFFFC77CF;
            if (work->body.action2 != 0)
            {
                GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
            }
        }
        else
        {
            d18a_snake18_800CC8B0(work, 0x20);
            d18a_snake18_800CB7D0(work, 6);
            GM_SeSet(&work->control.mov, 0x26);
            if (!(GM_GameStatus & 2))
            {
                if (state == 1 || state == 3)
                {
                    NewPadVibration(d18a_dword_800C3800, 1);
                    NewPadVibration(d18a_dword_800C3804, 2);
                }
                else
                {
                    NewPadVibration(d18a_dword_800C380C, 1);
                    NewPadVibration(d18a_dword_800C3810, 2);
                }
            }

            if (((TARGET *)work->f7E8)->vital <= 0)
            {
                work->f8AC = (void *)d18a_snake18_800CF39C;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
        }

        work->f90E = 0xFF;
        work->f90D = 8;
        d18a_snake18_800CCB0C(target);
        return;
    }

    hit = flags & 0x80;
    if (hit)
    {
        d18a_snake18_800CC8B0(work, 0x20);
        d18a_snake18_800CCB0C(target);
        work->f90E = 0xFF;
        work->f90D = 8;
    }
}
extern unsigned short GM_WeaponTypes[];
extern Snake18Type    d18a_dword_800C36C8[];

typedef struct WeaponCreateEntry
{
    void *mCreateActorFn;
    void *mStateFn;
} WeaponCreateEntry;
extern WeaponCreateEntry d18a_dword_800C3878[];

void d18a_snake18_800CCF30(Snake18Work *work)
{
    WeaponCreateEntry *e;
    void *(*fn)(CONTROL *, OBJECT *, int, int *, int);
    int wid;
    void *actor = work->f850;

    if (actor)
    {
        GV_DestroyActor(actor);
    }

    actor = NULL;
    work->f864 = GM_CurrentWeaponId;
    wid = GM_CurrentWeaponId;
    work->f868 = GM_WeaponTypes[wid + 1];

    e = &d18a_dword_800C3878[wid];
    if (GM_CurrentWeaponId >= 0)
    {
        work->f860 = &GM_CurrentWeapon;
    }

    d18a_snake18_800CB7BC(work, (int)e->mStateFn);
    fn = e->mCreateActorFn;
    if (fn)
    {
        actor = fn(&work->control, &work->body, 4, &work->f85C, work->f930);
    }
    work->f850 = actor;

    work->f8A8 = &d18a_dword_800C36C8[GM_CurrentWeaponId];
}

void d18a_snake18_800CD040(Snake18Work *work)
{
    extern int d18a_dword_800C37F0[];
    int flags;
    int status;
    int   tmp;

    if (GM_WeaponChanged == 0)
    {
        return;
    }

    status = GM_PlayerStatus;
    if (status & 0x1104)
    {
        goto fail;
    }
    if (work->f7E4 & 0x10)
    {
        goto fail;
    }
    if (!(work->f868 & 0x200) && (status & 1))
    {
        goto fail;
    }
    if (dword_8009F46C != 0)
    {
        goto fail;
    }

    if (GM_CurrentWeaponId == 4)
    {
        if (!(status & 0x42))
        {
            goto check_item;
        }
fail:
        status = 0;
        goto done;
    }
    else
    {
        if (GM_CurrentWeaponId != 9)
        {
            goto flag_check;
        }
    check_item:
        if (work->f89C == 1)
        {
            goto fail;
        }
    }

flag_check:
    status = 1;
    if (GM_PlayerStatus & 0x10000)
    {
        status = (GM_CurrentWeaponId != 9);
    }

done:
    if (status == 0)
    {
        return;
    }

    GM_WeaponChanged = 0;
    d18a_snake18_800CCF30(work);

    flags = work->f868;
    if (flags & 0x200)
    {
        d18a_snake18_800CB34C(work);
    }
    else if (!(GM_PlayerStatus & 2))
    {
        d18a_snake18_800CB378(work);
    }

    if (flags & 0x20)
    {
        d18a_snake18_StartAnim(work, (void *)work->f854);
    }
    else
    {
        tmp = GM_PlayerStatus;
        if (tmp & 2)
        {
            d18a_snake18_StartAnim(work, d18a_snake18_800CEEAC);
        }
        else if (tmp & 0x10000)
        {
            d18a_snake18_StartAnim(work, (void *)d18a_dword_800C37F0[work->f8FE]);
        }
        else
        {
            d18a_snake18_StartAnim(work, (void *)d18a_dword_800C37E4[work->f8FE]);
        }
    }

    GM_PlayerStatus &= ~0x20810;
    if (work->body.action2 != 0)
    {
        GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
    }
    DG_InvisiblePrim(work->f874);
    work->f7E4 &= ~4;
    work->f7E4 &= ~2;
    if (work->f834 != NULL)
    {
        work->f834->damaged &= ~2;
        work->f834 = NULL;
        work->f924 = 0;
    }
    if (!(GM_PlayerStatus & 0x10000))
    {
        GM_ExitBehindCamera();
    }
}
typedef GV_ACT *(*TSnake18EquipFunc)(CONTROL *, OBJECT *, int);
extern unsigned short GM_ItemTypes[];
extern TSnake18EquipFunc d18a_dword_800C38C8[];
extern int d18a_dword_800C37F0[];
void d18a_snake18_800CFEE8(Snake18Work *work, int arg1);

void d18a_snake18_800CD2C4(Snake18Work *work, int item)
{
    GV_ACT            *actor;
    int                itemType;
    TSnake18EquipFunc *ppfnEquip;
    TSnake18EquipFunc  pfnEquip;

    actor = (GV_ACT *)work->f898;
    if (actor != NULL)
    {
        GV_DestroyActorQuick(actor);
    }

    ppfnEquip = &d18a_dword_800C38C8[item];
    actor = NULL;
    work->f89C = item;
    itemType = work->f8A0 = GM_ItemTypes[item + 1];
    GM_PlayerStatus &= ~0x1000;

    if ((itemType & 0x8000) && (*ppfnEquip != NULL))
    {
        pfnEquip = *ppfnEquip;
        if (item >= 2 && item <= 4)
        {
            GM_PlayerStatus |= 0x1000;
            actor = pfnEquip(&work->control, &work->body, 0);
        }
        else
        {
            actor = pfnEquip(&work->control, &work->body, 6);
        }
    }
    work->f898 = (int)actor;

    if (itemType & 1)
    {
        if (item == 1)
        {
            d18a_snake18_StartAnim(work, d18a_snake18_800CFEE8);
        }
        else
        {
            d18a_snake18_StartAnim(work, d18a_snake18_800CFF5C);
        }
    }
    else if (!(work->f868 & 0x200))
    {
        if (GM_PlayerStatus & 2)
        {
            d18a_snake18_StartAnim(work, d18a_snake18_800CEEAC);
        }
        else if (GM_PlayerStatus & 0x10000)
        {
            d18a_snake18_StartAnim(work, (void *)d18a_dword_800C37F0[work->f8FE]);
        }
        else
        {
            d18a_snake18_StartAnim(work, (void *)d18a_dword_800C37E4[work->f8FE]);
        }
    }

    if (itemType & 2)
    {
        d18a_snake18_800CB34C(work);
    }
    else if (!(work->f868 & 0x200) && !(GM_PlayerStatus & 2))
    {
        d18a_snake18_800CB378(work);
    }
}

void d18a_snake18_800CD4C0(Snake18Work *work)
{
    int flag;
    int status = GM_PlayerStatus;

    if ((status & 0x104) || (work->f7E4 & 0x20))
    {
        flag = 0;
    }
    else if (((unsigned short)GM_CurrentItemId - 2) < 3u && (status & 0x42))
    {
        flag = 0;
    }
    else if (((unsigned short)GM_CurrentItemId - 1) < 4u &&
             ((work->f868 & 0x200) || dword_8009F46C != 0))
    {
        flag = 0;
    }
    else
    {
        flag = 1;
    }

    if (flag)
    {
        if (GM_CurrentItemId != work->f89C)
        {
            d18a_snake18_800CD2C4(work, GM_CurrentItemId);
            GM_PlayerStatus &= ~0x20810;
            if (work->body.action2 != 0)
            {
                GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
            }
            if (work->f834)
            {
                work->f834->damaged &= ~2;
                work->f834 = 0;
                work->f924 = 0;
            }
            work->f7E4 &= ~4;
            work->f7E4 &= ~2;
            DG_InvisiblePrim(work->f874);
            if (!(GM_PlayerStatus & 0x10000))
            {
                GM_ExitBehindCamera();
            }
        }
    }
}
extern void d18a_snake18_800CDD4C(Snake18Work *work);
extern void d18a_snake18_800D1424(Snake18Work *work, int arg1);

void d18a_snake18_800CD64C(Snake18Work *work, int arg1)
{
    int   new_action;
    char *str;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CDD4C;
        work->f8FE = 0;
        work->f8C0 = d18a_snake18_800D1424;

        if (GM_AlertMode == 3 || GM_AlertMode == 4)
        {
            new_action = ((unsigned char *)work->f8A8->str)[1];
        }
        else
        {
            new_action = ((unsigned char *)work->f8A8->str)[0];
        }
        if (work->body.action != new_action)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 4);
        }
    }

    str = work->f8A8->str;
    if (work->body.action == (unsigned char)str[0])
    {
        if (GM_AlertMode == 3 || GM_AlertMode == 4)
        {
            new_action = (unsigned char)str[1];
            if (work->body.action != new_action)
            {
                GM_ConfigObjectAction(&work->body, new_action, 0, 4);
            }
        }
    }

    if (work->control.mov.vy < 0x1770)
    {
        work->control.mov.vx = 0x7D0;
        work->control.mov.vy = 0x2F44;
        work->control.mov.vz = 0x1F4;
    }
}
extern void d18a_snake18_800CDE8C(Snake18Work *work);

void d18a_snake18_800CD768(Snake18Work *work, int arg1)
{
    int new_action;

    if (arg1 != 0)
    {
        return;
    }

    if (work->f8FE == 0)
    {
        GM_SeSet(&work->control.mov, 8);
    }
    work->f8FE = 1;

    work->f8BC = d18a_snake18_800CDE8C;
    work->f8C0 = d18a_snake18_800D1424;
    GM_PlayerStatus |= 0x20;

    new_action = ((unsigned char *)work->f8A8->str)[2];
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }

    work->f904.vy = -0x80;
}

void d18a_snake18_800CD808(Snake18Work *work, int arg1)
{
    int new_action;
    if (arg1 != 0)
    {
        return;
    }
    work->f8FE = 2;
    work->f900 = 0x1C2;
    work->f8BC = d18a_snake18_800CDFC8;
    work->f8C0 = d18a_snake18_800D1424;
    GM_PlayerStatus |= PLAYER_GROUND;
    new_action = ((unsigned char *)work->f8A8->str)[3];
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }
}
extern void d18a_snake18_800CE09C(Snake18Work *work);

void d18a_snake18_800CD888(Snake18Work *work, int arg1)
{
    int new_action;

    if (arg1 != 0)
    {
        return;
    }

    work->f8BC = d18a_snake18_800CE09C;
    work->f8C0 = d18a_snake18_800D1424;
    GM_PlayerStatus |= 0x10;

    if (GM_AlertMode == 3)
    {
        new_action = ((unsigned char *)work->f8A8->str2)[9];
    }
    else
    {
        new_action = ((unsigned char *)work->f8A8->str2)[0];
    }

    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }
}

void d18a_snake18_800CD930(Snake18Work *work, int arg1)
{
    int new_action;
    if (arg1 != 0)
    {
        return;
    }
    work->f900 = 0x1C2;
    work->f8BC = d18a_snake18_800CE210;
    work->f8C0 = d18a_snake18_800D1424;
    GM_PlayerStatus |= PLAYER_MOVE;
    new_action = ((unsigned char *)work->f8A8->str2)[3];
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }
}

void d18a_snake18_800CE38C(Snake18Work *work);
void d18a_snake18_800CD9A8(Snake18Work *work, int arg1)
{
    SVECTOR *vec;
    int      action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE38C;
        work->f8C0 = d18a_snake18_800D1598;
        GM_PlayerStatus |= PLAYER_CAUTION;
        work->f8FE = 0;

        action = work->f8A8->str[4];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        work->f900 = 300;
        work->control.turn.vy = d18a_dword_800DAEF4 - 0x800;
    }

    if (!(GM_GameStatus & STATE_BEHIND_CAMERA) && (d18a_dword_800DAEF4 - 0x800) != work->control.rot.vy)
    {
        work->f912 = 0;
        work->control.turn.vy = d18a_dword_800DAEF4 - 0x800;
    }

    GM_CheckBehindCamera(work->control.map->hzd, &work->control);

    if (work->f912 < 8)
    {
        vec = d18a_dword_800DAEF8;
        if (vec != NULL)
        {
            work->control.step.vx += vec->vx / 8;
            work->control.step.vz += vec->vz / 8;
            work->f912++;
        }
    }
}
void d18a_snake18_800CE4E4(Snake18Work *work, int arg1);

void d18a_snake18_800CDB04(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE4E4;
        GM_PlayerStatus |= 0x10010;
        work->f8C0 = d18a_snake18_800D1598;

        if (work->f924 == 2)
        {
            action = ((unsigned char *)work->f8A8->str2)[5];
        }
        else
        {
            action = ((unsigned char *)work->f8A8->str2)[6];
        }

        work->f924 = 0;

        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        work->control.turn.vy = *(unsigned short *)&d18a_dword_800DAEF4 - 0x800;
    }

    if (arg1 < 8 && d18a_dword_800DAEF8 != NULL)
    {
        work->control.step.vx += d18a_dword_800DAEF8->vx / 8;
        work->control.step.vz += d18a_dword_800DAEF8->vz / 8;
    }
}
void d18a_snake18_800CDC3C(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        work->f8FE = 1;
        work->f8BC = d18a_snake18_800CE6B0;
        work->f8C0 = d18a_snake18_800D1598;
        GM_PlayerStatus |= 0x10020;

        action = ((unsigned char *)work->f8A8->str)[5];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->f900 = 300;
    }

    GM_CheckBehindCamera(work->control.map->hzd, &work->control);

    if (arg1 < 8 && d18a_dword_800DAEF8 != NULL)
    {
        work->control.step.vx += d18a_dword_800DAEF8->vx / 8;
        work->control.step.vz += d18a_dword_800DAEF8->vz / 8;
    }
}
void d18a_snake18_800CDD4C(Snake18Work *work)
{
    int action;

    if (d18a_snake18_800CBBC8(work) != 0)
    {
        return;
    }

    if (work->pad->press & 0x40)
    {
        work->f8AC = d18a_snake18_800CD768;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (work->f910 > 0)
    {
        work->f910--;
    }
    if (work->f910 != 0 || d18a_dword_800DAEF0 < 0)
    {
        return;
    }

    if (d18a_dword_800DAF0C == 1)
    {
        work->f8AC = d18a_snake18_800CD9A8;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (GM_AlertMode == 3)
    {
        action = ((unsigned char *)work->f8A8->str)[1];
    }
    else
    {
        action = ((unsigned char *)work->f8A8->str)[0];
    }
    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    work->control.turn.vy = d18a_dword_800DAEF0;
    work->f8AC = d18a_snake18_800CE7C4;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
void d18a_snake18_800CE834(Snake18Work *work, int arg1);
void d18a_snake18_800CDE8C(Snake18Work *arg0)
{
    Snake18Work *work;
    register int tmp asm("v0");
    register int status asm("v1");
    register int dir asm("a0");
    int mask;
    int status_base;

    work = arg0;
    if (work->pad->press & 0x40)
    {
        GM_SeSet(&work->control.mov, 8);
        tmp = (int)d18a_snake18_800CD64C;
        goto set_state_clear_move;
    }

    dir = d18a_dword_800DAEF0;
    if (dir < 0)
    {
        return;
    }

    status = d18a_dword_800DAF0C;
    tmp = 1;
    if (status == tmp)
    {
        tmp = (int)d18a_snake18_800CDC3C;
        work->f8AC = (void *)tmp;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    tmp = work->control.turn.vy;
    if (dir != tmp)
    {
        tmp = dir - tmp;
        status = tmp & 0xFFF;
        if (status >= 0x801)
        {
            status -= 0x1000;
        }
        tmp = status;
        if (status < 0)
        {
            tmp = -tmp;
        }
        if (tmp < 0)
        {
            tmp += 0x1FF;
        }
        tmp >>= 9;
        status = *(unsigned short *)&d18a_dword_800DAEF0;
        tmp += 1;
        work->f910 = (short)tmp;
        work->control.turn.vy = (short)status;
        return;
    }

    tmp = work->f910;
    status = *(unsigned short *)&work->f910;
    if (tmp > 0)
    {
        tmp = status - 1;
        work->f910 = (short)tmp;
    }

    tmp = work->f910;
    if (tmp != 0)
    {
        return;
    }

    tmp = (int)d18a_snake18_800CE834;

set_state_clear_move:
    status_base = (int)&GM_PlayerStatus;
    work->f8AC = (void *)tmp;
    tmp = *(int *)status_base;
    mask = ~PLAYER_SQUAT;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    tmp &= mask;
    *(int *)status_base = tmp;
}
void d18a_snake18_800CDFC8(Snake18Work *work)
{
    if (work->pad->press & 0x40)
    {
        if (d18a_snake18_800CAF20(work) == 0)
        {
            work->f900 = 0x1C2;
            work->f8AC = d18a_snake18_800CE8E0;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_PlayerStatus &= ~0x40;
            return;
        }
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        return;
    }

    if (d18a_dword_800DAF0C == 1)
    {
        work->f8AC = d18a_snake18_800CDC3C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x40;
        return;
    }

    work->f8AC = d18a_snake18_800CD930;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
void d18a_snake18_800CE09C(Snake18Work *work)
{
    int action;
    int vy;

    if (d18a_snake18_800CBBC8(work) != 0)
    {
        return;
    }

    if (work->pad->press & 0x40)
    {
        work->f8AC = (void *)d18a_snake18_800CD768;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x10;
        return;
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        if (++work->f912 >= 5)
        {
            work->f8AC = (void *)d18a_snake18_800CD64C;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_PlayerStatus &= ~0x10;
            return;
        }
    }
    else
    {
        work->f912 = 0;
    }

    if (d18a_dword_800DAF0C == 1)
    {
        work->f8AC = (void *)d18a_snake18_800CD9A8;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x10;
        return;
    }

    work->f910 = 0;
    if (GM_AlertMode == 3)
    {
        action = ((unsigned char *)work->f8A8->str2)[9];
    }
    else
    {
        action = ((unsigned char *)work->f8A8->str2)[0];
    }

    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        vy = work->control.turn.vy;
        work->control.turn.vy = vy;
    }
    else
    {
        work->control.turn.vy = vy = d18a_snake18_800CAEC0(work, d18a_dword_800DAEF0);
    }

    d18a_snake18_800CB228(work, vy);
}
void d18a_snake18_800CE210(Snake18Work *work)
{
    int            direction;
    int            action;
    unsigned char *actions;
    int            action3;
    int            action2;

    if (work->pad->press & 0x40)
    {
        if (d18a_snake18_800CAF20(work) == 0)
        {
            work->f900 = 0x1C2;
            work->f8AC = d18a_snake18_800CE8E0;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_PlayerStatus &= ~0x50;
            return;
        }
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        work->f8AC = d18a_snake18_800CD808;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x10;
        return;
    }

    if (d18a_dword_800DAF0C == 1 && d18a_snake18_800CAF20(work) == 0)
    {
        work->f8AC = d18a_snake18_800CDC3C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x50;
        return;
    }

    actions = (unsigned char *)work->f8A8->str2;
    action2 = actions[4];
    action3 = actions[3];

    if (work->body.action == action2)
    {
        direction = d18a_dword_800DAEF0 + 0x800;
    }
    else
    {
        direction = d18a_dword_800DAEF0;
    }

    if (d18a_snake18_800CAC68(work->control.turn.vy, direction) == 3)
    {
        direction += 0x800;
        if (work->body.action != (action = action3))
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        else if (work->body.action != (action = action2))
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
    }

    work->control.turn.vy = d18a_snake18_800CAEC0(work, direction);
}
void d18a_snake18_800CE38C(Snake18Work *work)
{
    if (work->f910 != 0)
    {
        work->f910--;
    }

    if (d18a_dword_800DAF0C == 0 && work->f910 == 0)
    {
        work->f900 = 450;
        GM_PlayerStatus &= ~PLAYER_CAUTION;
        d18a_snake18_StartAnim(work, d18a_snake18_800CD64C);
        GM_ExitBehindCamera();
        return;
    }

    if (work->pad->press & PAD_CROSS)
    {
        d18a_snake18_StartAnim(work, d18a_snake18_800CDC3C);
        return;
    }

    if (d18a_dword_800DAF0C == 2 || d18a_dword_800DAF0C == 4)
    {
        if (d18a_snake18_800CB134(work) == 0 && !(GM_GameStatus & STATE_BEHIND_CAMERA))
        {
            d18a_snake18_StartAnim(work, d18a_snake18_800CDB04);
            work->f924 = d18a_dword_800DAF0C;
        }
    }

    d18a_snake18_800CBD34(work);
    d18a_snake18_800CBD80(work);
}
void d18a_snake18_800CE4E4(Snake18Work *work, int arg1)
{
    int action;
    int status;

    if (work->f910 != 0)
    {
        work->f910--;
    }

    if (d18a_dword_800DAF0C == 0 && work->f910 == 0)
    {
        status = GM_PlayerStatus;
        work->f900 = 450;
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus = status & ~0x10010;
        GM_ExitBehindCamera();
        return;
    }

    GM_CheckBehindCamera(work->control.map->hzd, &work->control);

    if (work->pad->press & 0x40)
    {
        work->f8AC = d18a_snake18_800CDC3C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x10;
        return;
    }

    if (d18a_dword_800DAF0C == 1 || d18a_snake18_800CB134(work) != 0 || (GM_GameStatus & 0x10))
    {
        work->f8AC = d18a_snake18_800CD9A8;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x10;
        return;
    }

    work->control.turn.vy = *(unsigned short *)&d18a_dword_800DAEF4 - 0x800;
    d18a_snake18_800CBD34(work);
    d18a_snake18_800CBD80(work);

    if (d18a_dword_800DAF0C == 2)
    {
        action = ((unsigned char *)work->f8A8->str2)[5];
    }
    else
    {
        action = ((unsigned char *)work->f8A8->str2)[6];
    }

    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }
}
void d18a_snake18_800CE6B0(Snake18Work *work, int arg1)
{
    int status;

    if (work->f910 != 0)
    {
        work->f910--;
    }

    if (d18a_dword_800DAF0C == 0 && work->f910 == 0)
    {
        status = 0x1C2;
        work->f900 = status;
        GM_PlayerStatus &= ~0x10000;
        status = (int)d18a_snake18_800CD768;
        work->f8AC = (void *)status;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_ExitBehindCamera();
        return;
    }

    if (work->pad->press & 0x40)
    {
        work->f8AC = d18a_snake18_800CD9A8;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x20;
    }

    work->control.turn.vy = *(unsigned short *)&d18a_dword_800DAEF4 - 0x800;
    d18a_snake18_800CBD34(work);
    d18a_snake18_800CBD80(work);
}

void d18a_snake18_800CE7BC(void)
{
    /* do nothing */
}

void d18a_snake18_800CE7C4(Snake18Work *work, int arg1)
{
    int new_action;
    if (arg1 != 0)
    {
        return;
    }
    work->f8BC = d18a_snake18_800CED2C;
    work->f8C0 = d18a_snake18_800D1424;
    GM_PlayerStatus |= PLAYER_MOVE;
    new_action = ((unsigned char *)work->f8A8->str2)[1];
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }
}
void d18a_snake18_800CE834(Snake18Work *work, int arg1)
{
    int new_action;

    if (arg1 == 0)
    {
        GM_SeSet(&work->control.mov, 8);
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        GM_PlayerStatus |= 0x40;
        new_action = ((unsigned char *)work->f8A8->field_08)[0];
        if (work->body.action != new_action)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 4);
        }
        work->f8FE = 2;
    }

    if (work->body.is_end != 0)
    {
        work->f8AC = d18a_snake18_800CD808;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
extern void d18a_snake18_800CD64C(Snake18Work *work, int arg1);

void d18a_snake18_800CE8E0(Snake18Work *work, int arg1)
{
    int new_action;

    if (arg1 == 0)
    {
        GM_SeSet(&work->control.mov, 8);
        work->f8FE = 0;
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        new_action = ((unsigned char *)work->f8A8->field_08)[2];
        if (work->body.action != new_action)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 4);
        }
    }

    if (arg1 == 2)
    {
        work->control.turn.vx = 0;
    }

    if (work->body.is_end != 0)
    {
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
extern void d18a_snake18_800CEDB0(Snake18Work *work);
extern void d18a_snake18_800CEF0C(Snake18Work *work, int arg1);
extern const char d18a_aKore_800DA6A0[];
#ifndef MGS_PC_PORT
extern int printf(/* const char *format, ... */);
#endif

void d18a_snake18_800CE998(Snake18Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CEDB0;
        work->f8C0 = d18a_snake18_800CE7BC;
        d18a_snake18_800CC8B0(work, 0);
        work->f7E4 |= 0x232;
        if (GM_PlayerStatus & 2)
        {
            d18a_snake18_800CB3E8(work);
        }
        else
        {
            d18a_snake18_800CB42C(work);
        }
    }

    if (arg1 != 0x18)
    {
        return;
    }

    printf(d18a_aKore_800DA6A0);
    d18a_snake18_800CC8E0(work);
    work->f7E4 &= ~0x232;

    if (GM_PlayerStatus & 2)
    {
        work->f8AC = d18a_snake18_800CEF0C;
    }
    else
    {
        work->f8AC = d18a_snake18_800CD930;
    }
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
extern void d18a_snake18_800D1A6C(Snake18Work *work, int arg1);

void d18a_snake18_800CEA84(Snake18Work *work, int arg1)
{
    int            new_action;
    unsigned short save_924;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        new_action = ((unsigned char *)work->f8A8->field_10)[3];
        if (work->body.action != new_action)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 2);
        }

        work->m_ctrl.info2.mask = -1;
        work->f7E4 |= 6;
        save_924 = work->f924;
        work->m_ctrl.info1.mask = 0;
        work->f924 = 0;
        GM_PlayerStatus &= ~0x800;
        work->control.turn.vy = save_924;
    }

    if (work->body.is_end != 0)
    {
        work->f858 = 0;
        GM_PlayerStatus |= 0x800;
        work->f7E4 &= ~6;
        GM_SeSet(&work->control.mov, 0x2F);

        work->f8AC = d18a_snake18_800D1A6C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void d18a_snake18_800D2A80(Snake18Work *work, int arg1);

void d18a_snake18_800CEB78(Snake18Work *work, int arg1)
{
    int mask;
    int new_action;

    if (arg1 == 0)
    {
        mask = (GM_PlayerStatus & 0x10) ? 0x3FE : 0xFFFF;
        new_action = ((unsigned char *)work->f8A8->field_10)[0];
        if (work->body.action2 != new_action)
        {
            GM_ConfigObjectOverride(&work->body, new_action, 0, 4, mask);
        }
        work->f910 = 0;
    }

    if (work->pad->release & 0x80)
    {
        work->f910 = 1;
    }

    if (work->pad->status & 0x80)
    {
        work->f86E += 1;
    }
    else
    {
        work->f86E = 0;
    }

    if (arg1 == 4)
    {
        d18a_snake18_800CB7BC(work, (int)d18a_snake18_800D2A80);
    }
}
void d18a_snake18_800CEC68(Snake18Work *work)
{
    GM_PlayerStatus |= 0; /* no-op flag update kept: retail has the dead load */
    work->f8BC = d18a_snake18_800CE7BC;
    work->f8C0 = d18a_snake18_800CE7BC;
    if (d18a_snake18_800CBA64(work, (PUNCH *)&d18a_dword_800C3900) != 0)
    {
        d18a_snake18_StartAnim(work, d18a_snake18_800D20EC);
    }
    else
    {
        d18a_snake18_StartAnim(work, d18a_snake18_800D200C);
    }
}
void d18a_snake18_800D3508(Snake18Work *work, int arg1);
void d18a_snake18_800D37FC(Snake18Work *work, int arg1);

void d18a_snake18_800CECE0(Snake18Work *work)
{
    work->f8BC = d18a_snake18_800CE7BC;
    work->f8C0 = d18a_snake18_800CE7BC;
    if (d18a_dword_800DAEF0 >= 0)
    {
        work->f8AC = d18a_snake18_800D3508;
    }
    else
    {
        work->f8AC = d18a_snake18_800D37FC;
    }
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
extern void d18a_snake18_800CD64C(Snake18Work *work, int arg1);

void d18a_snake18_800CED2C(Snake18Work *work, int arg1)
{
    if (arg1 == 2 && d18a_dword_800DAEF0 >= 0)
    {
        work->f8AC = d18a_snake18_800CD888;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (work->body.is_end == 0)
    {
        return;
    }

    work->f8AC = d18a_snake18_800CD64C;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_PlayerStatus &= ~0x10;
}
extern void d18a_snake18_800CE8E0(Snake18Work *work, int arg1);

void d18a_snake18_800CEDB0(Snake18Work *work)
{
    if (GM_PlayerStatus & 2)
    {
        return;
    }
    if (!(work->pad->press & PAD_B))
    {
        return;
    }
    if (d18a_snake18_800CAF20(work) != 0)
    {
        return;
    }
    work->f900 = 0x1C2;
    d18a_snake18_800CC8E0(work);
    work->f8AC = d18a_snake18_800CE8E0;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_PlayerStatus &= ~0x50;
    work->f7E4 &= ~0x212;
}
void d18a_snake18_800CEE60(Snake18Work *work)
{
    int arg;
    if (((unsigned char *)&work->f7E4)[1] & 1)
    {
        arg = work->f8B8;
        work->f8B8 = arg + 1;
        ((void (*)(Snake18Work *, int))work->f8B4)(work, arg);
    }
}

void d18a_snake18_800CEEAC(Snake18Work *work, int arg1)
{
    if (arg1 != 0)
    {
        return;
    }

    {
        Snake18Type *t = work->f8A8;
        int new_act;
        work->f8BC = d18a_snake18_800D09B4;
        work->f8C0 = d18a_snake18_800D1750;
        new_act = (unsigned char)t->str[3];
        if (work->body.action != new_act)
        {
            GM_ConfigObjectAction(&work->body, new_act, 0, 4);
        }
    }
}

void d18a_snake18_800CEF0C(Snake18Work *work, int arg1)
{
    int status;

    if (arg1 != 0)
    {
        return;
    }

    work->f8BC = d18a_snake18_800D0A10;
    status = GM_PlayerStatus;
    work->f8C0 = d18a_snake18_800D1750;
    GM_PlayerStatus = status | PLAYER_MOVE;
}

extern void d18a_snake18_800CF744(Snake18Work *work, int arg1);

void d18a_snake18_800CEF44(Snake18Work *work, int arg1)
{
    int new_action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        d18a_snake18_800CC8B0(work, 0);
        new_action = ((unsigned char *)work->f8A8->field_0C)[9];
        if (work->body.action != new_action)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 4);
        }
    }
    if (arg1 == 0x14)
    {
        GM_SeSet(&work->control.mov, 0x26);
    }
    if (arg1 == 0x2D)
    {
        GM_SeSet(&work->control.mov, 0x33);
    }
    if (work->body.is_end != 0)
    {
        d18a_snake18_800CC8B0(work, 0x20);
        work->f924 = 2;
        work->f8AC = d18a_snake18_800CF744;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~PLAYER_DAMAGED;
    }
}
void d18a_snake18_800CF03C(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800D1814;

        if (((TARGET *)work->f7E8)->vital <= 0)
        {
            d18a_snake18_StartAnim(work, d18a_snake18_800CF39C);
            return;
        }

        if (work->f8FE == 2)
        {
            action = work->f8A8->field_0C[8];
        }
        else if (GV_Time & 1)
        {
            action = work->f8A8->field_0C[0];
            work->f8FE = 0;
        }
        else
        {
            action = work->f8A8->field_0C[1];
            work->f8FE = 0;
        }

        work->body.action = -1;
        if (action != -1)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        d18a_snake18_800CB7D0(work, 6);
    }

    if (work->body.is_end != 0)
    {
        d18a_snake18_800CC8B0(work, 0x20);
        GM_PlayerStatus &= ~PLAYER_DAMAGED;
        if (work->f8FE == 2)
        {
            d18a_snake18_StartAnim(work, d18a_snake18_800CD808);
        }
        else
        {
            d18a_snake18_StartAnim(work, d18a_snake18_800CD64C);
        }
    }
}
void d18a_snake18_800CF198(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        if (((TARGET *)work->f7E8)->vital <= 0 && GM_GameOverTimer == 0)
        {
            GM_SeSet(&work->control.mov, 0x1A);
            GM_GameOver();
            GM_GameOverTimer = -3;
        }

        if (work->f8FE == 2)
        {
            d18a_snake18_800CB7D0(work, 6);
            goto set_state;
        }

        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800D1814;
        d18a_snake18_800CC8B0(work, 0);

        if (GV_Time & 1)
        {
            action = ((unsigned char *)work->f8A8->field_0C)[2];
            work->f924 = 1;
        }
        else
        {
            action = ((unsigned char *)work->f8A8->field_0C)[3];
            work->f924 = 2;
        }

        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        d18a_snake18_800CB7D0(work, 6);
    }

    if (work->body.is_end != 0)
    {
set_state:
        GM_PlayerStatus &= ~PLAYER_DAMAGED;
        d18a_snake18_800CC8B0(work, 0x20);
        work->f8AC = d18a_snake18_800CF744;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (arg1 < 0xC && work->f924 == 1)
    {
        work->control.turn.vy += 0xAA;
    }

    if (arg1 >= 0x11)
    {
        GV_NearExp8V(&work->f904, &DG_ZeroVector, 3);
    }

    if (arg1 == 0x18 && work->f8FE == 0)
    {
        GM_SeSetMode(&work->control.mov, 0x33, 1);
    }

    work->control.step.vx = work->f904.vx;
    work->control.step.vz = work->f904.vz;
}
void d18a_snake18_800CF39C(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        GM_SeSet(&work->control.mov, 0x1A);
        GM_GameStatus |= 0x10000000;
        work->f7E4 |= 0x12;

        if ((unsigned int)(unsigned short)(work->f924 - 1) >= 2)
        {
            work->f924 = 1;
        }

        if (work->f8FE == 2)
        {
            if (work->f924 == 1)
            {
                action = ((unsigned char *)work->f8A8->field_0C)[10];
            }
            else
            {
                action = ((unsigned char *)work->f8A8->field_0C)[12];
            }
        }
        else
        {
            work->f924 = 1;
            action = ((unsigned char *)work->f8A8->field_0C)[13];
        }

        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        d18a_snake18_800CC8B0(work, 0);

        if (GM_GameOverTimer == 0)
        {
            GM_GameOver();
            GM_GameOverTimer = -3;
        }
    }

    if (work->body.is_end != 0)
    {
        printf(d18a_aWorkglobaldatad_800DA6AC, work->f924);
        if (work->f924 == 1)
        {
            action = ((unsigned char *)work->f8A8->field_0C)[4];
        }
        else
        {
            action = ((unsigned char *)work->f8A8->field_0C)[5];
        }
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        work->f8AC = d18a_snake18_800CF718;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        if (GM_GameOverTimer == -3)
        {
            GM_GameOverTimer = 1;
        }
    }
}
void d18a_snake18_800CF574(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        d18a_snake18_800CC8B0(work, 0);
        GM_GameStatus |= 0x10000000;
        work->f7E4 |= 0x12;

        if ((unsigned int)(unsigned short)(work->f924 - 1) >= 2)
        {
            work->f924 = 1;
        }

        if (work->f924 == 1)
        {
            action = ((unsigned char *)work->f8A8->field_0C)[11];
        }
        else
        {
            action = ((unsigned char *)work->f8A8->field_0C)[12];
        }
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        if (GM_GameOverTimer == 0)
        {
            GM_GameOver();
            GM_GameOverTimer = -3;
        }
    }

    if (arg1 == 0x2D && GM_GameOverTimer == -3)
    {
        GM_GameOverTimer = 1;
    }

    if (work->body.is_end != 0)
    {
        if (work->f924 == 1)
        {
            action = ((unsigned char *)work->f8A8->field_0C)[4];
        }
        else
        {
            action = ((unsigned char *)work->f8A8->field_0C)[5];
        }
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        work->f8AC = d18a_snake18_800CF718;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void d18a_snake18_800CF718(int arg0, int arg1)
{
    if (arg1 == 0x258)
    {
        GM_GameOverTimer = 0;
        GM_GameOver();
    }
}

void d18a_snake18_800CF744(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 != 0)
    {
        return;
    }

    work->f8FE = 2;
    work->f7E4 |= 0x12;
    GM_PlayerStatus |= 0x240;

    if ((unsigned int)(unsigned short)work->f924 - 1 >= 2)
    {
        work->f924 = 1;
    }

    if (work->f924 == 1)
    {
        action = ((unsigned char *)work->f8A8->field_0C)[4];
    }
    else
    {
        action = ((unsigned char *)work->f8A8->field_0C)[5];
    }

    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    if (((TARGET *)work->f7E8)->vital <= 0)
    {
        work->f8AC = d18a_snake18_800CF574;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else
    {
        work->f8BC = d18a_snake18_800D0AF8;
        work->f8C0 = d18a_snake18_800D1814;
    }
}
void d18a_snake18_800CF850(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800D1814;
        GM_PlayerStatus &= ~0x40;
        d18a_snake18_800CC8B0(work, 0);

        if (work->f924 == 1)
        {
            action = ((unsigned char *)work->f8A8->field_0C)[6];
        }
        else
        {
            action = ((unsigned char *)work->f8A8->field_0C)[7];
        }

        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->f924 = 0;
    }

    if (arg1 == 2)
    {
        work->control.turn.vx = 0;
        work->f8FE = 0;
    }

    if (work->body.is_end != 0)
    {
        work->f7E4 &= ~0x16;
        d18a_snake18_800CC8B0(work, 0x18);
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->f7E4 |= 1;
        GM_PlayerStatus &= ~0x200;
    }
}
void d18a_snake18_800CF990(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        GM_PlayerStatus |= 0x20000;

        if (d18a_dword_800DAF0C == 4)
        {
            action = ((unsigned char *)work->f8A8->str)[7];
        }
        else
        {
            action = ((unsigned char *)work->f8A8->str)[6];
        }

        GM_ConfigObjectOverride(&work->body, action, 0, 4, 0x3FE);
        GM_SeSet(&work->control.mov, 0x37);

        GM_SetNoise(100, 16, &work->control.mov);
    }

    if (work->body.time2 != 0 || work->body.action2 == 0)
    {
        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
        }

        work->f8B4 = 0;
        GM_PlayerStatus &= ~0x20000;
        work->f7E4 &= ~0x100;
    }
}
void d18a_snake18_800CFB04(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800D198C;

        if (GM_PlayerStatus & 0x1000)
        {
            action = ((unsigned char *)work->f8A8->field_18)[7];
        }
        else
        {
            action = ((unsigned char *)work->f8A8->field_14)[0];
        }

        if (action == 0x9E || work->f8FE == 2)
        {
            work->f910 = 0x20;
        }
        else if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        GM_SeSet(&work->control.mov, 0x37);
        GM_SetNoise(100, 16, &work->control.mov);
    }

    if (work->f910 != 0)
    {
        work->f910--;
        if (work->f910 == 0)
        {
            if (GM_PlayerStatus & 2)
            {
                work->f8AC = d18a_snake18_800CEEAC;
                goto named_cleanup;
            }
            goto default_callback;
        }
        GM_SnakeCamera.position.vy += GV_RandU(16) * work->f910;
    }
    else if (work->body.is_end != 0)
    {
        if (GM_PlayerStatus & 0x1000)
        {
            work->f8AC = d18a_snake18_800CFF5C;

        named_cleanup:
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
        else
        {
        default_callback:
            work->f8AC = (void *)d18a_dword_800C37E4[work->f8FE];
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}
void d18a_snake18_800CFD18(Snake18Work *work, int arg1)
{
    int action;
    int special;

    if (arg1 == 0)
    {
        special = work->f8FE == 2;

        if (GM_PlayerStatus & 0x1000)
        {
            action = ((unsigned char *)work->f8A8->field_18)[7];
        }
        else
        {
            action = ((unsigned char *)work->f8A8->field_14)[0];
        }

        if (action == 0x9E || special == 1)
        {
            GM_SeSet(&work->control.mov, 0x37);
            GM_SetNoise(100, 16, &work->control.mov);
            goto cleanup;
        }

        GM_ConfigObjectOverride(&work->body, action, 0, 4, 0x3FE);
        GM_SeSet(&work->control.mov, 0x37);
        GM_SetNoise(100, 16, &work->control.mov);
    }

    if (work->body.time2 != 0)
    {
        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
        }

    cleanup:
        work->f8B4 = 0;
        work->f7E4 &= ~0x100;
    }
}

void d18a_snake18_800CFEE8(Snake18Work *work, int arg1)
{
    int new_action;
    if (arg1 != 0)
    {
        return;
    }
    work->f8BC = d18a_snake18_800CE7BC;
    work->f8C0 = d18a_snake18_800CE7BC;
    new_action = d18a_snake18_800CB280(work, work->f8FE);
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }
    GM_PlayerStatus &= ~PLAYER_MENU_DISABLE;
}

void d18a_snake18_800CFF5C(Snake18Work *work, int arg1)
{
    char *p_a8;
    char *p;
    int   new_action;
    if (arg1 != 0)
    {
        return;
    }
    work->f8BC = d18a_snake18_800D0B4C;
    p_a8 = (char *)work->f8A8;
    work->f8C0 = d18a_snake18_800D18EC;
    work->f8FE = 0;
    p = *(char **)(p_a8 + 0x18);
    GM_PlayerStatus &= ~(PLAYER_GROUND | PLAYER_SQUAT);
    new_action = ((unsigned char *)p)[2];
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }
}

void d18a_snake18_800CFFD4(Snake18Work *work, int arg1)
{
    char *p_a8;
    char *p;
    int   new_action;
    if (arg1 != 0)
    {
        return;
    }
    work->f8BC = d18a_snake18_800D0B84;
    p_a8 = (char *)work->f8A8;
    work->f8C0 = d18a_snake18_800D18EC;
    p = *(char **)(p_a8 + 0x18);
    GM_PlayerStatus |= PLAYER_MOVE;
    new_action = ((unsigned char *)p)[3];
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }
    GM_ConfigControlInterp(&work->control, 4);
}
void d18a_snake18_800D0054(Snake18Work *work, int arg1)
{
    int new_action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;

        new_action = ((unsigned char *)work->f8A8->field_18)[4];
        if (work->body.action != new_action)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 4);
        }
    }

    if (work->body.is_end != 0)
    {
        work->f8AC = d18a_snake18_800CFF5C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
extern void d18a_snake18_800D1814(Snake18Work *work);
extern void d18a_snake18_800D01D8(Snake18Work *work, int arg1);

void d18a_snake18_800D00E0(Snake18Work *work, int arg1)
{
    int new_action;

    if (arg1 == 0)
    {
        GM_SeSet(&work->control.mov, 0x26);
        GM_ConfigControlHazard(&work->control, 0, -2, -2);
        work->f900 = -2;
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800D1814;
        d18a_snake18_800CC8B0(work, 0);
        work->body.action = -1;
        new_action = work->f8F0 + 9;
        if (new_action != -1)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 4);
        }
        d18a_snake18_800CB7D0(work, 4);
    }

    if (work->body.is_end != 0)
    {
        work->f8AC = d18a_snake18_800D01D8;
        work->f8F4 = 1;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x100;
    }
}
extern unsigned char  d18a_dword_800C381C[];
extern unsigned char  d18a_dword_800C3824[];
extern unsigned char  d18a_dword_800C382C[];
extern unsigned char  d18a_dword_800C3834[];
extern unsigned short d18a_dword_800C3920[];

void d18a_snake18_800D01D8(Snake18Work *work, int arg1)
{
    int      action;
    int      motion;
    int      flag;
    int      last;
    int      act;
    int      new_action;
    int      dir;
    int      mode;
    int      press;
    int      height;
    CONTROL *control;
    TARGET  *target;
    DG_PRIM *prim;

    if (GM_DifficultyFlag == 3)
    {
        if (arg1 == 0 && GM_GameOverTimer == 0)
        {
            GM_SeSet(&work->control.mov, 0x1A);
            GM_GameOver();
            GM_GameOverTimer = -3;
        }
        if (arg1 == 0xF && GM_GameOverTimer == -3)
        {
            GM_GameOverTimer = 1;
        }
        if (arg1 < 0x3C)
        {
            work->control.levels[0] -= arg1 * 0x10;
        }
    }

    if (arg1 == 0)
    {
        work->body.action = -1;
        if (work->f8F4 != 0)
        {
            act = work->f8DA[1];
            if (act != -1)
            {
                GM_ConfigObjectAction(&work->body, act, 0, 4);
            }
            work->f8B0 = 0x78;
            work->f910 = 1;
            work->f8D8 = 2;
        }
        else
        {
            act = work->f8DA[0];
            if (act != -1)
            {
                GM_ConfigObjectAction(&work->body, act, 0, 4);
            }
        }

        dir = work->f8E2[0];
        if (dir >= 0)
        {
            work->control.turn.vy = dir;
            work->control.rot.vy = dir;
        }

        printf(d18a_aForceactdirdactiondnactsd_800DA6C8, dir, work->body.action, work->f8D8);
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        GM_PlayerStatus &= ~0x60;
        GM_ConfigControlHazard(&work->control, 0, -2, -2);
        work->f900 = -2;
        d18a_snake18_800CC8B0(work, 0);
        work->f7E4 |= 0x234;

        target = work->f834;
        if (target != NULL)
        {
            target->damaged &= ~2;
            work->f834 = NULL;
            work->f924 = 0;
        }

        work->f8B4 = NULL;
        work->f7E4 &= ~0x100;
        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
        }

        *work->enable_shadow = 0;
        printf(d18a_aSnakeposddd_800DA6F0, work->control.mov.vx, work->control.mov.vy, work->control.mov.vz);
        printf(d18a_aSnakesetactiond_800DA708, work->body.action);
    }

    action = work->body.action;
    motion = work->f8F0;

    last = 2;
    if (action % 3 == 1)
    {
        goto done;
    }
    if (action % 3 < last)
    {
        if (action % 3 == 0)
        {
            goto first;
        }
        goto done;
    }
    if (action % 3 == last)
    {
        goto third;
    }
    goto done;

first:
    if (work->m_ctrl.info1.frame == 1 && GM_DifficultyFlag != 3)
    {
        GM_SeSet(&work->control.mov, 0xB2);
    }
    if (work->m_ctrl.info1.frame == 0xF && GM_DifficultyFlag != 3)
    {
        GM_SeSet(&work->control.mov, 0x18);
    }
    if (work->m_ctrl.info1.frame == 2 && !(GM_GameStatus & 2))
    {
        NewPadVibration(d18a_dword_800C381C, 1);
        NewPadVibration(d18a_dword_800C3824, 2);
    }
    goto done;

third:
    if (work->m_ctrl.info1.frame == 1 && !(GM_GameStatus & 2))
    {
        NewPadVibration(d18a_dword_800C382C, 1);
        NewPadVibration(d18a_dword_800C3834, 2);
    }
    if (work->m_ctrl.info1.frame == 0xC)
    {
        GM_SeSet(&work->control.mov, 0xB3);
    }

done:
    flag = 0;
    if (action == motion * 3 + 1)
    {
        press = work->pad->press;
        if ((press & 0x1000) && arg1 >= 0x1F && arg1 < 0x77)
        {
            work->f8B0 = 0x78;
        }
        if (press & 0xF0)
        {
            work->f8B0++;
        }
        if (GM_DifficultyFlag != 3 && arg1 >= 0x7E)
        {
            flag = 1;
        }
    }
    else if (work->body.is_end != 0)
    {
        flag = 1;
    }

    if (flag == 0)
    {
        return;
    }

    if (--work->f8D8 != 0)
    {
        dir = work->f8E2[++work->f910];
        if (dir >= 0)
        {
            work->control.rot.vy = dir;
            work->control.turn.vy = dir;
        }

        act = work->f8DA[work->f910];
        if (work->body.action != act)
        {
            GM_ConfigObjectAction(&work->body, act, 0, 4);
        }

        if (work->f8DA[work->f910] == motion * 3 + 1)
        {
            d18a_snake18_800CC8E0(work);
            ((TARGET *)work->f7E8)->class &= ~8;
        }
        else
        {
            d18a_snake18_800CC8B0(work, 0);
        }

        printf(d18a_aNextmotiondlocaldatad_800DA724, work->f8DA[work->f910], work->f910);
        return;
    }

    control = &work->control;
    GM_ConfigControlHazard(control, ((short *)&d18a_dword_800C37F8)[work->f8FE], 450, 450);
    work->f900 = 450;
    d18a_snake18_800CC8E0(work);
    prim = work->f874;
    work->f7E4 &= ~0x206;
    work->f7E4 &= ~0x30;
    GM_PlayerStatus &= ~0x10810;
    prim->type |= 0x100;
    GM_ExitBehindCamera();
    GM_ConfigMotionControl(&work->body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots);

    dir = work->f8EA;
    if (dir >= 0)
    {
        work->control.rot.vy = dir;
        work->control.turn.vy = dir;
    }

    mode = work->f8EC;
    work->body.action = -1;
    if (mode < 0)
    {
        mode = 3;
        if (!(GM_PlayerStatus & 2))
        {
            mode = work->f8FE;
        }
    }

    if (mode < 3)
    {
        if (GM_PlayerStatus & 2)
        {
            GM_PlayerStatus &= ~2;
            d18a_snake18_800CB42C(work);
        }
        work->f8FE = mode;
        new_action = d18a_snake18_800CB280(work, mode);
        if (work->body.action != new_action)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 4);
        }
        d18a_snake18_StartAnim(work, (void *)d18a_dword_800C37E4[mode]);
    }
    else
    {
        if (!(GM_PlayerStatus & 2))
        {
            work->f8FE = 2;
            GM_PlayerStatus |= 0x42;
            d18a_snake18_800CB3E8(work);
        }
        new_action = d18a_snake18_800CB280(work, 2);
        if (work->body.action != new_action)
        {
            GM_ConfigObjectAction(&work->body, new_action, 0, 4);
        }
        d18a_snake18_StartAnim(work, d18a_snake18_800CEEAC);
    }

    *work->enable_shadow = 1;
    height = d18a_dword_800C3920[work->f8FE];
    GM_PlayerStatus &= ~4;
    work->body.height = height;
    work->control.height = height;
    d18a_snake18_800CC8B0(work, 0x18);
    work->f7E4 |= 1;
}

void d18a_snake18_800D0974( Snake18Work *work )
{
    u_short status;

    status = work->pad->status;
    if ( status & ( PAD_LEFT | PAD_RIGHT ) )
    {
        int turn;

        turn = work->control.turn.vy;
        if ( status & PAD_LEFT )
        {
            turn += 32;
        }
        else
        {
            turn -= 32;
        }

        work->control.turn.vy = turn;
    }
}

void d18a_snake18_800D09B4( Snake18Work *work )
{
    u_short status;

    status = work->pad->status;
    if ( status & ( PAD_UP | PAD_DOWN ) )
    {
        work->f8AC = d18a_snake18_800CEF0C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else
    {
        d18a_snake18_800D0974( work );
    }
}
extern void d18a_snake18_800CE998(Snake18Work *work, int arg1);

void d18a_snake18_800D0A10(Snake18Work *work)
{
    int status;
    int flag;
    int new_action;

    status = GM_PlayerStatus;
    if (!(status & 2))
    {
        work->f8AC = d18a_snake18_800CE998;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    flag = (unsigned short)work->pad->status;
    if (!(flag & (PAD_U | PAD_D)))
    {
        GM_PlayerStatus = status & ~0x10;
        work->f8AC = d18a_snake18_800CEEAC;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (flag & PAD_U)
    {
        new_action = ((unsigned char *)work->f8A8->str2)[3];
    }
    else
    {
        new_action = ((unsigned char *)work->f8A8->str2)[4];
    }
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }
    d18a_snake18_800D0974(work);
}

void d18a_snake18_800D0AF8( Snake18Work *work)
{
    if ( work->pad->press & ~PAD_TRIANGLE )
    {
        work->f8AC = d18a_snake18_800CF850;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~PLAYER_GROUND;
    }
}

void d18a_snake18_800D0B4C(Snake18Work *work)
{
    if (d18a_dword_800DAEF0 < 0)
    {
        return;
    }

    work->f8AC = d18a_snake18_800CFFD4;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void d18a_snake18_800D0B84(Snake18Work *work)
{
    int state = d18a_dword_800DAEF0;
    if (state < 0)
    {
        work->f8AC = d18a_snake18_800D0054;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~PLAYER_MOVE;
    }
    else
    {
        work->control.turn.vy = d18a_snake18_800CAEC0(work, state);
    }
}

extern SVECTOR d18a_dword_800C3928[];

int d18a_snake18_800D0BF4(Snake18Work *work)
{
    SVECTOR       dir;
    SVECTOR       vec;
    SVECTOR      *mov;
    unsigned int  press;
    unsigned int  status;

    press = work->pad->press;
    status = work->pad->status;

    if (press & (PAD_L1 | PAD_R1))
    {
        if (press & PAD_L1)
        {
            dir = d18a_dword_800C3928[0];
        }
        else
        {
            dir = d18a_dword_800C3928[1];
        }

        work->f910 = (press & PAD_L1) ? 4 : 8;
        DG_RotVector(&dir, &dir, 1);

        if (work->f926 == 0)
        {
            GV_AddVec3(&work->control.mov, &dir, &work->f914);
            work->f91C = work->control.mov;
            work->f7E4 |= 0x8000;
        }
        else
        {
            GV_AddVec3(&work->f91C, &dir, &work->f914);
        }

        work->f926 = 4;
        work->f928 = work->control.mov.vy;
    }

    if (status & work->f910)
    {
        if (work->f926 != 4)
        {
            goto fail;
        }
        vec = work->control.mov;
        GV_NearExp4V(&vec, &work->f914, 3);
        mov = &work->control.mov;
        GV_SubVec3(&vec, mov, &work->control.step);
        work->control.mov.vy = work->f928;
        DG_SetPos2(mov, &work->control.rot);
        ReadRotMatrix(&work->body.objs->world);
        work->f904.vy = 0;
        return 1;
    }
    else
    {
        if (work->f926 <= 0)
        {
            goto fail;
        }
        mov = &work->control.mov;
        GV_NearTimeV(mov, &work->f91C, work->f926, 3);
        if (--work->f926 == 0)
        {
            work->control.mov = work->f91C;
            work->f7E4 &= ~0x8000;
        }
        work->control.mov.vy = work->f928;
        DG_SetPos2(mov, &work->control.rot);
        ReadRotMatrix(&work->body.objs->world);
        work->f904.vy = 0;
        return 1;
    }

fail:
    work->f910 = 0;
    return 0;
}
void d18a_snake18_800D0E3C(Snake18Work *work)
{
    Snake18Init   *init;
    unsigned short status;
    int            lower;
    int            upper;
    int            turn;
    int            amount;
    int            divisor;

    init = &work->f8C4;
    lower = -init->f6;
    upper = init->f8;
    status = work->pad->status;

    if (init->f0 == 0)
    {
        if (work->f8FE == 2)
        {
            turn = work->f902;
        }
        else
        {
            turn = 0;
        }
    }
    else
    {
        turn = work->control.turn.vx;
    }

    if (work->f8FE == 2)
    {
        lower += turn;
        upper += turn;
        if (lower < -0x3FF)
        {
            lower = -0x3FF;
        }

        if (upper >= 0x400)
        {
            upper = 0x3FF;
        }
    }

    if (!(GM_OptionFlag & OPTION_SHUKAN_REVERSE))
    {
        if (status & 0x1000)
        {
            if (work->f7E4 & 0x4000)
            {
                amount = 0x50 - work->pad->left_dy;
            }
            else
            {
                amount = 1;
            }
            if (work->f7E4 & 0x4000)
            {
                divisor = 0x50;
            }
            else
            {
                divisor = 1;
            }
            turn -= init->fA * (amount & 0xFF) / divisor;
        }
        else if (status & 0x4000)
        {
            if (work->f7E4 & 0x4000)
            {
                amount = work->pad->left_dy + 0x50;
            }
            else
            {
                amount = 1;
            }
            if (work->f7E4 & 0x4000)
            {
                divisor = 0x4F;
            }
            else
            {
                divisor = 1;
            }
            turn += init->fC * (amount & 0xFF) / divisor;
        }
    }
    else
    {
        if (status & 0x4000)
        {
            if (work->f7E4 & 0x4000)
            {
                amount = 0x50 - work->pad->left_dy;
            }
            else
            {
                amount = 1;
            }
            if (work->f7E4 & 0x4000)
            {
                divisor = 0x50;
            }
            else
            {
                divisor = 1;
            }
            turn -= init->fA * (amount & 0xFF) / divisor;
        }
        else if (status & 0x1000)
        {
            if (work->f7E4 & 0x4000)
            {
                amount = work->pad->left_dy + 0x50;
            }
            else
            {
                amount = 1;
            }
            if (work->f7E4 & 0x4000)
            {
                divisor = 0x4F;
            }
            else
            {
                divisor = 1;
            }
            turn += init->fC * (amount & 0xFF) / divisor;
        }
    }

    if (turn < lower)
    {
        turn = lower;
    }
    if (upper < turn)
    {
        turn = upper;
    }
    work->control.turn.vx = turn;
}
void d18a_snake18_800D1064(Snake18Work *work)
{
    unsigned short  status = work->pad->status;
    int             turn;
    int             n;
    int             d;
    Snake18Init    *init = &work->f8C4;

    if (!(status & 0xA000))
    {
        return;
    }

    turn = work->control.turn.vy;

    if (status & 0x8000)
    {
        if (work->f7E4 & 0x4000)
            n = 0x50 - work->pad->left_dx;
        else
            n = 1;

        if (work->f7E4 & 0x4000)
            d = 0x50;
        else
            d = 1;

        turn += init->f10 * (n & 0xFF) / d;
    }
    else
    {
        if (work->f7E4 & 0x4000)
            n = work->pad->left_dx + 0x50;
        else
            n = 1;

        if (work->f7E4 & 0x4000)
            d = 0x4F;
        else
            d = 1;

        turn -= init->fE * (n & 0xFF) / d;
    }

    work->control.turn.vy = turn;
}
void d18a_snake18_800D11A8(char *arg0)
{
    char *pad;
    unsigned short flags;
    int center;
    int min;
    int max;
    int val;
    int amount;
    int divisor;

    center = *(short *)(arg0 + 0x902);
    val = *(short *)(arg0 + 0x6C);
    pad = *(char **)(arg0 + 0x8A4);
    min = center - 0x78;
    max = center + 0x78;
    flags = *(unsigned short *)pad;
    if (min < -0x3FF)
    {
        min = -0x3FF;
    }
    if (max >= 0x400)
    {
        max = 0x3FF;
    }
    if (flags & 0x1000)
    {
        if (*(int *)(arg0 + 0x7E4) & 0x4000)
        {
            amount = 0x50 - *(unsigned char *)(pad + 0xF);
        }
        else
        {
            amount = 1;
        }
        if (*(int *)(arg0 + 0x7E4) & 0x4000)
        {
            divisor = 0x50;
        }
        else
        {
            divisor = 1;
        }
        val -= ((amount & 0xFF) * 2) / divisor;
    }
    else if (flags & 0x4000)
    {
        if (*(int *)(arg0 + 0x7E4) & 0x4000)
        {
            amount = *(unsigned char *)(pad + 0xF) + 0x50;
        }
        else
        {
            amount = 1;
        }
        if (*(int *)(arg0 + 0x7E4) & 0x4000)
        {
            divisor = 0x4F;
        }
        else
        {
            divisor = 1;
        }
        val += ((amount & 0xFF) * 2) / divisor;
    }
    if (val < min)
    {
        val = min;
    }
    if (max < val)
    {
        val = max;
    }
    *(short *)(arg0 + 0x6C) = val;
}
void d18a_snake18_800D1300(Snake18Work *work)
{
    GV_PAD         *pad = work->pad;
    unsigned short  status = pad->status;
    int             turn;

    if (!(status & 0xA000))
    {
        return;
    }

    turn = work->control.turn.vy;

    if (status & 0x8000)
    {
        int n;
        int d;

        if (work->f7E4 & 0x4000)
            n = 0x50 - pad->left_dx;
        else
            n = 1;

        if (work->f7E4 & 0x4000)
            d = 0x50;
        else
            d = 1;

        turn += ((n & 0xFF) << 1) / d;
    }
    else
    {
        int n;
        int d;

        if (work->f7E4 & 0x4000)
            n = pad->left_dx + 0x50;
        else
            n = 1;

        if (work->f7E4 & 0x4000)
            d = 0x4F;
        else
            d = 1;

        turn -= ((n & 0xFF) << 1) / d;
    }

    work->control.turn.vy = turn;
}
void d18a_snake18_800D1424(Snake18Work *work, int arg1)
{
    unsigned short status;
    unsigned short press;
    int            action;
    int            offset;

    status = work->pad->status;
    press = work->pad->press;
    GM_PlayerStatus &= ~PLAYER_MOVE;

    action = d18a_snake18_800CB280(work, work->f8FE);
    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    offset = 0;
    if (work->f8FE == 2)
    {
        offset = 0x140;
    }

    work->f8C4.f4 = offset;
    GM_SnakeCamera.position.vy += offset;

    if (!(status & PAD_TRIANGLE))
    {
        d18a_snake18_800CB378(work);
        work->f8AC = (void *)d18a_dword_800C37E4[work->f8FE];
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else
    {
        d18a_snake18_800D0E3C(work);
        d18a_snake18_800D1064(work);

        if (press & PAD_CROSS)
        {
            if (work->f8FE == 0)
            {
                work->f8AC = d18a_snake18_800CD768;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
            }
            else
            {
                work->f8AC = d18a_snake18_800CD64C;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                GM_PlayerStatus &= ~0x60;
            }
        }
    }
}
void d18a_snake18_800D1598(Snake18Work *work, int arg1)
{
    unsigned short status;
    unsigned short press;
    int            action;

    status = work->pad->status;
    press = work->pad->press;

    if (!(status & PAD_TRIANGLE))
    {
        d18a_snake18_800CB378(work);
        work->f910 = 2;
        return;
    }

    if (GM_PlayerStatus & 0x10)
    {
        GM_PlayerStatus &= ~0x10;

        if (work->f8FE == 0)
        {
            action = work->f8A8->str[4];
        }
        else
        {
            action = work->f8A8->str[5];
        }

        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
    }

    if ((work->pad->press & PAD_UDLR) || !(work->pad->status & PAD_UDLR))
    {
        GM_PlayerStatus &= ~0x10000;
        d18a_snake18_StartAnim(work, (void *)d18a_dword_800C37E4[work->f8FE]);
        GM_ExitBehindCamera();
        return;
    }

    if (!(press & PAD_CROSS))
    {
        return;
    }

    if (work->f8FE == 0)
    {
        work->f8AC = d18a_snake18_800CDC3C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else
    {
        work->f8AC = d18a_snake18_800CD9A8;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x20;
    }
}
extern void d18a_snake18_800D0E3C(Snake18Work *work);
extern void d18a_snake18_800D1064(Snake18Work *work);

void d18a_snake18_800D1750(Snake18Work *work)
{
    int new_action;

    GM_PlayerStatus &= ~0x10;
    new_action = ((unsigned char *)work->f8A8->str)[3];
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }

    if (!(work->pad->status & PAD_X))
    {
        work->f926 = 0;
        work->f8AC = d18a_snake18_800CEEAC;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x8001;
    }

    d18a_snake18_800D0E3C(work);
    d18a_snake18_800D1064(work);
}
extern void d18a_snake18_800CB378(Snake18Work *work);
extern void d18a_snake18_800CF03C(Snake18Work *work, int arg1);
extern void d18a_snake18_800CF744(Snake18Work *work, int arg1);
extern void d18a_snake18_800CB514(Snake18Work *work);
extern GM_SnakeCameraWork GM_SnakeCamera;

void d18a_snake18_800D1814(Snake18Work *work)
{
    if (!(work->pad->status & PAD_X))
    {
        d18a_snake18_800CB378(work);
    }

    if (work->f8AC == d18a_snake18_800CF744)
    {
        if (work->pad->press & ~PAD_X)
        {
            work->f8AC = d18a_snake18_800CF850;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            GM_PlayerStatus &= ~0x40;
        }
    }

    GM_SnakeCamera.position.vy += 0x140;

    if (work->f8AC != d18a_snake18_800CF03C)
    {
        d18a_snake18_800CB514(work);
    }
}
extern void d18a_snake18_800CB378(Snake18Work *work);

void d18a_snake18_800D18EC(Snake18Work *work)
{
    int new_action;

    GM_PlayerStatus &= ~0x10;
    new_action = ((unsigned char *)work->f8A8->field_18)[2];
    if (work->body.action != new_action)
    {
        GM_ConfigObjectAction(&work->body, new_action, 0, 4);
    }

    if (work->pad->status & PAD_X)
    {
        return;
    }

    d18a_snake18_800CB378(work);
    work->f8AC = d18a_snake18_800CFF5C;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
extern GM_SnakeCameraWork GM_SnakeCamera;

void d18a_snake18_800D198C(Snake18Work *work, int amount)
{
    int scale;

    if (!(work->pad->status & PAD_X))
    {
        d18a_snake18_800CB378(work);
    }

    if (amount < 0x21)
    {
        scale = 0x20 - amount;
    }
    else
    {
        scale = 0;
    }

    GM_SnakeCamera.position.vy += GV_RandU(0x10) * scale;
}
void d18a_snake18_800D1A08(Snake18Work *work)
{
    int arg;
    void (*func)(Snake18Work *, int);

    if ((work->f868 & 0x40) && (GM_PlayerStatus & PLAYER_ATTACK))
    {
        func = (void (*)(Snake18Work *, int))work->f854;
        if (func != NULL)
        {
            arg = work->f858;
            work->f858 = arg + 1;
            func(work, arg);
        }
    }
}

void d18a_snake18_800D1A6C(Snake18Work *work, int arg1)
{
    if (arg1 != 0)
    {
        return;
    }

    {
        Snake18Type *t = work->f8A8;
        int new_act;
        work->f8BC = d18a_snake18_800D24CC;
        work->f8C0 = d18a_snake18_800CE7BC;
        new_act = (unsigned char)t->str[1];
        if (work->body.action != new_act)
        {
            GM_ConfigObjectAction(&work->body, new_act, 0, 4);
        }
    }
}

void d18a_snake18_800D1ACC(Snake18Work *work, int arg1)
{
    if (arg1 != 0)
    {
        return;
    }

    {
        Snake18Type *t;
        int new_act;
        work->f8BC = d18a_snake18_800D2660;
        t = work->f8A8;
        work->f8C0 = d18a_snake18_800CE7BC;
        GM_PlayerStatus |= PLAYER_MOVE;
        new_act = (unsigned char)t->str2[1];
        if (work->body.action != new_act)
        {
            GM_ConfigObjectAction(&work->body, new_act, 0, 4);
        }
    }
}

void d18a_snake18_800D1B3C(Snake18Work *work, int arg1)
{
    if (arg1 != 0)
    {
        return;
    }

    {
        Snake18Type *t;
        int new_act;
        work->f8BC = d18a_snake18_800D26E4;
        t = work->f8A8;
        work->f8C0 = d18a_snake18_800CE7BC;
        GM_PlayerStatus |= PLAYER_MOVE;
        new_act = (unsigned char)t->str2[0];
        if (work->body.action != new_act)
        {
            GM_ConfigObjectAction(&work->body, new_act, 0, 4);
        }
    }
}

void d18a_snake18_800D1BAC(Snake18Work *work, int arg1)
{
    SVECTOR diff;
    int     action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;

        action = ((unsigned char *)work->f8A8->field_10)[4];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
        }
    }

    if (work->body.is_end != 0)
    {
        action = ((unsigned char *)work->f8A8->field_10)[0];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
    }

    if (arg1 < 8)
    {
        return;
    }

    if (dword_8009F46C == 0)
    {
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->f7E4 &= ~4;
    }
    else
    {
        GV_SubVec3(&svector_8009F478, &work->control.mov, &diff);
        work->control.turn.vy = GV_VecDir2(&diff);
    }
}
extern SVECTOR d18a_dword_800C3938;

void d18a_snake18_800D1CE8(Snake18Work *work, int arg1)
{
    int    action;
    int    state;
    int    status;
    MATRIX mat;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800D2D88;
        work->f8C0 = d18a_snake18_800D2D88;
        GM_Camera.first_person = 0;
        GM_PlayerStatus &= ~0x10;
        GM_PlayerStatus |= 0x8000;
        work->f8F8 = 0;

        switch (work->f8FE)
        {
        case 0:
            action = (unsigned char)work->f8A8->str[2];
            if (work->body.action != action)
            {
                GM_ConfigObjectAction(&work->body, action, 0, 4);
            }
            work->f904.vy = -0x80;
            work->f912 = 0;
            break;
        case 1:
            work->f912 = 1;
            break;
        case 2:
            work->f912 = 3;
            break;
        }
    }

    state = work->f912;
    switch (state)
    {
    case 0:
        if (arg1 == 4)
        {
            work->f912 = 1;
        }
        return;
    case 1:
        work->f8FE = 1;
        GM_PlayerStatus |= 0x20;
        action = (unsigned char)work->f8A8->field_08[0];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->f912 = 2;
        return;
    case 2:
        if (work->body.is_end != 0)
        {
            work->f912 = 3;
        }
        return;
    case 3:
        GM_Camera.first_person = 1;
        work->f8F8 = -4;
        GM_PlayerStatus |= 0x40;
        d18a_snake18_800CB34C(work);
        work->f8FE = 2;
        work->control.turn.vx = (unsigned short)work->f902;
        GM_PlayerStatus &= 0xFFFF7FDF;
        action = (unsigned char)work->f8A8->field_10[0];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->f912 = 4;
        return;
    }

    DG_SetPos(&work->body.objs->objs[4].world);
    DG_MovePos(&d18a_dword_800C3938);
    ReadRotMatrix(&mat);
    GM_SnakeCamera.position.vx = mat.t[0];
    GM_SnakeCamera.position.vy = mat.t[1];
    GM_SnakeCamera.position.vz = mat.t[2];

    status = GM_PlayerStatus;
    if ((status & 0x800000) && (GM_Camera.first_person != 0))
    {
        GM_SnakeCamera.position.vy += GV_RandU(0x10) * (unsigned char)work->f8FC;
    }
}
extern void d18a_snake18_800D2F70(Snake18Work *work);

void d18a_snake18_800D1F90(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 != 0)
    {
        return;
    }

    work->f8BC = d18a_snake18_800D2F70;
    work->f8C0 = d18a_snake18_800D2F70;

    action = (unsigned char)work->f8A8->field_10[0];
    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    work->f8FE = 0;
    GM_PlayerStatus &= ~0x8060;
}
void d18a_snake18_800D200C(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 != 0)
    {
        return;
    }

    if (bakudan_count_8009F42C >= 0x10 || (d18a_dword_800DAF08 & 1))
    {
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    work->f8BC = d18a_snake18_800D3218;
    work->f8C0 = d18a_snake18_800CE7BC;
    work->f8FE = 1;
    work->f7E4 |= 4;
    GM_PlayerStatus |= 0x20;

    action = ((unsigned char *)work->f8A8->field_10)[5];
    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    GM_PlayerStatus &= ~0x10;
}
extern int d18a_dword_800C3940;
extern int d18a_dword_800C3948;
extern void *NewBakudan(MATRIX *world, SVECTOR *pos, int attached, int unused);

void d18a_snake18_800D20EC(Snake18Work *work, int arg1)
{
    SVECTOR *s2 = &work->f838;
    TARGET  *t;
    int      action;

    if (arg1 == 0)
    {
        if (bakudan_count_8009F42C >= 0x10)
        {
            work->f8AC = d18a_snake18_800CD64C;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }

        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        work->f7E4 |= 4;

        action = ((unsigned char *)work->f8A8->field_10)[6];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        t = work->f834;
        DG_PutVector((SVECTOR *)&d18a_dword_800C3940, s2, 1);
        GV_SubVec3(&t->center, s2, s2);
        s2->vx /= 4;
        s2->vy /= 4;
        s2->vz /= 4;
    }

    if (arg1 < 4)
    {
        GV_AddVec3(&work->control.step, s2, &work->control.step);
    }

    if (arg1 == 6)
    {
        GM_SeSet(&work->control.mov, 0x31);
        NewBakudan(work->f834->body, (SVECTOR *)&d18a_dword_800C3948, 1, work->f930);
        work->f85C = 5;
        work->f834->damaged &= ~0x40;
        work->f834 = NULL;
    }

    if (work->body.is_end != 0)
    {
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->f7E4 &= ~4;
    }
}
void d18a_snake18_800D22C8(Snake18Work *work, int a1)
{
    int s1 = work->f8FE;

    work->control.turn.vy = *(unsigned short *)&d18a_dword_800DAEF4;

    if (a1 == 0)
    {
        int act;

        if (s1 == 0)
            act = ((unsigned char *)work->f8A8->field_10)[6];
        else
            act = ((unsigned char *)work->f8A8->field_10)[7];

        if (work->body.action2 != act)
        {
            GM_ConfigObjectOverride(&work->body, act, 0, 4, 0xFFFF);
        }
    }

    if ((s1 == 0 && a1 == 6) || (s1 == 1 && a1 == 0xE))
    {
        work->f85C = 3;
    }

    if (work->body.time2 != 0 || work->body.action2 == 0)
    {
        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
        }
        work->f8B4 = 0;
        work->f7E4 &= ~0x100;
    }
}
void d18a_snake18_800D23F0(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 != 0)
    {
        return;
    }

    if (counter_8009F448 == 8 || (d18a_dword_800DAF08 & 1))
    {
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    work->f8BC = d18a_snake18_800D3330;
    work->f8C0 = d18a_snake18_800CE7BC;
    work->f8FE = 1;
    work->f7E4 |= 4;
    GM_PlayerStatus |= 0x20;

    action = ((unsigned char *)work->f8A8->field_10)[0];
    if (work->body.action != action)
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }

    GM_PlayerStatus &= ~0x10;
}
void d18a_snake18_800D28CC();

void d18a_snake18_800D24CC(Snake18Work *work)
{
    int status;
    int action;
    int action2;
    int flag;
    int saved_angle;

    status = GM_PlayerStatus;
    GM_PlayerStatus = status & ~0x10;

    if (!(status & 0x800))
    {
        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
        }

        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        action = ((unsigned char *)work->f8A8->str)[1];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        return;
    }

    GM_PlayerStatus = (status & ~0x10) | 0x10;
    if ((work->pad->status & 0x40) || (work->f868 & 8))
    {
        work->f8AC = d18a_snake18_800D1ACC;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (d18a_snake18_800CAC68(work->control.turn.vy, d18a_dword_800DAEF0) == 3)
    {
        action2 = ((unsigned char *)work->f8A8->field_10)[3];
        if (action2 == 0x9E || work->f854 == (int)d18a_snake18_800D28CC)
        {
            flag = 0;
        }
        else
        {
            flag = 1;
        }

        if (flag)
        {
            saved_angle = (unsigned short)d18a_dword_800DAEF0;
            work->f8AC = d18a_snake18_800CEA84;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            work->f924 = saved_angle;
            return;
        }
    }

    d18a_snake18_800CB60C(work);
}
void d18a_snake18_800D2660(Snake18Work *work, int arg1)
{
    if (arg1 == 2 && d18a_dword_800DAEF0 >= 0)
    {
        work->f8AC = d18a_snake18_800D1B3C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (work->body.is_end == 0)
    {
        return;
    }

    work->f8AC = d18a_snake18_800D1A6C;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_PlayerStatus &= ~0x10;
}
void d18a_snake18_800D26E4(Snake18Work *work)
{
    int status;
    int angle;

    status = GM_PlayerStatus;
    if (!(status & 0x800))
    {
        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
        }
        work->f8AC = d18a_snake18_800CD888;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    angle = d18a_dword_800DAEF0;
    if (angle < 0 || (!(work->f868 & 8) && !(work->pad->status & 0x40)))
    {
        work->f912++;
        if (work->f912 >= 5)
        {
            GM_PlayerStatus = status & ~0x10;
            work->f8AC = d18a_snake18_800D1A6C;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }
    }
    else
    {
        work->f912 = 0;
    }

    if (d18a_dword_800DAEF0 < 0)
    {
        angle = work->control.turn.vy;
    }
    else
    {
        angle = d18a_snake18_800CAEC0(work, d18a_dword_800DAEF0);
    }
    work->control.turn.vy = angle;
    d18a_snake18_800CB228(work, angle);
}
void d18a_snake18_800D281C(Snake18Work *work)
{
    int yaw;
    int pitch;
    int diff;

    GM_GetHomingTarget(&work->body.objs->objs[6].world, work->control.rot.vy,
                       &yaw, &pitch, work->control.map->index);

    diff = work->f728 - pitch;
    if (diff >= 0x41)
        pitch = work->f728 - 0x40;
    else if (diff < -0x40)
        pitch = work->f728 + 0x40;

    work->f728 = pitch;
    work->f748 = pitch;
    work->f750 = pitch * 3 / 2;

    if (yaw >= 0)
    {
        work->control.turn.vy = yaw;
    }
}
void d18a_snake18_800D28CC(Snake18Work *work, int arg1)
{
    int flags;
    int action;
    int ammo;
    int magazine_max;

    flags = 0xFFFF;
    if (GM_PlayerStatus & 0x10)
    {
        flags = 0x3FE;
    }

    if (arg1 == 0)
    {
        GM_ConfigMotionAdjust(&work->body, 0);
        NewAnime_8005DDE0(&work->body.objs->objs[4].world);
        action = ((unsigned char *)work->f8A8->field_10)[1];
        if (work->body.action2 != action)
        {
            GM_ConfigObjectOverride(&work->body, action, 0, 4, flags);
        }
    }

    d18a_snake18_800CB760(work, flags);

    if (arg1 == 0x10)
    {
        magazine_max = GM_MagazineMax;
        ammo = GM_Weapons[work->f864];
        if (magazine_max > 0 && magazine_max < ammo)
        {
            ammo = magazine_max;
        }
        GM_MagazineMax = magazine_max;
        GM_Magazine = ammo;
        GM_SeSet(&work->control.mov, 0x2F);
    }

    if (work->body.time2 != 0)
    {
        d18a_snake18_800CB7BC(work, (int)d18a_snake18_800D2A80);
        if (work->pad->status & 0x80)
        {
            return;
        }

        GM_PlayerStatus &= ~0x800;
        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, 0, 0, 4, 0);
        }
        d18a_snake18_800CB7BC(work, (int)d18a_snake18_800CEB78);
        work->f8AC = (void *)d18a_dword_800C37E4[work->f8FE];
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void d18a_snake18_800D2A80(Snake18Work *work, int arg1)
{
    int mask;
    int status;
    int action;
    int active;
    int flags0;
    int flags4;
    int mode;

    mask = 0xFFFF;
    if (GM_PlayerStatus & 0x10)
    {
        mask = 0x3FE;
    }

    status = work->f868;
    active = 0;

    if (arg1 == 0)
    {
        action = ((unsigned char *)work->f8A8->field_10)[0];
        if (work->body.action2 != action)
        {
            GM_ConfigObjectOverride(&work->body, action, active, 4, mask);
        }

        active = work->f910;
        work->f86C = 0;
        if (status & 2)
        {
            GM_ConfigMotionAdjust(&work->body, &work->adjust);
        }
    }

    d18a_snake18_800CB760(work, mask);

    if (GM_Magazine == 0)
    {
        if (GM_MagazineMax != 0)
        {
            if (GM_Weapons[work->f864] > 0)
            {
                d18a_snake18_800CB7BC(work, (int)d18a_snake18_800D28CC);
                return;
            }
        }
    }

    if ((d18a_dword_800DAEF0 < 0) && (status & 2))
    {
        d18a_snake18_800D281C(work);
    }

    mode = 1;
    flags0 = work->pad->status;
    flags4 = work->pad->release;

    if (((status & mode) && (flags0 & 0x80)) || (flags4 & 0x80))
    {
        active = 1;
    }

    if (active != 0)
    {
        mode |= 2;
    }

    work->f85C = mode;

    switch (work->f86C)
    {
    case 0:
        if (mode & 2)
        {
            work->f86C = 1;
            action = ((unsigned char *)work->f8A8->field_10)[4];
            if (work->body.action2 != action)
            {
                GM_ConfigObjectOverride(&work->body, action, 0, 2, mask);
            }

            if (status & 0x80)
            {
                work->f8AC = d18a_snake18_800D1BAC;
                work->f8B0 = 0;
                work->f912 = 0;
                work->f910 = 0;
                work->control.turn.vz = 0;
                work->control.turn.vx = 0;
                GM_PlayerStatus &= ~0x810;
                work->f7E4 |= 4;
                return;
            }
        }
        break;

    case 1:
        if (work->body.time2 != 0)
        {
            if (!(status & 1))
            {
                work->f86C = 0;
                action = ((unsigned char *)work->f8A8->field_10)[0];
                if (work->body.action2 != action)
                {
                    GM_ConfigObjectOverride(&work->body, action, 0, 2, mask);
                }
            }
        }
        break;
    }

    if ((flags0 & 0x80) && (*work->f860 != 0))
    {
        goto done;
    }

    work->f86E++;
    if ((work->f86E >= 5) || (status & 1))
    {
        d18a_snake18_800CB7BC(work, (int)d18a_snake18_800CEB78);
        GM_ConfigMotionAdjust(&work->body, 0);
        GM_PlayerStatus &= ~0x800;
    }
    return;

done:
    work->f86E = 0;
}
void d18a_snake18_800D2D88(Snake18Work *work)
{
    SVECTOR *rots;
    int      ammo;
    int      magazine_max;
    int      state;
    int      action;
    int      current_action;
    int      rx;
    int      ry;

    if (work->f912 < 3)
    {
        return;
    }

    if (GM_Magazine == 0 && GM_RifleFlag > 0)
    {
        ammo = GM_RifleFlag;
        magazine_max = GM_MagazineMax;
        if (magazine_max > 0 && magazine_max < ammo)
        {
            ammo = magazine_max;
        }
        GM_MagazineMax = magazine_max;
        GM_Magazine = ammo;
    }

    state = 1;
    if (work->pad->release & 0x80)
    {
        state = 3;
    }
    work->f85C = state;

    if (work->pad->status & 0xF000)
    {
        d18a_snake18_800D11A8(work);
        d18a_snake18_800D1300(work);
    }

    rots = work->body.objs->rots;
    rx = rots[0].vx;
    ry = rots[0].vy;
    if (work->body.action == 0x98)
    {
        work->control.turn.vy += ry - work->f86C;
        work->control.turn.vx += rx - work->f86E;
    }
    work->f86C = ry;
    work->f86E = rx;

    if (GM_TranquilizerTimer > 0)
    {
        GM_TranquilizerTimer--;
    }

    current_action = work->body.action;
    action = ((unsigned char *)work->f8A8->field_10)[0];
    if (current_action == action)
    {
        work->f910++;
        if (work->f910 == 90)
        {
            work->f910 = 0;
            if (GM_TranquilizerTimer <= 0)
            {
                GM_StatusEvent &= ~4;
                if (work->body.action != 0x98)
                {
                    GM_ConfigObjectAction(&work->body, 0x98, 0, 4);
                }
            }
        }
    }
    else if (work->body.is_end != 0 || (GM_StatusEvent & 4))
    {
        GM_ConfigObjectAction(&work->body, action, 0, 4);
    }
}
void d18a_snake18_800D2F70(Snake18Work *work)
{
    Snake18Init *init;
    int state;

    state = 1;
    if ((work->pad->release & 0x80) && *work->f860 > 0)
    {
        state = 3;
    }
    work->f85C = state;

    if (work->pad->status & 0xF000)
    {
        init = &work->f8C4;
        work->f8C4.f0 = 1;
        init->f6 = 0x200;
        init->f8 = 0x200;
        init->fA = 0x20;
        init->fC = 0x20;
        init->fE = 0x20;
        init->f10 = 0x20;
        d18a_snake18_800D0E3C(work);
        d18a_snake18_800D1064(work);
        d18a_snake18_800CB2EC(work);
    }
}
void d18a_snake18_800D3024(Snake18Work *work, int arg1)
{
    int mask;
    int action;
    int frame;
    int result;
    int state;

    mask = (GM_PlayerStatus & PLAYER_MOVE) ? 0x3FE : 0xFFFF;
    if (arg1 == 0)
    {
        action = ((unsigned char *)work->f8A8->field_10)[0];
        if (work->body.action2 != action)
        {
            GM_ConfigObjectOverride(&work->body, action, 0, 4, mask);
        }
        work->f86C = 0;
        GM_SeSet(&work->control.mov, 0x2C);
    }

    d18a_snake18_800CB760(work, mask);
    result = 1;
    state = work->f86C;
    frame = work->m_ctrl.info2.frame;
    if (state == result)
    {
        goto state_one;
    }
    if (state < 2)
    {
        if (state == 0)
        {
            goto state_zero;
        }
        goto done;
    }
    if (state == 2)
    {
        goto state_two;
    }
    if (state == 3)
    {
        goto state_three;
    }
    goto done;

state_zero:
    if (work->body.time2 == 0)
    {
        goto done;
    }
    action = ((unsigned char *)work->f8A8->str)[0];
    if (work->body.action2 != action)
    {
        GM_ConfigObjectOverride(&work->body, action, 0, 1, mask);
    }
    work->f86C = result;
    goto done;

state_one:
    if (work->pad->status & 0x80)
    {
        goto done;
    }
    action = ((unsigned char *)work->f8A8->field_10)[4];
    if (work->body.action2 != action)
    {
        GM_ConfigObjectOverride(&work->body, action, 0, 1, mask);
    }
    work->f86C = 2;
    goto done;

state_two:
    if (frame == 6)
    {
        result = 3;
        work->f86C = result;
    }
    goto done;

state_three:
    result = 0;
    if (work->body.time2 != 0)
    {
        if (work->body.action2 != 0)
        {
            GM_ConfigObjectOverride(&work->body, result, result, 4, 0);
        }
        GM_PlayerStatus &= ~PLAYER_ATTACK;
    }

done:
    work->f85C = result;
}
void d18a_snake18_800D3218(Snake18Work *work, int arg1)
{
    int action;
    int active;

    work->f85C = 1;
    if (arg1 < 6)
    {
        return;
    }

    active = work->f910;
    if (active == 0)
    {
        d18a_snake18_800CB59C(work);
    }

    if (!(work->pad->status & 0x80) && active == 0)
    {
        action = ((unsigned char *)work->f8A8->field_10)[8];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 1);
        }

        active = 1;
        work->f910 = active;
        work->f85C |= 2;
    }

    if (active != 0 && work->body.is_end != 0)
    {
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_PlayerStatus &= ~0x20;
        work->f7E4 &= ~4;
    }

    work->f904.vy = -100;
}
void d18a_snake18_800D3330(Snake18Work *work, int arg1)
{
    int       action;
    int       active;
    int       x, y;
    int       w;
    POLY_GT4 *pPoly;
    int       i;

    work->f85C = 1;
    if (arg1 < 6)
    {
        return;
    }

    active = work->f910;
    if (active == 0)
    {
        d18a_snake18_800CB59C(work);

        DG_GroupPrim(work->f874, DG_CurrentGroupID);
        DG_VisiblePrim(work->f874);
        DG_PutPrim(work->f874);

        if (!(work->pad->status & 0x80))
        {
            action = ((unsigned char *)work->f8A8->field_10)[4];
            if (work->body.action != action)
            {
                GM_ConfigObjectAction(&work->body, action, 0, 1);
            }

            active = 1;
            work->f910 = active;
            work->f85C |= 2;
        }
    }

    y = GV_Time & 63;
    if (y > 32)
    {
        y = 64 - y;
    }

    pPoly = work->f874->packs[GV_Time & 1];
    x = work->f870->off_x;
    w = x + 63;
    y += work->f870->off_y;

    for (i = 0; i < 2; i++)
    {
        setUV4(pPoly, x, y, w, y, x, y, w, y);
        pPoly++;
    }

    if (active != 0 && work->body.is_end != 0)
    {
        work->f7E4 &= ~4;
        GM_PlayerStatus &= ~0x20;
        DG_InvisiblePrim(work->f874);
        work->f8AC = d18a_snake18_800CD64C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    work->f904.vy = -100;
}
void d18a_snake18_800D3508(Snake18Work *work, int arg1)
{
    PUNCH   *punch;
    TARGET  *target;
    TARGET  *target2;
    SVECTOR *vec;
    int      action;

    if (arg1 == 0)
    {
        punch = (PUNCH *)&d18a_dword_800C3950;
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        GM_PlayerStatus &= ~PLAYER_MOVE;

        action = work->f8A8->field_10[4];
        if (d18a_snake18_800CB9CC(work, punch) == 0)
        {
            punch++;
            action = work->f8A8->field_10[5];
            if (d18a_snake18_800CB9CC(work, punch) == 0)
            {
                goto cancel;
            }
        }

        target = work->f834;
        if (target->class & 0x20)
        {
            if (target != NULL)
            {
                target->damaged &= ~2;
                work->f834 = NULL;
                work->f924 = 0;
            }

cancel:
            d18a_snake18_StartAnim(work, (void *)d18a_dword_800C37E4[work->f8FE]);
            work->f7E4 &= ~4;
            return;
        }

        work->f7E4 |= 4;
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }

        work->f848 = work->control.rot;
        work->f848.vy += 0x800;

        target2 = work->f834;
        DG_PutVector(&punch->field_0, vec = &work->f838, 1);
        GV_SubVec3(&target2->center, vec, vec);
        work->f838.vx /= 4;
        vec->vy /= 4;
        vec->vz /= 4;
    }

    if (arg1 < 4)
    {
        GV_AddVec3(&work->control.step, &work->f838, &work->control.step);
    }

    if (work->body.is_end != 0)
    {
        work->f7E4 &= ~4;
        if (work->f834 != NULL)
        {
            work->f834->damaged &= ~2;
            work->f834 = NULL;
            work->f924 = 0;
        }
        d18a_snake18_StartAnim(work, d18a_snake18_800CD64C);
    }
}

void d18a_snake18_800D3774(Snake18Work *work, int arg1)
{
    int action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800D3D0C;
        work->f8C0 = d18a_snake18_800CE7BC;
        GM_PlayerStatus &= ~PLAYER_MOVE;
        action = work->f8A8->field_10[2];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 1);
        }
        work->f910 = 0;
        work->f7E4 |= 4;
    }
}

void d18a_snake18_800D3A1C(Snake18Work *work, int arg1);
void d18a_snake18_800D3A9C(Snake18Work *work, int arg1);
void d18a_snake18_800D3B1C(Snake18Work *work, int arg1);
void d18a_snake18_800D3C14(Snake18Work *work, int arg1);
void d18a_snake18_800D3ED0(Snake18Work *work, int arg1);
void d18a_snake18_800D3FE8(Snake18Work *work, int arg1);

extern int d18a_dword_800C3990;
extern int d18a_dword_800C39B0;
extern int d18a_dword_800C39B8;
extern int d18a_dword_800C39D8;
extern int d18a_dword_800C39F8;

void d18a_snake18_800D37FC(Snake18Work *work, int arg1)
{
    SVECTOR   *pTmp;
    PUNCH   *punch;
    TARGET  *target;
    int      action;
    int      mask;

    if (arg1 == 0)
    {
        punch = (PUNCH *)&d18a_dword_800C3990;
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        GM_PlayerStatus &= ~0x10;
        work->f924 = 0;
        mask = 0x800000;
        if (d18a_snake18_800CB9CC(work, punch) == 0 ||
            (work->f834->class & 0x20) ||
            (GM_PlayerStatus & mask))
        {
            target = work->f834;
            if (target != NULL)
            {
                target->damaged &= ~2;
                work->f834 = NULL;
                work->f924 = 0;
            }
            work->f8AC = d18a_snake18_800CD64C;
            work->f7E4 &= ~4;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }
        pTmp = &work->f838;
        DG_SetPos2(&work->f834->center, &work->control.rot);
        DG_PutVector((SVECTOR *)&d18a_dword_800C39B0, pTmp, 1);
        DG_SetPos2(&work->control.mov, &work->control.rot);
        GV_SubVec3(pTmp, &work->control.mov, pTmp);
        work->f838.vx /= 4;
        pTmp->vy /= 4;
        pTmp->vz /= 4;
        action = ((unsigned char *)work->f8A8->field_18)[0];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->f7E4 |= 4;
    }
    if (arg1 < 4)
    {
        GV_AddVec3(&work->control.step, &work->f838, &work->control.step);
    }
    else
    {
        work->f8AC = d18a_snake18_800D3A1C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void d18a_snake18_800D3A1C(Snake18Work *work, int arg1)
{
    int          action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800D3ED0;
        work->f8C0 = d18a_snake18_800CE7BC;
        action = work->f8A8->field_18[0];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->f834->a_mode = action;
    }
}

void d18a_snake18_800D3A9C(Snake18Work *work, int arg1)
{
    int          action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800D3FE8;
        work->f8C0 = d18a_snake18_800CE7BC;
        action = work->f8A8->field_10[6];
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->f834->a_mode = action;
    }
}

void d18a_snake18_800D3B1C(Snake18Work *work, int arg1)
{
    int          action;
    TARGET      *target;
    TARGET  *targ;

    if (arg1 == 0)
    {
        action = work->f8A8->field_10[7];
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        target = work->f834;
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        target->a_mode = action;
        target->damage = 5;
        target->faint--;
        work->f924 = 0;
    }
    if (work->body.is_end != 0)
    {
        targ = work->f834;
        if (targ != NULL)
        {
            targ->damaged &= ~2;
            work->f834 = NULL;
            work->f924 = 0;
        }
        work->f8AC = d18a_snake18_800CD64C;
        work->f7E4 &= ~4;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void d18a_snake18_800D3C14(Snake18Work *work, int arg1)
{
    int          action;

    if (arg1 == 0)
    {
        work->f8BC = d18a_snake18_800CE7BC;
        work->f8C0 = d18a_snake18_800CE7BC;
        action = work->f8A8->field_18[1];
        GM_PlayerStatus |= 0x10;
        if (work->body.action != action)
        {
            GM_ConfigObjectAction(&work->body, action, 0, 4);
        }
        work->f834->a_mode = action;
    }
    if (d18a_dword_800DAEF0 < 0 || !(work->pad->status & 0x80) || work->f834->vital <= 0)
    {
        work->f8AC = d18a_snake18_800D3A1C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }
    work->control.turn.vy = (unsigned short)d18a_dword_800DAEF0 + 0x800;
}

void d18a_snake18_800D3D0C(Snake18Work *work, int arg1)
{
    int x, y;
    int sound;
    GV_PAD *padp;
    unsigned short t910;

    GM_GetHomingTarget2(&work->body.objs->objs[6].world, work->control.rot.vy,
                        &x, &y, work->control.map->index, 0x7D0, 0x200);
    if (x >= 0)
    {
        work->control.turn.vy = x;
    }
    if (arg1 == 4)
    {
        sound = d18a_snake18_800CB908(work, (PUNCH *)&d18a_dword_800C39B8) ? 0x34 : 0x38;
        GM_SeSet(&work->control.mov, sound);
    }
    if (arg1 == 8)
    {
        if (!(work->f910 & 0x20))
        {
            goto end;
        }
        work->f910 &= ~0x20;
    }
    if (arg1 == 0xB)
    {
        sound = d18a_snake18_800CB908(work, (PUNCH *)&d18a_dword_800C39D8) ? 0x34 : 0x38;
        GM_SeSet(&work->control.mov, sound);
    }
    if (arg1 == 0xD)
    {
        if (!(work->f910 & 0x20))
        {
            goto end;
        }
        work->f910 = 0;
    }
    if (arg1 == 0x16)
    {
        sound = d18a_snake18_800CB908(work, (PUNCH *)&d18a_dword_800C39F8) ? 0x35 : 0x39;
        GM_SeSet(&work->control.mov, sound);
    }
    if (work->body.is_end == 0)
    {
        goto pad;
    }
end:
    work->f8AC = d18a_snake18_800CD64C;
    GM_PlayerStatus &= ~0x800;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    work->f7E4 &= ~4;
    return;
pad:
    padp = work->pad;
    t910 = work->f910;
    GM_PlayerStatus |= 0x800;
    work->f910 = t910 | padp->press;
    return;
}

void d18a_snake18_800D3ED0(Snake18Work *work, int arg1)
{
    TARGET *target;
    GV_PAD *pad;
    int     press;
    int     status;

    target = work->f834;
    if (target->vital > 0)
    {
        goto cont;
    }
clear:
    if (target != NULL)
    {
        target->damaged &= ~2;
        work->f834 = NULL;
        work->f924 = 0;
    }
    work->f8AC = d18a_snake18_800CD64C;
tail:
    work->f7E4 &= ~4;
    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    return;
cont:
    if (!(target->class & 2))
    {
        goto clear;
    }
    pad = work->pad;
    press = pad->press;
    status = pad->status;
    if (press & 0x80)
    {
        work->f8AC = d18a_snake18_800D3A9C;
        goto tail;
    }
    if (status & 0x80)
    {
        work->f910 = 0;
        if (d18a_dword_800DAEF0 >= 0)
        {
            work->f8AC = d18a_snake18_800D3C14;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
        return;
    }
    if (++work->f910 < 9)
    {
        return;
    }
    target = work->f834;
    goto clear;
}

void d18a_snake18_800D3FE8(Snake18Work *work, int arg1)
{
    if (arg1 == 0 || (work->pad->press & 0x80))
    {
        work->f834->faint--;
        if (++work->f924 >= 0xB)
        {
            work->f8AC = d18a_snake18_800D3B1C;
            work->f8B0 = 0;
            work->f912 = 0;
            work->f910 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            return;
        }
    }
    if (work->body.is_end != 0)
    {
        work->f8AC = d18a_snake18_800D3A1C;
        work->f8B0 = 0;
        work->f912 = 0;
        work->f910 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void d18a_snake18_800D4084()
{
    int s = GM_PlayerStatus & 0x10054;
    if (s != 0x10)
    {
        return;
    }
    if (dword_800AB9D4 == 8)
    {
        GM_SeSet(&GM_PlayerPosition, 0xA9);
    }
    else if (dword_800AB9D4 == s)
    {
        GM_SeSet(&GM_PlayerPosition, 0xA8);
    }
}
void d18a_snake18_800D40F0(Snake18Work *work)
{
    int          height;
    int          status;
    int          counter;
    void       (*proc)(Snake18Work *, int);
    void       (*proc2)(Snake18Work *, int);

    height = work->body.height;
    work->control.height = height;
    if (height < 0x1F4)
    {
        height = 0x1F4;
    }
    ((TARGET *)work->f7E8)->size.vy = height;

    if (work->f904.vy < 0 && work->control.grounded != 0)
    {
        work->f904.vy = 0;
    }

    status = GM_PlayerStatus;
    work->f904.vy -= 0x20;

    if (status & 0x80)
    {
        return;
    }
    if (status & 0x20000000)
    {
        work->pad = (GV_PAD *)&d18a_dword_800C3A18;
    }

    work->f85C = 0;
    d18a_snake18_800CB030(work);
    work->control.turn.vz = 0;
    d18a_snake18_800CACD0(work);
    d18a_snake18_800CC6CC(work);
    d18a_snake18_800CBEC0(work);
    d18a_snake18_800CBF98(work);
    d18a_snake18_800CC008(work);
    d18a_snake18_800CC010(work);
    d18a_snake18_800CCB50(work);
    d18a_snake18_800CB888(work);
    d18a_snake18_800CD040(work);
    d18a_snake18_800CD4C0(work);
    d18a_snake18_800CBE58(work);
    d18a_snake18_800CB470(work);
    d18a_snake18_800CC7F4(work);

    if (GV_PadData[1].status & 0x20)
    {
        MENU_Locate(0x20, 0x10, 0);
        MENU_Printf(d18a_aPosddd_800DA750, work->control.mov.vx, work->control.mov.vy, work->control.mov.vz);
        MENU_Printf(d18a_aCeilfloordd_800DA760, work->control.levels[1], work->control.levels[0]);
        MENU_Printf(d18a_aStatusx_800DA774, GM_PlayerStatus);
        MENU_Printf(d18a_aWeapond_800DA780, work->f864);
        MENU_Printf(d18a_aItemd_800DA78C, work->f89C);
        MENU_Printf(d18a_aFlagx_800DA798, work->f7E4);
        MENU_Printf(d18a_aStanced_800DA7A4, work->f8FE);
        if (*(unsigned short *)&linkvarbuf[13] & 1)
        {
            MENU_Printf(d18a_aKaze_800DA7B0);
        }
    }

    counter = work->f8B0;
    proc = (void (*)(Snake18Work *, int))work->f8AC;
    work->f8B0 = counter + 1;
    proc(work, counter);

    if (GM_PlayerStatus & 1)
    {
        proc2 = (void (*)(Snake18Work *, int))work->f8C0;
    }
    else
    {
        proc2 = (void (*)(Snake18Work *, int))work->f8BC;
    }
    proc2(work, counter);

    d18a_snake18_800D1A08(work);
    d18a_snake18_800CEE60(work);
    work->control.r_sphere = GV_NearExp4(work->control.r_sphere, work->f900);
    work->control.step.vy = work->f904.vy;
    GM_PlayerAction = work->body.action;
    dword_800AB9D4 = work->m_ctrl.info1.frame;
    d18a_snake18_800D4084(work);
    d18a_snake18_800CBB34(work);

    if (((TARGET *)work->f7E8)->vital <= 0)
    {
        work->control.seg_flag = 4;
    }
}
void d18a_snake18_800D4388(Snake18Work *work)
{
    register int    value asm("v0");
    register int    height asm("a0");
    register int    sext   asm("v0");
    TARGET         *target;
    register TARGET *targ  asm("a2");
    register TARGET *targ2 asm("a0");
    CONTROL        *control;
    OBJECT         *body;
    SVECTOR         pos;
    int             limit;

    if (work->pad->status & 0x40)
    {
        if (work->pad->press & 0x20)
        {
            if (GM_PlayerStatus & 0x8000000)
            {
                printf(d18a_aFirst_800DA7B8);
                GM_PlayerStatus &= ~0x8000000;
            }
            else
            {
                printf(d18a_aSecond_800DA7C0);
                GM_PlayerStatus |= 0x8000000;
            }
        }
    }

    work->pad = &GV_PadData[0];
    d18a_snake18_800CABEC(work);

    target = (TARGET *)work->f7E8;
    if (target->damaged & 8)
    {
        GV_AddVec3(&target->offset, &work->control.step, &work->control.step);
        target->damaged &= ~8;
        target->offset = DG_ZeroVector;
    }

    body = &work->body;
    value = ((unsigned short *)&d18a_dword_800C37F8)[work->f8FE];
    value += (unsigned short)work->control.levels[0];
    work->control.hzd_height = value;
    GM_ActMotion(body);

    control = &work->control;
    GM_ActControl(control);

    if (GM_PlayerStatus & 4)
    {
        value = (unsigned short)work->body.height;
        value += (unsigned short)work->control.levels[0];
        work->control.mov.vy = value;
        DG_SetPos2(&control->mov, &work->control.rot);
    }

    GM_ActObject(body);
    DG_GetLightMatrix2(&control->mov, work->light);
    GM_MoveTarget((TARGET *)work->f7E8, &control->mov);

    if (work->f7E4 & 0x800)
    {
        GM_SnakeCamera.position = work->control.mov;
    }
    else
    {
        value = (int)work->body.objs;
        GM_SnakeCamera.position.vx = *(short *)(value + 0x284);
        value += 0x284;
        GM_SnakeCamera.position.vy = *(short *)(value + 4);
        GM_SnakeCamera.position.vz = *(short *)(value + 8);
    }
    GM_SnakeCamera.rotate2 = work->control.rot;
    GM_SnakeCamera.rotate2.vy &= 0xFFF;
    GM_PlayerPosition = work->control.mov;

    pos = work->control.mov;
    pos.vy = (unsigned short)work->control.levels[0];
    value = HZD_GetAddress(work->control.map->hzd, &pos, work->f798);
    work->f798 = value;
    GM_PlayerAddress = value;

    targ = (TARGET *)work->f7E8;
    value = GM_SnakeCurrentHealth;
    value -= work->f8FA;
    height = targ->vital + value;
    limit = GM_SnakeMaxHealth;
    if (limit < height)
    {
        height = limit;
    }
    sext = height << 16;
    targ->vital = height;
    work->f8FA = height;
    GM_SnakeCurrentHealth = height;
    if (sext < 0)
    {
        GM_SnakeCurrentHealth = 0;
    }

    d18a_snake18_800D40F0(work);

    targ2 = (TARGET *)work->f7E8;
    targ2->force = work->control.step;
    GM_PushTarget(targ2);
}
void d18a_snake18_800D46CC(Snake18Work *work)
{
    GV_DestroyOtherActor(work->shadow);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreeTarget((TARGET *)work->f7E8);

    GM_FreePrim(work->f874);

    GM_PlayerStance = work->f8FE;

    if (GM_PlayerControl == &work->control)
    {
        GM_PlayerControl = 0;
    }

    if (GM_PlayerBody == &work->body)
    {
        GM_PlayerBody = 0;
    }
}
int d18a_snake18_800D4784(Snake18Work *work)
{
    SVECTOR  *temp_s1;
    SVECTOR  *temp_s2;
    DG_PRIM  *pPrim;
    DG_TEX   *pTex;
    POLY_GT4 *pPoly;
    int       i, j;

    temp_s1 = (SVECTOR *)&work->pad_878;
    pPrim = (DG_PRIM *)GM_MakePrim(DG_PRIM_LINE_GT2, 2, temp_s1, NULL);

    if (!pPrim)
    {
        return -1;
    }

    pTex = DG_GetTexture(GV_StrCode(d18a_aLsight_800DA7C8));
    work->f870 = pTex;
    if (!pTex)
    {
        return -1;
    }

    pPrim->raise = 500;

    for (i = 0; i < 2; i++)
    {
        pPoly = pPrim->packs[i];

        for (j = 0; j < 2; j++)
        {
            LSTORE(COLOR_BLACK, &pPoly->r0);
            LSTORE(COLOR_GRAY, &pPoly->r1);
            LSTORE(COLOR_BLACK, &pPoly->r2);
            LSTORE(COLOR_GRAY, &pPoly->r3);
            setPolyGT4(pPoly);
            setSemiTrans(pPoly, 1);
            pPoly->tpage = pTex->tpage;
            pPoly->clut = pTex->clut;
            pPoly++;
        }
    }

    temp_s2 = temp_s1 + 2;

    temp_s1[2].vx = -100;
    temp_s1[0].vx = -100;
    temp_s1[3].vy = -300;
    temp_s2[0].vy = -300;
    temp_s1[1].vy = -300;
    temp_s1[0].vy = -300;
    temp_s2[0].vz = 300;
    temp_s1[0].vz = 300;
    temp_s1[1].vx = -800;
    temp_s1[1].vz = 2000;
    temp_s1[3].vx = 800;
    temp_s1[3].vz = 2000;

    DG_InvisiblePrim(pPrim);
    work->f874 = pPrim;
    return 0;
}
void d18a_snake18_800D48FC(Snake18Work *work)
{
    int status;
    unsigned short stance;

    stance = GM_PlayerStance;
    work->f8FE = stance;

    if ((unsigned int)(work->f89C - 2) < 3)
    {
        work->f8AC = d18a_snake18_800CFF5C;
    }
    else
    {
        status = GM_PlayerStatus;
        if (status & 2)
        {
            d18a_snake18_800CB3E8(work);
            work->f8AC = d18a_snake18_800CEEAC;
        }
        else
        {
            switch ((short)stance)
            {
            case 1:
                work->f8AC = d18a_snake18_800CD768;
                break;
            case 2:
                work->f8AC = d18a_snake18_800CD808;
                break;
            case 3:
                work->f8FE = 2;
                GM_PlayerStatus = status | 0x42;
                d18a_snake18_800CB3E8(work);
                work->f8AC = d18a_snake18_800CEEAC;
                break;
            default:
                work->f8AC = d18a_snake18_800CD64C;
                break;
            }
        }
    }

    work->f8B0 = 0;
    work->f912 = 0;
    work->f910 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

extern void d18a_snake18_800CD040(Snake18Work *work);
extern void d18a_snake18_800CD4C0(Snake18Work *work);
extern int  d18a_snake18_800D4784(Snake18Work *work);

int d18a_snake18_800D49FC(Snake18Work *work)
{
    char *opt;
    int   option;
    int   weapon_id;
    int   initial_action;

    work->f798 = -1;
    work->f7E4 = 0;
    work->f850 = NULL;
    work->f854 = 0;
    work->f85C = 0;
    work->f864 = -1;
    work->f868 = 0;
    GM_WeaponChanged = 1;

    d18a_snake18_800CD040(work);

    work->f898 = 0;
    work->f89C = -1;
    work->f8A0 = 0;

    d18a_snake18_800CD4C0(work);

    if (d18a_snake18_800D4784(work) < 0)
    {
        return -1;
    }

    option = 'o';
    weapon_id = GM_CurrentWeaponId;
    initial_action = 0x1C2;
    work->f8B0 = 0;
    work->f8B8 = 0;
    work->f8B4 = NULL;
    work->f8BC = NULL;
    work->f8C0 = NULL;
    work->f8F8 = 0;
    work->f8FC = 0;
    work->f8FD = 0;
    work->f900 = initial_action;
    work->f912 = 0;
    work->f910 = 0;
    work->f924 = 0;
    work->f8A8 = &d18a_dword_800C36C8[weapon_id];
    work->f914 = DG_ZeroVector;
    work->f91C = work->control.mov;
    work->f934 = 0;
    work->f92C = 0;
    work->f92E = 0;
    work->f90C = 0;
    work->f90D = 0;
    work->f90E = 0;

    opt = GCL_GetOption(option);
    if (opt != NULL)
    {
        work->f92A = GCL_StrToInt(opt);
    }
    else
    {
        work->f92A = 0;
    }

    d18a_snake18_800D48FC(work);
    GM_ConfigObjectAction(&work->body, d18a_snake18_800CB280(work, work->f8FE), 0, 0);
    return 0;
}

int d18a_snake18_800D4B84( Snake18Work *work )
{
    d18a_snake18_800CB2EC( work );
    return 0;
}
extern SVECTOR d18a_dword_800C3A28;

int d18a_snake18_800D4BA4(Snake18Work *work)
{
    TARGET *target = GM_AllocTarget();
    work->f7E8 = (short *)target;
    if (target == NULL)
    {
        return -1;
    }

    GM_SetTarget(target, 0x9F, work->f930, &d18a_dword_800C3A28);
    GM_SetPowerTarget(target, 1, -1, GM_SnakeCurrentHealth, 0, &DG_ZeroVector);
    GM_SetCaptureTarget(target, 0, 0, &work->f840, &work->f848);
    return 0;
}

int d18a_snake18_800D4C44( Snake18Work *work, int name, int where )
{
    SVECTOR  shadow;
    CONTROL *ctrl;
    OBJECT  *body;
    char    *opt;
    int      seg_flag;

    if ( name == GV_StrCode( "スネーク" ) )
    {
        work->f930 = HZD_SEG_NO_COLLIDE;
        work->pad = &GV_PadData[ 0 ];
    }
    else
    {
        work->f930 = HZD_SEG_NO_NAVIGATE;
        work->pad = &GV_PadData[ 1 ];
    }

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, where ) < 0 )
    {
        return -1;
    }

    seg_flag = HZD_SEG_NO_COLLIDE;

    GM_ConfigControlString( ctrl, GCL_GetOption( 'p' ), GCL_GetOption( 'd' ) );
    GM_ConfigControlHazard( ctrl, d18a_dword_800C37F8, 450, 450 );
    ctrl->seg_flag = seg_flag;
    GM_ConfigControlAttribute( ctrl, RADAR_VISIBLE );
    GM_ConfigControlTrapCheck( ctrl );

    body = &work->body;
    if ( work->f930 == seg_flag )
    {
        opt = GCL_GetOption( 'm' );
        if ( opt != NULL )
        {
            GM_InitObject( body, GCL_StrToInt( opt ), BODY_FLAG, MOTION_DATA );
        }
        else
        {
            GM_InitObject( body, BODY_DATA, BODY_FLAG, MOTION_DATA );
        }
    }
    else
    {
        GM_InitObject( body, BODY_DATA2, BODY_FLAG, MOTION_DATA );
    }

    GM_ConfigObjectJoint( body );
    GM_ConfigMotionControl( body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, &work->control, work->rots );
    GM_ConfigObjectLight( body, work->light );

    if ( d18a_snake18_800D4B84( work ) < 0 )
    {
        return -1;
    }

    if ( d18a_snake18_800D49FC( work ) < 0 )
    {
        return -1;
    }

    if ( d18a_snake18_800D4BA4( work ) < 0 )
    {
        return -1;
    }

    GM_PlayerControl = ctrl;
    GM_PlayerBody = body;

    shadow.vx = 0;
    shadow.vy = 6;
    shadow.vz = 12;
    shadow.pad = 15;
    work->shadow = NewShadow2( ctrl, body, shadow, &work->enable_shadow );
    if ( work->shadow == NULL )
    {
        return -1;
    }

    return 0;
}

const char d18a_dword_800DA7F4[] = "snake18.c";

extern void d18a_snake18_800D4388(Snake18Work *work);
extern void d18a_snake18_800D46CC(Snake18Work *work);

int d18a_snake18_800D4E94(int arg1, int arg2)
{
    GV_ACT *act = (GV_ACT *)GV_NewActor(4, 0x940);
    if (act == NULL)
    {
        return 0;
    }
    GV_SetNamedActor(act, d18a_snake18_800D4388, d18a_snake18_800D46CC,
                     d18a_dword_800DA7F4);
    if (d18a_snake18_800D4C44((Snake18Work *)act, arg1, arg2) < 0)
    {
        GV_DestroyActor(act);
        return 0;
    }
    return (int)act;
}
