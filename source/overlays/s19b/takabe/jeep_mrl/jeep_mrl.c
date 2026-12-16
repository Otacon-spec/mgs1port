#include "common.h"
#include <libgte.h>
#include <rand.h>
#include "game/game.h"

typedef struct _Work
{
    GV_ACT   actor;                                    /* 0x000 */
    CONTROL *root_ctrl;                                /* 0x020 */
    MATRIX  *root_mat;                                 /* 0x024 */
    CONTROL  control;                                  /* 0x028 */
    OBJECT   body;                                     /* 0x0A4 */
    char     pad_18C[0x18C - 0xA4 - sizeof(OBJECT)];
    DG_OBJS *field_18C;                                /* 0x18C */
    char     pad_2B0[0x2B0 - 0x18C - sizeof(DG_OBJS *)];
    TARGET   field_2B0;                                /* 0x2B0 */
    char     pad_3A0[0x3A0 - 0x2B0 - sizeof(TARGET)];
    SVECTOR  field_3A0;                                /* 0x3A0 */
    SVECTOR  field_3A8;                                /* 0x3A8 */
    char     pad_3B8[0x3B8 - 0x3A8 - sizeof(SVECTOR)];
    SVECTOR  field_3B8;                                /* 0x3B8 */
    char     pad_3C8[0x3C8 - 0x3B8 - sizeof(SVECTOR)];
    short    field_3C8;                                /* 0x3C8 */
    short    field_3CA;                                /* 0x3CA */
    int      field_3CC;                                /* 0x3CC */
    int      field_3D0;                                /* 0x3D0 */
    int      field_3D4;                                /* 0x3D4 */
    char     pad_3DC[0x3DC - 0x3D4 - sizeof(int)];
    int      field_3DC;                                /* 0x3DC */
    int      field_3E0;                                /* 0x3E0 */
    char     pad_3E8[0x3E8 - 0x3E0 - sizeof(int)];
    int      field_3E8;                                /* 0x3E8 */
    int      field_3EC;                                /* 0x3EC */
    char     pad_3F8[0x3F8 - 0x3EC - sizeof(int)];
    void   (*field_3F8)(struct _Work *);                /* 0x3F8 */
    char     pad_750[0x750 - 0x3F8 - sizeof(void *)];
    SVECTOR  field_750;                                /* 0x750 */
    char     pad_7A0[0x7A0 - 0x750 - sizeof(SVECTOR)];
    MATRIX   field_7A0;                                /* 0x7A0 */
    char     pad_7E0[0x7E0 - 0x7A0 - sizeof(MATRIX)];
    int      field_7E0;                                /* 0x7E0 */
    int      field_7E4;                                /* 0x7E4 */
    TARGET  *target;                                   /* 0x7E8 */
    void    *field_7EC;                                /* 0x7EC: current state handler */
    char     pad_7F4[0x7F4 - 0x7EC - sizeof(void *)];
    int      field_7F4;                                /* 0x7F4: frame counter */
    char     pad_7FC[0x7FC - 0x7F4 - sizeof(int)];
    int      field_7FC;                                /* 0x7FC: action id */
    int      field_800;                                /* 0x800: flags */
    char     pad_818[0x818 - 0x800 - sizeof(int)];
    short    field_818;                                /* 0x818 */
    short    field_81A;                                /* 0x81A */
    short    field_81C;                                /* 0x81C */
    short    field_81E;                                /* 0x81E */
} Work;

typedef struct _JEEP_SYSTEM
{
    char     pad1[0x4];
    CONTROL *control;
    char     pad2a[0x40 - 0x8];
    int      field_40;
    char     pad2b[0x4C - 0x44];
    int      field_4C;
    int      field_50;
    char     pad2c[0x60 - 0x50 - sizeof(int)];
    OBJECT  *snake_body;
    OBJECT  *meryl_body;
    char     pad3[0x78 - 0x64 - sizeof(OBJECT *)];
    int      field_78;
} JEEP_SYSTEM;

typedef struct _MerylMotionLayout
{
    char            pad_188[0x188];
    MOTION_CONTROL  m_ctrl;
    MOTION_SEGMENT  m_segs1[17];
    char            pad_43C[0x43C - 0x1D8 - sizeof(MOTION_SEGMENT[17])];
    MOTION_SEGMENT  m_segs2[17];
    char            pad_6A0[0x6A0 - 0x43C - sizeof(MOTION_SEGMENT[17])];
    SVECTOR         rots[16];
    SVECTOR         adjust[16];
    MATRIX          light;
} MerylMotionLayout;

extern JEEP_SYSTEM Takabe_JeepSystem;

extern Work *s19b_dword_800DE64C;

void s19b_jeep_mrl_800D2CE8(Work *work)
{
    if (work->field_3E0 == 0)
    {
        work->field_3D0 = GV_NearSpeed(work->field_3D0, work->field_3D4, 5);
    }
    else
    {
        work->field_3D0 = GV_NearSpeed(work->field_3D0, work->field_3D4, 10);
    }
}
extern void s19b_jeep_gls_800CEC24(int arg0, SVECTOR *out);

void s19b_jeep_mrl_800D2D3C(Work *work)
{
    CONTROL *ctl = &work->control;
    SVECTOR  rot;
    SVECTOR  vec;

    memset(&vec, 0, 8);
    vec.vz = work->field_3D0;
    rot = vec;
    DG_SetPos2(&DG_ZeroVector, &work->field_3B8);
    DG_RotVector(&rot, &rot, 1);
    work->field_3A0.vx = rot.vx;
    work->field_3A0.vz = rot.vz;
    s19b_jeep_gls_800CEC24(ctl->mov.vz - 0x640, &vec);
    GV_SubVec3(&vec, &ctl->mov, &vec);
    vec.vx += work->field_3C8;
    vec.vx += rsin(work->field_3CC << 5) * 50 >> 12;
    work->field_3B8.vy = GV_VecDir2(&vec);
    work->field_3CC++;
    work->field_3D4 = GV_NearSpeed(work->field_3D4, 0x190, 0xa);
}
extern void s19b_jeep_mrl_800D2F54(Work *work);
extern void s19b_jeep_mrl_800D36A4(Work *work);
extern void s19b_jeep_mrl_800D37D0(Work *work);

void s19b_jeep_mrl_800D2E78(Work *work)
{
    int   state;

    s19b_jeep_mrl_800D2CE8(work);
    s19b_jeep_mrl_800D2D3C(work);
    if ((work->field_3CC & 0x3F) == 0)
    {
        work->field_3CA = (rand() * 1200 >> 15) - 0x258;
    }
    work->field_3C8 = GV_NearSpeed(work->field_3C8, work->field_3CA, 0x1E);

    state = Takabe_JeepSystem.field_40;
    if (state == 0)
    {
        return;
    }
    if (state == 1)
    {
        work->field_3F8 = s19b_jeep_mrl_800D2F54;
        return;
    }
    else if (state == 3)
    {
        work->field_3F8 = s19b_jeep_mrl_800D2F54;
        return;
    }
    else if (state == 6)
    {
        work->field_3F8 = s19b_jeep_mrl_800D36A4;
        return;
    }
    else if (state == 7)
    {
        work->field_3F8 = s19b_jeep_mrl_800D37D0;
        return;
    }
}
extern int  s19b_jeep_gls_800CEDFC(int arg0, int arg1);
extern int  s19b_dword_800DE648;
extern int  s19b_dword_800C39B0;
extern int  s19b_dword_800C39A0;
extern void s19b_jblood_800C850C(MATRIX *, MATRIX *);
extern void Voicesys_800CE2D0(void);
extern void Voicesys_800CE5F8(int, int);
extern void Voicesys_800CE6AC(int);
extern void *NewPadVibration(unsigned char *, int);
extern int  s19b_jeep_mrl_800D39F0(void);
extern void s19b_jeep_mrl_800D32C4(Work *work);
extern void s19b_jeep_mrl_800D3A54(SVECTOR *, SVECTOR *, int, int);
extern void s19b_jeep_mrl_800D3CA8(Work *, int);

void s19b_jeep_mrl_800D2F54(Work *work)
{
    CONTROL *control = &work->control;
    SVECTOR  rot;
    SVECTOR  vec;

    switch (work->field_3DC)
    {
    case 0:
        work->field_3CC = 0;
        work->field_3DC = 5;
    case 1:
        s19b_jeep_mrl_800D2D3C(work);
        work->field_3C8 = GV_NearSpeed(work->field_3C8, 0xFA, 0x1E);
        work->field_3D0 = GV_NearSpeed(work->field_3D0, work->field_3D4, 5);
        if (s19b_jeep_gls_800CEDFC(control->mov.vz, 0xDAC) == 9)
        {
            work->field_3DC = 2;
            work->field_3A8 = work->field_3A0;
            Takabe_JeepSystem.field_50 |= 0x20020;
            GM_SeSet(&control->mov, 0xB6);
            NewPadVibration((unsigned char *)&s19b_dword_800C39B0, 2);
            GM_SetSound(0xFF0000FE, 0);
        }
        break;

    case 2:
        memset(&vec, 0, 8);
        vec.vz = work->field_3D0;
        rot = vec;
        DG_SetPos2(&DG_ZeroVector, &work->field_3B8);
        DG_RotVector(&rot, &rot, 1);
        work->field_3A8.vx = GV_NearExp8(work->field_3A8.vx, 0);
        work->field_3A8.vz = GV_NearExp8(work->field_3A8.vz, 0);
        work->field_3A0.vx = rot.vx + work->field_3A8.vx;
        work->field_3A0.vz = rot.vz + work->field_3A8.vz;
        work->field_3B8.vy = GV_NearExp8(work->field_3B8.vy, 0xC00);
        work->field_3D0 = GV_NearExp4(work->field_3D0, 0);
        work->field_3E8 = 0;
        if ((unsigned)(work->field_3D0 - 6) < 0x2C)
        {
            s19b_jblood_800C850C(&work->field_18C->objs[1].world, (MATRIX *)work->body.flag);
            s19b_jblood_800C850C(&work->field_18C->objs[2].world, (MATRIX *)work->body.flag);
        }
        work->field_3E8 = 0;
        work->field_3EC = GV_NearSpeed(work->field_3EC, -0x190, 0x14);
        if (work->field_3A0.vx == 0 && work->field_3A0.vz == 0)
        {
            work->field_3DC = 3;
            Takabe_JeepSystem.field_50 &= 0xFFFDFFDF;
            Takabe_JeepSystem.field_50 &= 0xFFFEFFFF;
            work->field_3CC = 0;
        }
        break;

    case 3:
        work->field_3CC++;
        work->field_3EC = GV_NearSpeed(work->field_3EC, -0x12C, 0xA);
        if (s19b_jeep_mrl_800D39F0() == 1)
        {
            work->field_3DC = 4;
            work->field_3CC = 0;
            Voicesys_800CE6AC(1);
            Voicesys_800CE2D0();
        }
        else if (work->field_3CC == 0x5A)
        {
            Voicesys_800CE5F8(0xA, 2);
        }
        break;

    case 4:
        if (++work->field_3CC >= 0x3D)
        {
            work->field_3F8 = s19b_jeep_mrl_800D32C4;
            work->field_3DC = 0;
        }
        break;

    case 5:
        s19b_jeep_mrl_800D2D3C(work);
        work->field_3C8 = GV_NearSpeed(work->field_3C8, 0xFA, 0x1E);
        work->field_3D0 = GV_NearSpeed(work->field_3D0, work->field_3D4, 5);
        if (s19b_jeep_gls_800CEDFC(control->mov.vz, 0x34BC) == 9)
        {
            Voicesys_800CE2D0();
            work->field_3DC = 1;
        }
        break;
    }
}

void s19b_jeep_mrl_800D32C4(Work *work)
{
    CONTROL *control = &work->control;
    SVECTOR  vec;

    switch (work->field_3DC)
    {
    case 0:
        work->field_3DC = 1;
        work->field_3CC = 0;
        work->field_3EC = -0x12C;
        Takabe_JeepSystem.field_50 |= 0x20020;
        Takabe_JeepSystem.field_50 |= 0x10000;
        GM_SeSet(&control->mov, 0xBB);
        NewPadVibration((unsigned char *)&s19b_dword_800C39A0, 2);
    case 1:
        work->field_3C8 = GV_NearSpeed(work->field_3C8, 0x2EE, 0x32);
        vec = DG_ZeroVector;
        s19b_jeep_mrl_800D3A54(&vec, (SVECTOR *)&work->field_3B8.vy, work->field_3EC, work->field_3D0);
        work->field_3A0.vx = vec.vx;
        work->field_3A0.vz = vec.vz;
        work->field_3D0 = GV_NearSpeed(work->field_3D0, -0xFA, 0xA);
        work->field_3EC = GV_NearSpeed(work->field_3EC, -0x190, 0xA);
        if ((work->field_3B8.vy & 0xFFF) < 0x708)
        {
            work->field_3DC = 2;
        }
        break;

    case 2:
        work->field_3C8 = GV_NearSpeed(work->field_3C8, 0x2EE, 0x32);
        vec = DG_ZeroVector;
        s19b_jeep_mrl_800D3A54(&vec, (SVECTOR *)&work->field_3B8.vy, work->field_3EC, work->field_3D0);
        work->field_3A0.vx = vec.vx;
        work->field_3A0.vz = vec.vz;
        work->field_3D0 = GV_NearSpeed(work->field_3D0, 0, 0x14);
        work->field_3EC = GV_NearSpeed(work->field_3EC, 0, 7);
        if (work->field_3D0 == 0)
        {
            work->field_3CC = 0;
            work->field_3DC = 5;
            GM_SeSet(&control->mov, 0xB4);
            NewPadVibration((unsigned char *)&s19b_dword_800C39A0, 2);
            Takabe_JeepSystem.field_50 &= 0xFFFDFFDF;
            Takabe_JeepSystem.field_50 |= 0x200;
        }
        break;

    case 3:
        s19b_jeep_mrl_800D2D3C(work);
        work->field_3C8 = GV_NearSpeed(work->field_3C8, 0x3E8, 0x32);
        work->field_3D0 = GV_NearSpeed(work->field_3D0, work->field_3D4, s19b_dword_800DE648);
        s19b_dword_800DE648 += 2;
        work->field_3EC = GV_NearSpeed(work->field_3EC, 0x32, 0xA);
        if (s19b_jeep_gls_800CEDFC(control->mov.vz, -0xCB2) == 9)
        {
            work->field_3DC = 4;
        }
        if (work->field_3D0 < 0xC8)
        {
            s19b_jblood_800C850C(&work->field_18C->objs[1].world, (MATRIX *)work->body.flag);
            s19b_jblood_800C850C(&work->field_18C->objs[2].world, (MATRIX *)work->body.flag);
        }
        break;

    case 4:
        s19b_jeep_mrl_800D2D3C(work);
        work->field_3C8 = GV_NearSpeed(work->field_3C8, 0x258, 0x32);
        work->field_3D0 = GV_NearSpeed(work->field_3D0, 0x190, 5);
        work->field_3EC = GV_NearSpeed(work->field_3EC, 0, 7);
        if (s19b_jeep_gls_800CEDFC(control->mov.vz, -0x1770) == 9)
        {
            work->field_3DC = -1;
        }
        work->field_3EC = GV_NearSpeed(work->field_3EC, 0, 0x14);
        break;

    case 5:
        work->field_3EC = GV_NearSpeed(work->field_3EC, 0x64, 0x1E);
        if (++work->field_3CC >= 6)
        {
            work->field_3DC = 3;
            work->field_3C8 = 0x2EE;
            work->field_3D0 = 0;
            s19b_dword_800DE648 = 2;
            GM_SeSet(0, 0xC0);
        }
        break;
    }

    if (work->field_3DC == -1)
    {
        work->field_3F8 = s19b_jeep_mrl_800D2E78;
        work->field_3DC = 0;
    }
    s19b_jeep_mrl_800D3CA8(work, 0);
}
extern void s19b_jlamp_800D0FE4(int arg0);
extern void s19b_jeep_mrl_800D2E78(Work *work);

void s19b_jeep_mrl_800D36A4(Work *work)
{
    CONTROL *control;
    int      one;
    int      speed;

    control = &work->control;

    s19b_jeep_mrl_800D2CE8(work);
    s19b_jeep_mrl_800D2D3C(work);
    one = 1;

    switch (work->field_3DC)
    {
    case 0:
        work->field_3C8 = GV_NearSpeed(work->field_3C8, 750, 50);
        if (s19b_jeep_gls_800CEDFC(control->mov.vz, 2000) == 10)
        {
            work->field_3DC = one;
            s19b_jlamp_800D0FE4(3);
            GM_SeSet(0, 0xC2);
        }
        break;

    case 1:
        work->field_3C8 = GV_NearSpeed(work->field_3C8, 1500, 50);
        if (s19b_jeep_gls_800CEDFC(control->mov.vz, 3000) == 12)
        {
            work->field_3DC = 2;
            s19b_jlamp_800D0FE4(1);
            GM_SeSet(0, 0xC2);
        }
        break;

    case 2:
        speed = GV_NearSpeed(work->field_3C8, 750, 50);
        work->field_3C8 = speed;
        if ((short)speed == 750)
        {
            work->field_3F8 = s19b_jeep_mrl_800D2E78;
            work->field_3DC = 0;
        }
        break;
    }
}
extern int  s19b_dword_800C39CC;
extern void s19b_jeep_mrl_800D3928(Work *work);

void s19b_jeep_mrl_800D37D0(Work *work)
{
    CONTROL *control;
    int      one;
    int      speed;

    control = &work->control;

    s19b_jeep_mrl_800D2CE8(work);
    s19b_jeep_mrl_800D2D3C(work);
    one = 1;

    switch (work->field_3DC)
    {
    case 0:
        work->field_3C8 = GV_NearSpeed(work->field_3C8, -750, 50);
        if (s19b_jeep_gls_800CEDFC(control->mov.vz, 2000) == 11)
        {
            work->field_3DC = one;
            s19b_jlamp_800D0FE4(4);
        }
        break;

    case 1:
        work->field_3C8 = GV_NearSpeed(work->field_3C8, -1350, 50);
        if (s19b_jeep_gls_800CEDFC(control->mov.vz, 3000) == 13)
        {
            work->field_3DC = 2;
            s19b_jlamp_800D0FE4(1);
        }

        s19b_dword_800C39CC++;
        if (s19b_dword_800C39CC >= 10)
        {
            s19b_dword_800C39CC = 0;
            GM_SeSet(0, 0xC1);
        }
        break;

    case 2:
        speed = GV_NearSpeed(work->field_3C8, -750, 50);
        work->field_3C8 = speed;
        if ((short)speed == -750)
        {
            work->field_3F8 = s19b_jeep_mrl_800D3928;
            work->field_3DC = 0;
        }
        break;
    }
}

extern void s19b_jeep_mrl_800D2D3C(Work *work);

void s19b_jeep_mrl_800D3928(Work *work)
{
    s19b_jeep_mrl_800D2CE8(work);
    s19b_jeep_mrl_800D2D3C(work);
    if ((work->field_3CC & 0x3F) == 0)
    {
        work->field_3CA = (rand() * 60 >> 15) - 0x258;
    }
    work->field_3C8 = GV_NearSpeed(work->field_3C8, work->field_3CA, 0x1E);
}

int s19b_jeep_mrl_800D399C(void)
{
    return s19b_dword_800DE64C->field_3D0;
}
int s19b_jeep_mrl_800D39B4(SVECTOR *dst)
{
    *dst = s19b_dword_800DE64C->control.mov;
    return s19b_dword_800DE64C->field_3C8;
}
extern CONTROL *GM_WhereList[96];
extern int      GM_N_WhereList;

int s19b_jeep_mrl_800D39F0(void)
{
    CONTROL **where = GM_WhereList;
    MAP      *map   = (*where)->map;
    int       count = 0;
    int       n;

    for (n = GM_N_WhereList; n > 0; n--)
    {
        CONTROL *control = *where;
        if ((control->radar_atr & 1) && control->map == map)
        {
            count++;
        }
        where++;
    }
    return count;
}

const SVECTOR s19b_dword_800DDDC4 = {0, 0, 0x465};

void s19b_jeep_mrl_800D3A54(SVECTOR *position, SVECTOR *rotation, int scale, int angle)
{
    SVECTOR offset;
    SVECTOR transformed;
    SVECTOR base;
    SVECTOR direction;
    MATRIX  matrix;
    int     flag;

    base = s19b_dword_800DDDC4;
    direction = DG_ZeroVector;
    direction.vz = angle;
    matrix = DG_ZeroMatrix;

    RotMatrixY(rotation->vx, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&base, &base, &flag);
    RotTransSV(&direction, &transformed, &flag);

    transformed.vx = transformed.vx * rcos(scale) / 4096;
    transformed.vz = transformed.vz * rcos(scale) / 4096;
    GV_AddVec3(position, &transformed, position);

    matrix = DG_ZeroMatrix;
    RotMatrixY(scale, &matrix);
    SetRotMatrix(&matrix);
    RotTransSV(&direction, &offset, &flag);
    GV_AddVec3(&base, &offset, &offset);
    GV_SubVec3(&offset, &transformed, &base);
    rotation->vx = ratan2(base.vx, base.vz);
}
extern SVECTOR s19b_dword_800C39D0[];
extern int s19b_dword_800C399C;
extern int s19b_dword_800C3994;
extern void *NewPadVibration(unsigned char *, int);

void s19b_jeep_mrl_800D3CA8(Work *work, int arg1)
{
    DG_SetPos2(&work->control.mov, &work->control.rot);
    DG_PutVector(&s19b_dword_800C39D0[arg1], &work->field_2B0.center, 1);
    work->field_2B0.vital = 8;
    if (GM_PowerTarget(&work->field_2B0) == 0)
    {
        return;
    }
    NewPadVibration((unsigned char *)&s19b_dword_800C399C, 1);
    NewPadVibration((unsigned char *)&s19b_dword_800C3994, 0);
}
extern SVECTOR s19b_dword_800C39E0;
extern SVECTOR s19b_dword_800DE788;
void s19b_jeep_mrl_800D47B8(Work *work);

void s19b_jeep_mrl_800D3D30(Work *work)
{
    CONTROL *control;
    OBJECT  *body;
    DG_OBJS *objs;

    control = &work->control;

    s19b_jeep_mrl_800D47B8(work);
    body = &work->body;
    GM_ActMotion(body);
    sna_act_helper2_helper2_80033054(work->field_7E0, &work->field_750);
    work->field_750.vy = GV_NearSpeed(work->field_750.vy, work->field_7E4, 200);

    control->turn = DG_ZeroVector;
    control->rot = control->turn;
    control->mov = s19b_dword_800C39E0;
    GM_ActControl(control);
    GM_ActObject(body);

    objs = body->objs;
    CompMatrix(work->root_mat, (MATRIX *)objs, (MATRIX *)objs);
    control->mov.vx = objs->world.t[0];
    control->mov.vy = objs->world.t[1];
    control->mov.vz = objs->world.t[2];
    DG_GetLightMatrix(&control->mov, &work->field_7A0);

    s19b_dword_800DE788.vx = body->objs->objs[6].world.t[0];
    s19b_dword_800DE788.vy = body->objs->objs[6].world.t[1];
    s19b_dword_800DE788.vz = body->objs->objs[6].world.t[2];
    GM_MoveTarget(work->target, &control->mov);
}
int s19b_jeep_mrl_800D3E98(Work *work, int name, int variant)
{
    CONTROL           *control;
    OBJECT            *body;
    MerylMotionLayout *motion;
    int                archive;

    control = &work->control;
    if (GM_InitControl(control, name, GM_CurrentMap) < 0)
    {
        return -1;
    }

    control->mov = work->root_ctrl->mov;
    control->rot = work->root_ctrl->rot;
    GM_ConfigControlInterp(control, 4);

    body = &work->body;
    if (variant == 0)
    {
        GM_InitObject(body, GV_StrCode("meryl"), 0x2D,
                      GV_StrCode("mel_19b"));
        work->field_7E0 = GV_StrCode("メリル");
        work->field_818 = 0x82;
        work->field_81A = 0x83;
        work->field_81C = 0x84;
        work->field_81E = 0x82;
    }
    else
    {
        GM_InitObject(body, GV_StrCode("otacom"), 0x2D,
                      GV_StrCode("mel_19b"));
        work->field_7E0 = GV_StrCode("オタコン");
        work->field_818 = 0x85;
        work->field_81A = 0x86;
        work->field_81C = 0x87;
        work->field_81E = 0x85;
    }

    motion = (MerylMotionLayout *)work;
    GM_ConfigObjectJoint(body);
    archive = GV_StrCode("mel_19b");
    GM_ConfigMotionControl(body, &motion->m_ctrl, archive, motion->m_segs1,
                           motion->m_segs2, control, motion->rots);
    GM_ConfigObjectLight(body, &motion->light);
    GM_ConfigObjectAction(body, 0, 0, 0);
    GM_ActMotion(&work->body);
    GM_ConfigMotionAdjust(body, motion->adjust);
    work->target = GM_AllocTarget();

    Takabe_JeepSystem.meryl_body = body;
    control->r_sphere = -2;
    return 0;
}

void s19b_jeep_mrl_800D4098(Work *work)
{
    GM_FreeTarget(work->target);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
}
extern void s19b_jeep_mrl_800D3D30(Work *work);
extern int  s19b_jeep_mrl_800D3E98(Work *work, int name, int arg2);
void *s19b_jeep_mrl_800D40D4(int arg0, int arg1, int arg2)
{
    Work *work = GV_NewActor(GV_ACTOR_AFTER, 0x820);

    if (work != NULL)
    {
        GV_SetNamedActor(work, s19b_jeep_mrl_800D3D30, s19b_jeep_mrl_800D4098,
                         "jeep_mrl.c");
        work->root_ctrl = (CONTROL *)arg0;
        work->root_mat = (MATRIX *)arg1;
        if (s19b_jeep_mrl_800D3E98(work, GV_StrCode("meryl"), arg2) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return work;
}

extern void s19b_jeep_mrl_800D424C(Work *work, int arg1);
extern void s19b_jeep_mrl_800D4290(Work *work, int arg1);
extern void s19b_jeep_mrl_800D43AC(Work *work, int arg1);
extern void s19b_jeep_mrl_800D4414(Work *work, int arg1);
extern void s19b_jeep_mrl_800D4574(Work *work, int arg1);
extern void s19b_jeep_mrl_800D46D4(Work *work, int arg1);

int s19b_jeep_mrl_800D4188(Work *work)
{
    int flags = work->field_800;

    if (flags & 2)
    {
        work->field_7EC = (void *)s19b_jeep_mrl_800D46D4;
        work->field_7F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (flags & 1)
    {
        work->field_7EC = (void *)s19b_jeep_mrl_800D424C;
        work->field_7F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (flags & 0x20)
    {
        work->field_7EC = (void *)s19b_jeep_mrl_800D4414;
        work->field_7F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (flags & 0x200)
    {
        work->field_7EC = (void *)s19b_jeep_mrl_800D4574;
        work->field_7F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (flags & 0x1000)
    {
        work->field_7EC = (void *)s19b_jeep_mrl_800D43AC;
        work->field_7F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if ((flags & 0x10000) == 0)
    {
        work->field_7EC = (void *)s19b_jeep_mrl_800D4290;
        work->field_7F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    return 0;
}

void s19b_jeep_mrl_800D424C(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    s19b_jeep_mrl_800D4188(work);
}
void s19b_jeep_mrl_800D4290(Work *work, int arg1)
{
    SVECTOR sp10;
    int     diff;

    if (arg1 == 0)
    {
        work->field_7FC = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    if ((Takabe_JeepSystem.field_4C & 1) && GV_RandU(0x100) < 0x14)
    {
        GM_SeSet(&work->control.mov, work->field_81C);
    }
    GV_SubVec3(&GM_PlayerPosition, &work->control.mov, &sp10);

    diff = (GM_PlayerControl->rot.vy - work->control.rot.vy) - work->root_ctrl->rot.vy;
    diff &= 0xFFF;
    if (diff & 0x800)
    {
        diff -= 0x1000;
    }
    if (diff < -0x400)
    {
        diff = -0x400;
    }
    if (diff > 0x400)
    {
        diff = 0x400;
    }
    work->field_7E4 = diff;

    if (work->field_800 & 0x10000)
    {
        work->field_7E4 = 0;
        if (s19b_jeep_mrl_800D4188(work) == 0)
        {
            work->field_7EC = (void *)s19b_jeep_mrl_800D424C;
            work->field_7F4 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}
void s19b_jeep_mrl_800D43AC(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 7;
        GM_ConfigObjectAction(&work->body, 7, 0, 4);
    }
    if (work->field_800 & 0x10000)
    {
        work->field_7EC = (void *)s19b_jeep_mrl_800D424C;
        work->field_7F4 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
extern void s19b_jeep_mrl_800D4488(Work *work, int arg1);
extern void s19b_jeep_mrl_800D4500(Work *work, int arg1);
extern void s19b_jeep_mrl_800D45E8(Work *work, int arg1);
extern void s19b_jeep_mrl_800D4660(Work *work, int arg1);

void s19b_jeep_mrl_800D4414(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 7;
        GM_ConfigObjectAction(&work->body, 7, 0, 4);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->body.is_end == 0) return;
    work->field_7EC = (void *)s19b_jeep_mrl_800D4488;
    work->field_7F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4488(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 8;
        GM_ConfigObjectAction(&work->body, 8, 0, 0);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->field_800 & 0x20000) return;
    work->field_7EC = (void *)s19b_jeep_mrl_800D4500;
    work->field_7F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4500(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 9;
        GM_ConfigObjectAction(&work->body, 9, 0, 4);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->body.is_end == 0) return;
    work->field_7EC = (void *)s19b_jeep_mrl_800D424C;
    work->field_7F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4574(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 1;
        GM_ConfigObjectAction(&work->body, 1, 0, 4);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->body.is_end == 0) return;
    work->field_7EC = (void *)s19b_jeep_mrl_800D45E8;
    work->field_7F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D45E8(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 2;
        GM_ConfigObjectAction(&work->body, 2, 0, 0);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->field_800 & 0x20000) return;
    work->field_7EC = (void *)s19b_jeep_mrl_800D4660;
    work->field_7F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_jeep_mrl_800D4660(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 3;
        GM_ConfigObjectAction(&work->body, 3, 0, 4);
    }
    if (s19b_jeep_mrl_800D4188(work) != 0) return;
    if (work->body.is_end == 0) return;
    work->field_7EC = (void *)s19b_jeep_mrl_800D424C;
    work->field_7F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
void s19b_jeep_mrl_800D46D4(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_7FC = 0xD;
        GM_ConfigObjectAction(&work->body, 0xD, 0, 4);
        GM_SeSet(&work->control.mov, work->field_818);
    }
    if (work->body.is_end == 0) return;
    work->field_7EC = (void *)s19b_jeep_mrl_800D424C;
    work->field_7F4 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
void s19b_jeep_mrl_800D4744(Work *work)
{
    void (*fn)(Work *, int);
    int   old = work->field_7F4;

    work->field_7F4 = old + 1;
    fn = (void (*)(Work *, int))work->field_7EC;
    if (fn == 0)
    {
        fn = s19b_jeep_mrl_800D424C;
        work->field_7EC = (void *)fn;
        work->field_7FC = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    fn(work, old);
}

void s19b_jeep_mrl_800D47B8(Work *work)
{
    work->field_800 = Takabe_JeepSystem.field_50;
    Takabe_JeepSystem.field_50 &= 0xFFFF0000;
    s19b_jeep_mrl_800D4744(work);
}
