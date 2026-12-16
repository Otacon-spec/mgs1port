#include "linkvar.h"
#include "game/game.h"
#include "game/camera.h"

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
} Work;

#define EXEC_LEVEL  GV_ACTOR_AFTER

#define MOTION_DATA GV_StrCode("sne_19b")
#define BODY_DATA   GV_StrCode("snake")

#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_SHADE | DG_FLAG_GBOUND )

/* .data of this object and of its 0x800DA798..0x800DAE40 neighbours */
VECTOR  s19a_dword_800C3894 = { 2048, 2048, 2048 };   /* body scale */
int     s19a_dword_800C38A4 = -1;                     /* last hzd address */
SVECTOR s19a_dword_800C38A8 = { 150, 750, 150 };      /* target size */
short   s19a_dword_800C38B0[] = { 0, 1, 2, 3, 4, 5, 6 };   /* motions */
u_char  s19a_dword_800C38C0[] = { 0x7F, 0x04, 0x00, 0x00 };
u_char  s19a_dword_800C38C4[] = { 0xE1, 0x01, 0xFF, 0x02, 0x00, 0x00, 0x00, 0x00 };
u_char  s19a_dword_800C38CC[] = { 0x7F, 0x01, 0x00, 0x00 };
u_char  s19a_dword_800C38D0[] = { 0x9B, 0x03, 0x00, 0x00 };
SVECTOR s19a_dword_800C38D4 = { 0, 0, 100 };
SVECTOR s19a_dword_800C38DC = { -1024, 0, 0 };
SVECTOR s19a_dword_800C38E4 = { 0, 286, 574 };
SVECTOR s19a_dword_800C38EC = { 3072, 0, 0 };
SVECTOR s19a_dword_800C38F4 = { 0, 1435, -925 };      /* pivot */
SVECTOR s19a_dword_800C38FC = { 180, -932, -340 };    /* offset */
int     s19a_dword_800C3904 = 0;                      /* reflex counter */

extern GM_SnakeCameraWork GM_SnakeCamera;

extern void s07b_800D0F94(void *work);
extern void DG_SetPos(MATRIX *);
extern void NewBlood(MATRIX *, int);

void s19a_800DA004(Work *work)
{
    int      health;
    int      temp;
    SVECTOR  sp10;
    SVECTOR  sp18;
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
    ScaleMatrix((MATRIX *)work->body.objs, &s19a_dword_800C3894);
    DG_GetLightMatrix(&work->control.mov, work->light);
    s07b_800D0F94(work);

    GM_PlayerPosition = work->control.mov;

    sp18 = work->control.mov;
    sp18.vy = 0;
    GM_PlayerAddress = s19a_dword_800C38A4 = HZD_GetAddress(work->control.map->hzd, &sp18, s19a_dword_800C38A4);

    GM_SnakeCamera.position.vx = work->body.objs->objs[6].world.t[0];
    GM_SnakeCamera.position.vy = work->body.objs->objs[6].world.t[1];
    GM_SnakeCamera.position.vz = work->body.objs->objs[6].world.t[2];

    if (GM_GameOverTimer == 0)
    {
        if (GM_PlayerStatus & 0x00800000)
        {
            work->target->vital = work->hp;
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
            else
            {
                GM_SnakeCurrentHealth = 0;
                GM_GameOver();
                GM_GameOverTimer = -1;
                work->field_950 = 1;
                GM_SeSet(0, 0x1A);
                work->control.skip_flag |= 2;
                GM_GameStatus |= 0x10000000;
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
        if (work->field_944 & 2)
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
}

void s19a_800DA3EC(Work *work)
{
    TARGET *target;
    int     hp;

    target = work->target;
    hp = GM_SnakeCurrentHealth;

    GM_SetTarget(target, ( TARGET_POWER | TARGET_SEEK ), PLAYER_SIDE, &s19a_dword_800C38A8);
    GM_SetPowerTarget(target, POWER_DECREASE, -1, hp, 0, &DG_ZeroVector);
    target->map = work->root_ctrl->map->index;
}

int s19a_800DA480(Work *work, int name)
{
    CONTROL *control;
    OBJECT  *body;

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
    GM_ConfigControlTrapCheck(control);

    GM_PlayerStatus = 0;

    body = &work->body;

    GM_InitObject(body, BODY_DATA, BODY_FLAG, MOTION_DATA);
    GM_ConfigMotionControl(body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, control, work->rots);

    GM_ConfigObjectLight(body, work->light);
    GM_ConfigObjectAction(body, 0, 0, 0);

    work->target = GM_AllocTarget();

    s19a_800DA3EC(work);

    control->r_sphere = -2;

    GM_PlayerBody = body;
    GM_PlayerControl = control;

    work->hp = GM_SnakeCurrentHealth;
    return 0;
}

void s19a_800DA638(Work *work)
{
    GM_FreeTarget(work->target);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_PlayerControl = NULL;
    GM_PlayerBody = NULL;
}

void *s19a_800DA684(CONTROL *root_ctrl, MATRIX *root_mat)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, s19a_800DA004, s19a_800DA638, "pkjp_sne.c");

        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;

        if (s19a_800DA480(work, GV_StrCode("スネーク")) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}

void s19a_800DA728(Work *work, int model, int arg2)
{
    MATRIX mtx;

    DG_SetPos(&work->body.objs->objs[model].world);
    DG_MovePos(&s19a_dword_800C38D4);
    DG_RotatePos(&s19a_dword_800C38DC);
    ReadRotMatrix(&mtx);
    NewBlood(&mtx, arg2);
}
