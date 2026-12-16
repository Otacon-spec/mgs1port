#include "linkvar.h"
#include "game/game.h"
#include "game/camera.h"

typedef struct _JEEP_SYSTEM
{
    char     pad1[0x4];
    CONTROL *control;
    char     pad2a[0x4C - 0x8];
    int      field_4C;
    int      field_50;
    char     pad2b[0x5C - 0x54];
    int      field_5C;
    OBJECT  *snake_body;
    char     pad3[0x78 - 0x60 - sizeof(OBJECT *)];
    int      field_78;
    char     pad4[0x128 - 0x78 - sizeof(int)];
    SVECTOR  field_128;
} JEEP_SYSTEM;

typedef struct _Work
{
    GV_ACT         actor;
    CONTROL       *root_ctrl;
    MATRIX        *root_mat;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[16 + 1];
    MOTION_SEGMENT m_segs2[16 + 1];
    SVECTOR        rots[16];          /* 0x6A0 */
    SVECTOR        adjust[16];        /* 0x720 */
    MATRIX         light[2];          /* 0x7A0 */

    SVECTOR        field_7E0;         /* 0x7E0 */

    OBJECT         weapon;            /* 0x7E8 */

    SVECTOR        field_8CC;         /* 0x8CC */
    SVECTOR        field_8D4;         /* 0x8D4 */
    char           pad_8E4[0x8E4 - 0x8D4 - sizeof(SVECTOR)];
    MATRIX         field_8E4;         /* 0x8E4 */
    int            field_904;         /* 0x904 */
    int            field_908;         /* 0x908 */
    int            field_90C;         /* 0x90C */
    char           pad_910[0x910 - 0x90C - sizeof(int)];

    TARGET        *target;            /* 0x910 */

    char           pad_918[0x918 - 0x910 - sizeof(TARGET *)];
    void          *field_918;         /* 0x918 */
    char           pad_920[0x920 - 0x918 - sizeof(void *)];
    int            field_920;         /* 0x920 */
    char           pad3a[0x928 - 0x920 - sizeof(int)];
    int            field_928;         /* 0x928 */
    int            field_92C;         /* 0x92C */
    char           pad3b[0x93C - 0x92C - sizeof(int)];

    int            hp;                /* 0x93C */

    int            field_940;         /* 0x940 */
    int            field_944;         /* 0x944 */
    int            field_948;         /* 0x948 */
    char           pad_950[0x950 - 0x948 - sizeof(int)];
    int            field_950;         /* 0x950 */
    char           pad4[0x958 - 0x950 - sizeof(int)];

    SVECTOR        pos;               /* 0x958 */
} Work;

extern JEEP_SYSTEM Takabe_JeepSystem;

/* gcc sinks a plain `work->field_928 = x` store into the branch-delay slot
   of the following GM_ call; routing the store through a char* alias keeps
   it in source order, matching the original. */
#define SET_WEAPON_ACTION(work, val) (*(int *)((char *)&(work)->field_928) = (val))

extern SVECTOR s19b_dword_800C39F8;

#define EXEC_LEVEL  GV_ACTOR_AFTER

#define MOTION_DATA GV_StrCode("sne_19b")
#define BODY_DATA   GV_StrCode("snake")
#define WEAPON_DATA GV_StrCode("jeep_gun")

#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE | DG_FLAG_GBOUND )
#define WEAPON_FLAG ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )

extern SVECTOR s19b_dword_800C39E8;

extern GM_SnakeCameraWork GM_SnakeCamera;

void s19b_jlamp2_800D613C(void *work);
void sna_act_helper2_helper2_80033054(int id, SVECTOR *vec);

void s19b_jeep_sne_800D47F8(Work *work) // Act
{
    int      health;
    int      temp;
    SVECTOR  sp10;
    SVECTOR  sp18;
    SVECTOR *pos;
    OBJECT  *body;
    CONTROL *control;

    body = &work->body;
    control = &work->control;
    sp10 = work->control.rot;
    work->control.rot = DG_ZeroVector;
    GM_ActMotion(body);
    work->control.rot = sp10;

    work->field_7E0.vx += work->control.step.vx;
    work->field_7E0.vz += work->control.step.vz;
    work->field_7E0.vy = work->body.height - 0x1F7;

    GM_ActControl(control);
    GM_ActObject(body);
    ScaleMatrix((MATRIX *)work->body.objs, (VECTOR *)&s19b_dword_800C39E8);
    DG_GetLightMatrix(&work->control.mov, work->light);
    s19b_jlamp2_800D613C(work);
    sna_act_helper2_helper2_80033054(0x21CA, &work->adjust[6]);

    GM_PlayerPosition = work->control.mov;

    pos = &Takabe_JeepSystem.field_128;
    pos->vx = work->body.objs->objs[6].world.t[0];
    pos->vy = work->body.objs->objs[6].world.t[1];
    pos->vz = work->body.objs->objs[6].world.t[2];

    GV_SubVec3(&Takabe_JeepSystem.control->mov, &work->pos, &sp18);
    work->pos = Takabe_JeepSystem.control->mov;
    GV_AddVec3(pos, &sp18, pos);

    GM_SnakeCamera.position = *pos;
    GM_SnakeCamera.target = GM_SnakeCamera.position;

    if (GM_GameOverTimer == 0)
    {
        if (GM_GameStatus & 0x104A2000)
        {
            work->target->vital = GM_SnakeCurrentHealth;
        }

        temp = work->target->vital;
        temp += GM_SnakeCurrentHealth - work->hp;
        if (temp > GM_SnakeMaxHealth)
        {
            temp = GM_SnakeMaxHealth;
        }
        health = (work->target->vital = temp);
        work->hp = health;
        GM_SnakeCurrentHealth = health;

        if (health <= 0)
        {
            if (GM_CurrentItemId == 0xD && GM_RationFlag != 0)
            {
                GM_RationFlag--;
                if (GM_RationFlag == 0)
                {
                    GM_CurrentItemId = -1;
                }

                GM_SnakeCurrentHealth = work->hp = (work->target->vital = (GM_DifficultyFlag <= 0) ? 0x180 : 0x100);
                if (GM_DifficultyFlag < 0)
                {
                    GM_SnakeCurrentHealth = work->hp = (work->target->vital = GM_SnakeMaxHealth);
                }
                GM_SeSet2(0, 0x3F, 0xC);
                GM_TotalRationsUsed++;
            }
            else if (!(GM_GameStatus & 0x40000000))
            {
                GM_SnakeCurrentHealth = 0;
                GM_GameOver();
                GM_GameOverTimer = -1;
                work->field_950 = 1;
                GM_SeSet(0, 0x1A);
                GM_GameStatus |= 0x10000000;
            }
            else
            {
                GM_SnakeCurrentHealth = 1;
            }
        }
    }

    GM_MoveTarget(work->target, &work->control.mov);

    if (work->field_944 == 0)
    {
        work->target->class = 0x14;
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    }
    else
    {
        work->target->class = 1;
        if ((work->field_944 & 3) == 1)
        {
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
        }
        else
        {
            work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
        }
        work->field_944--;
    }

    if (work->field_948 != 0)
    {
        work->body.objs->flag |= DG_FLAG_INVISIBLE;
    }
    else if (GM_GameStatus & 0x40000000)
    {
        work->body.objs->flag &= ~DG_FLAG_INVISIBLE;
    }
}

void InitTarget(Work *work)
{
    TARGET *target;
    int     hp;

    target = work->target;
    hp = GM_SnakeCurrentHealth;

    GM_SetTarget(target, ( TARGET_POWER | TARGET_SEEK ), PLAYER_SIDE, &s19b_dword_800C39F8);
    GM_SetPowerTarget(target, POWER_DECREASE, -1, hp, 0, &DG_ZeroVector);
    target->map = work->root_ctrl->map->index;
}

static int GetResources(Work *work, int name)
{
    CONTROL *control;
    OBJECT  *body;
    OBJECT  *weapon;

    control = &work->control;
    if (GM_InitControl(control, name, work->root_ctrl->map->index) < 0)
    {
        return -1;
    }

    work->control.mov = work->root_ctrl->mov;
    work->control.rot = work->root_ctrl->rot;

    GM_ConfigControlInterp(control, 4);
    GM_ConfigControlHazard(control, 750, 450, 450);
    GM_ConfigControlAttribute(control, RADAR_VISIBLE);

    GM_PlayerStatus = 0;

    body = &work->body;
    weapon = &work->weapon;

    GM_InitObject(body, BODY_DATA, BODY_FLAG, MOTION_DATA);
    GM_ConfigMotionControl(body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots);

    GM_ConfigObjectLight(body, work->light);
    GM_ConfigObjectAction(body, 0, 0, 0);
    GM_ConfigMotionAdjust(body, work->adjust);

    GM_InitObject(weapon, WEAPON_DATA, WEAPON_FLAG, 0);
    GM_ConfigObjectLight(weapon, work->light);

    work->target = GM_AllocTarget();

    InitTarget(work);

    control->r_sphere = -2;

    GM_PlayerBody = body;
    GM_PlayerControl = control;

    work->hp = GM_SnakeCurrentHealth;

    Takabe_JeepSystem.snake_body = body;
    work->pos = Takabe_JeepSystem.control->mov;
    return 0;
}

static void Die(Work *work)
{
    GM_FreeTarget(work->target);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->weapon);
    GM_FreeObject(&work->body);
    GM_PlayerControl = NULL;
    GM_PlayerBody = NULL;
}

void *NewJeepSnake(CONTROL *root_ctrl, MATRIX *root_mat)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, s19b_jeep_sne_800D47F8, Die, "jeep_sne.c");

        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;

        if (GetResources(work, GV_StrCode("スネーク")) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}

extern void DG_SetPos(MATRIX *);
extern void NewBlood(MATRIX *, int);
extern void *NewJeepBlood(MATRIX *, int, DG_OBJ *);
extern SVECTOR s19b_dword_800C3A28;
extern SVECTOR s19b_dword_800C3A30;

void s19b_jlamp2_800D5054(Work *work, int model, int arg2)
{
    MATRIX  mtx;
    DG_OBJ *obj = &work->body.objs->objs[model];

    DG_SetPos(&obj->world);
    DG_MovePos(&s19b_dword_800C3A28);
    DG_RotatePos(&s19b_dword_800C3A30);
    ReadRotMatrix(&mtx);
    if (Takabe_JeepSystem.field_78 == 0)
    {
        NewBlood(&mtx, arg2);
    }
    else
    {
        NewJeepBlood(&mtx, arg2, obj);
    }
}
void s19b_jlamp2_800D5484(Work *work, int arg1);
void s19b_jlamp2_800D55E8(Work *work, int arg1);
extern void *NewPadVibration(unsigned char *, int);
extern int s19b_dword_800C3A14;
extern int s19b_dword_800C3A18;

int s19b_jlamp2_800D50F4(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        target->force = DG_ZeroVector;
        work->field_918 = (void *)s19b_jlamp2_800D5484;
        work->field_920 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        target->damage = 0;
        target->damaged = 0;
        NewPadVibration((unsigned char *)&s19b_dword_800C3A14, 1);
        NewPadVibration((unsigned char *)&s19b_dword_800C3A18, 2);
        return 1;
    }
    return 0;
}

int s19b_jlamp2_800D519C(Work *work)
{
    if (s19b_jlamp2_800D50F4(work) != 0)
    {
        work->target->class = 1;
        work->field_944 = 4;
        work->field_908 += GV_RandS(0x200);
        return 1;
    }

    if (work->field_944 != 0)
    {
        return 0;
    }

    if (work->field_92C & 8)
    {
        work->field_918 = (void *)s19b_jlamp2_800D55E8;
        work->field_920 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        NewPadVibration((unsigned char *)&s19b_dword_800C3A14, 1);
        NewPadVibration((unsigned char *)&s19b_dword_800C3A18, 2);
        work->field_908 += GV_RandS(0x100);
        return 1;
    }

    return 0;
}
extern void *NewJeepBullet(MATRIX *world, int side, int mode, int mode2);
extern void AN_FamasFlash(MATRIX *world);
extern void s19b_jblood_800C8070(MATRIX *world);
extern SVECTOR s19b_dword_800C3A40;
extern SVECTOR s19b_dword_800C3A38;

void s19b_jlamp2_800D5260(Work *work)
{
    MATRIX  mtx;
    SVECTOR svec;
    long    flag;

    RotMatrix(&s19b_dword_800C3A40, &mtx);
    MulMatrix0(&work->field_8E4, &mtx, &mtx);
    DG_SetPos(&work->field_8E4);
    RotTrans(&s19b_dword_800C3A38, (VECTOR *)mtx.t, &flag);
    NewJeepBullet(&mtx, 1, 1, 0);
    svec.vx = *(short *)&mtx.t[0];
    svec.vy = *(short *)&mtx.t[1];
    svec.vz = *(short *)&mtx.t[2];
    if (Takabe_JeepSystem.field_78 == 0)
    {
        GM_SeSet(&svec, 0x2E);
        AN_FamasFlash(&mtx);
    }
    else
    {
        GM_SeSet(&svec, 0x2E);
        s19b_jblood_800C8070(&mtx);
    }
}
extern int  s19b_jlamp2_800D519C(Work *work);
extern int  s19b_dword_800C3A00;

void s19b_jlamp2_800D5328(Work *work, int arg1)
{
    int flags = work->field_92C;

    if (s19b_jlamp2_800D519C(work) != 0)
    {
        return;
    }
    if (flags & 1)
    {
        s19b_jlamp2_800D5260(work);
    }
    if (arg1 == 0)
    {
        if (work->field_928 != 0)
        {
            SET_WEAPON_ACTION(work, 0);
            GM_ConfigObjectAction(&work->body, *(short *)&s19b_dword_800C3A00, 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
    }
    if (flags & 2)
    {
        if (work->field_928 != 2)
        {
            SET_WEAPON_ACTION(work, 2);
            GM_ConfigObjectAction(&work->body, *(short *)((char *)&s19b_dword_800C3A00 + 4), 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
    }
    else if (flags & 4)
    {
        if (work->field_928 != 3)
        {
            SET_WEAPON_ACTION(work, 3);
            GM_ConfigObjectAction(&work->body, *(short *)((char *)&s19b_dword_800C3A00 + 6), 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
    }
    else
    {
        if (work->field_928 != 0)
        {
            SET_WEAPON_ACTION(work, 0);
            GM_ConfigObjectAction(&work->body, *(short *)&s19b_dword_800C3A00, 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
    }
}
extern void s19b_jlamp2_800D5054(Work *work, int arg1, int arg2);
extern void s19b_jlamp2_800D5328(Work *work, int arg1);
extern void s19b_jlamp2_800D571C(Work *work, int arg1);
extern int  s19b_dword_800C3A00;

void s19b_jlamp2_800D5484(Work *work, int arg1)
{
    work->field_944 = 4;
    if (arg1 == 0)
    {
        work->field_940 = 1;
        if (work->field_928 != 1)
        {
            SET_WEAPON_ACTION(work, 1);
            GM_ConfigObjectAction(&work->body, *(short *)((char *)&s19b_dword_800C3A00 + 2), 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
        s19b_jlamp2_800D5054(work, 5, 0);
        Takabe_JeepSystem.field_4C |= 1;
        if (linkvarbuf[0xB] > 0)
        {
            GM_SeSet(&work->control.mov, 0x88);
        }
    }
    if (work->body.is_end != 0)
    {
        if (work->field_950 == 0)
        {
            work->field_918 = (void *)s19b_jlamp2_800D5328;
            work->field_920 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            if (work->field_928 != 0)
            {
                SET_WEAPON_ACTION(work, 0);
                GM_ConfigObjectAction(&work->body, *(short *)&s19b_dword_800C3A00, 0, 4);
                work->field_7E0 = DG_ZeroVector;
            }
            work->field_940 = 0;
            work->field_944 = 0x2D;
        }
        else
        {
            work->field_918 = (void *)s19b_jlamp2_800D571C;
            work->field_920 = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}
extern int  s19b_jlamp2_800D50F4(Work *work);
extern int  GV_RandS(int);
extern int  s19b_dword_800C3A10;

void s19b_jlamp2_800D55E8(Work *work, int arg1)
{
    if (s19b_jlamp2_800D50F4(work) != 0)
    {
        work->target->class = 1;
        work->field_944 = 4;
        work->field_908 += GV_RandS(0x200);
        return;
    }
    if (arg1 == 0)
    {
        if (work->field_928 != 8)
        {
            SET_WEAPON_ACTION(work, 8);
            GM_ConfigObjectAction(&work->body, *(short *)&s19b_dword_800C3A10, 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
        GM_SeSet(&work->control.mov, 0x88);
    }
    if (arg1 >= 0x15)
    {
        work->field_918 = (void *)s19b_jlamp2_800D5328;
        work->field_920 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        if (work->field_928 != 0)
        {
            SET_WEAPON_ACTION(work, 0);
            GM_ConfigObjectAction(&work->body, *(short *)&s19b_dword_800C3A00, 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
    }
}
extern void s19b_jlamp2_800D5820(Work *work, int arg1);
extern void Voicesys_800CE310(void);
extern void Voicesys_800CE5F8(int, int);
extern void Voicesys_800CE734(void);
extern void *NewPadVibration(unsigned char *, int);
extern int  GM_GameOverTimer;
extern int  s19b_dword_800C3A08;
extern int  s19b_dword_800C3A20;
extern int  s19b_dword_800C3A24;

void s19b_jlamp2_800D571C(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        if (work->field_928 != 4)
        {
            SET_WEAPON_ACTION(work, 4);
            GM_ConfigObjectAction(&work->body, *(short *)&s19b_dword_800C3A08, 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
        Voicesys_800CE310();
        Voicesys_800CE5F8(0xF, 1);
        Voicesys_800CE734();
    }
    if (arg1 == 0x3D)
    {
        NewPadVibration((unsigned char *)&s19b_dword_800C3A20, 1);
        NewPadVibration((unsigned char *)&s19b_dword_800C3A24, 2);
        GM_SeSetMode(&work->control.mov, 0x33, 1);
    }
    if (work->body.is_end != 0)
    {
        GM_GameOverTimer = 1;
        work->field_918 = (void *)s19b_jlamp2_800D5820;
        work->field_920 = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
extern int s19b_dword_800C3A00;
extern int s19b_dword_800C3A08;

void s19b_jlamp2_800D5820(Work *work, int arg1)
{
    if (arg1 == 0 && work->field_928 != 5)
    {
        /* the char* launder keeps the store ahead of the call; a plain
           work->field_928 = 5 sinks it into the delay slot and diverges */
        SET_WEAPON_ACTION(work, 5);
        GM_ConfigObjectAction(&work->body,
                              *(short *)((char *)&s19b_dword_800C3A08 + 2), 0, 4);
        work->field_7E0 = DG_ZeroVector;
    }
}
extern void s19b_jlamp2_800D5328(Work *work, int arg1);

void s19b_jlamp2_800D5894(Work *work)
{
    void (*fn)(Work *, int);
    int   old;

    work->target->class = 1;
    old = work->field_920;
    fn  = (void (*)(Work *, int))work->field_918;
    work->field_920 = old + 1;
    if (fn == 0)
    {
        fn = s19b_jlamp2_800D5328;
        work->field_918 = (void *)fn;
        if (work->field_928 != 0)
        {
            /* char* launder keeps the store ahead of the call (see 800D5820) */
            SET_WEAPON_ACTION(work, 0);
            GM_ConfigObjectAction(&work->body, *(short *)&s19b_dword_800C3A00, 0, 4);
            work->field_7E0 = DG_ZeroVector;
        }
    }
    fn(work, old);
    if (GM_GameStatus & STATE_PADDEMO)
    {
        work->target->class = 1;
    }
}
extern int     s19b_dword_800C3A58;
extern SVECTOR s19b_dword_800C3A48;
extern SVECTOR s19b_dword_800C3A50;
extern GM_CameraSystemWork GM_Camera;
extern void    GM_CheckShukanReverse(unsigned short *pInput);
extern void    GM_CheckShukanReverseAnalog(unsigned char *pInput);
extern MATRIX *RotMatrixZYX(SVECTOR *r, MATRIX *m);
extern MATRIX *CompMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern void    ReadRotMatrix(MATRIX *m);
extern VECTOR *Square0(VECTOR *v0, VECTOR *v1);
#ifndef MGS_PC_PORT
extern long    SquareRoot0(long a);
extern long    ratan2(long y, long x);
#endif
extern void    GM_GetHomingTarget2(MATRIX *world, int ang, int *yaw, int *pitch,
                                   int map, int max_dist, int max_ang);

void s19b_jlamp2_800D596C(Work *work)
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

    if (work->field_950 == 0)
    {
        pad = GV_PadData;
        buttons = pad->status;
        if (pad->analog == GV_PAD_ANALOG)
        {
            dx = pad->left_dx;
            dy = pad->left_dy;
            if (dx >= 0x80)
            {
                dx -= 0xC0;
                if (dx < 0)
                    dx = 0;
            }
            else
            {
                dx -= 0x40;
                if (dx > 0)
                    dx = 0;
            }
            if (dy >= 0x80)
            {
                dy -= 0xC0;
                if (dy < 0)
                    dy = 0;
            }
            else
            {
                dy -= 0x40;
                if (dy > 0)
                    dy = 0;
            }
            dx *= 2;
            dy *= 2;
        }
        if (dx == 0 && dy == 0)
        {
            if (buttons & PAD_L)
                dx = -0x80;
            if (buttons & PAD_R)
                dx = 0x7F;
            if (buttons & PAD_U)
                dy = -0x80;
            if (buttons & PAD_D)
                dy = 0x7F;
        }
        if (GM_PlayerStatus & PLAYER_WATCH)
        {
            GM_CheckShukanReverse((unsigned short *)&buttons);
            dy += 0x80;
            GM_CheckShukanReverseAnalog((unsigned char *)&dy);
            dy -= 0x80;
        }
    }
    else
    {
        buttons = 0;
        dy = 0;
    }

    fp = GM_Camera.first_person;
    if (fp == 0)
    {
        if (s19b_dword_800C3A58 > 0)
            s19b_dword_800C3A58--;
        thresh = 0x12;
    }
    else
    {
        if (s19b_dword_800C3A58 < 0xF)
            s19b_dword_800C3A58++;
        thresh = 0xD;
    }
    if (s19b_dword_800C3A58 < thresh)
        work->field_948 = 0;
    else
        work->field_948 = 1;

    if (Takabe_JeepSystem.field_4C & 0xFFFF0000)
    {
        if (Takabe_JeepSystem.field_4C & 0x10000)
        {
            work->field_8D4.vy = 0;
        }
        else if (Takabe_JeepSystem.field_4C & 0x20000)
        {
            work->field_8D4.vy = 0x800;
            work->field_908 = 0x800;
        }
        else if (Takabe_JeepSystem.field_4C & 0x40000)
        {
            tmp = work->field_8D4.vy;
            tmp = (tmp - 0x400) & 0xFFF;
            if (tmp >= 0x65 && tmp < 0x800)
            {
                buttons |= PAD_L;
                dx = -0x80;
            }
            else if (tmp >= 0x800 && tmp < 0xFA0)
            {
                buttons |= PAD_R;
                dx = 0x80;
            }
            buttons |= 0x80;
        }
    }

    rot = s19b_dword_800C3A48;
    work->field_8CC.vy = (work->field_8D4.vy + work->root_ctrl->rot.vy) & 0xFFF;
    DG_SetPos2(&rot, &work->field_8D4);
    RotMatrixZYX(&work->field_8D4, &mat);
    mat.t[0] = rot.vx;
    mat.t[1] = rot.vy;
    mat.t[2] = rot.vz;
    CompMatrix(work->root_mat, &mat, &work->field_8E4);
    GM_ActObject2(&work->weapon);
    work->weapon.objs->world = work->field_8E4;

    flag = buttons;
    if (work->field_940 != 0 && work->field_950 == 0)
    {
        flag &= ~PAD_UDLR;
        dx = 0;
        dy = 0;
        if (GM_Camera.first_person)
            flag |= 0x10;
        else
            flag &= ~0x10;
    }

    work->field_908 -= dx / 4;
    if (dx < 0)
        work->field_92C |= 2;
    else if (dx > 0)
        work->field_92C |= 4;

    work->field_8D4.vy = GV_NearExp4P(work->field_8D4.vy, work->field_908);

    if (fp == 1)
        work->field_90C = GV_NearExp4P(work->field_90C, (dy * 300) / 128);
    else
        work->field_90C = GV_NearExp4P(work->field_90C, 0);

    if (work->field_904 != 0)
        work->field_904--;

    if ((buttons & 0x80) && work->field_904 == 0)
    {
        work->field_904 = 3;
        work->field_92C |= 1;
    }

    if (flag & 0x10)
    {
        GM_Camera.first_person = 1;
        GM_PlayerStatus |= PLAYER_WATCH;
    }
    else
    {
        GM_Camera.first_person = 0;
        GM_PlayerStatus &= ~PLAYER_WATCH;
    }

    rot2 = s19b_dword_800C3A48;

    if (fp == 0)
    {
        GM_PlayerControl->rot = work->field_8CC;
        GM_SnakeCamera.rotate2.vy = work->field_8CC.vy;
    }
    else
    {
        GM_PlayerControl->rot.vy = work->field_8CC.vy;
        obj = &GM_PlayerBody->objs->objs[6];
        vec3.vx = obj->world.m[0][2];
        vec3.vy = 0;
        vec3.vz = obj->world.m[2][2];
        ang = obj->world.m[1][2];
        GM_SnakeCamera.rotate2.vx = work->field_90C - ratan2(ang, GV_VecLen3(&vec3));
        GM_SnakeCamera.rotate2.vy = work->field_8CC.vy;
    }

    vec2 = GM_PlayerControl->rot;
    vec2.vy -= work->root_ctrl->rot.vy;
    DG_SetPos2(&DG_ZeroVector, &vec2);
    GV_AddVec3(&s19b_dword_800C3A50, &work->field_7E0, &vec1);
    DG_RotVector(&vec1, &vec1, 1);
    GV_AddVec3(&vec1, &rot2, &vec1);
    DG_SetPos2(&vec1, &vec2);
    ReadRotMatrix(&rmat);
    CompMatrix(work->root_mat, &rmat, (MATRIX *)GM_PlayerBody->objs);

    GM_PlayerControl->mov.vx = work->body.objs->world.t[0];
    GM_PlayerControl->mov.vy = work->body.objs->world.t[1];
    GM_PlayerControl->mov.vz = work->body.objs->world.t[2];

    GM_GetHomingTarget2(&work->weapon.objs->world, work->field_8CC.vy,
                        &yaw, &pitch, GM_CurrentMap, 0x1770, 0x80);

    objs = GM_PlayerBody->objs;
    vec4.vx = objs->world.m[0][2];
    vec4.vy = 0;
    vec4.vz = objs->world.m[2][2];
    Square0(&vec4, &vec4);
    dir = -ratan2(objs->world.m[1][2], SquareRoot0(vec4.vx + vec4.vz));

    if (yaw == -1)
    {
        work->field_8D4.vx = GV_NearExp4(work->field_8D4.vx, 0);
        Takabe_JeepSystem.field_5C = 0;
    }
    else
    {
        work->field_8D4.vx = GV_NearExp4(work->field_8D4.vx, pitch - dir);
        Takabe_JeepSystem.field_5C = 1;
    }

    if (Takabe_JeepSystem.field_4C & 2)
    {
        work->field_92C |= 8;
    }
}

void s19b_jlamp2_800D613C(void *work)
{
    s19b_jlamp2_800D596C(work);
    Takabe_JeepSystem.field_4C &= 0xFFFF0000;
    s19b_jlamp2_800D5894(work);
}

