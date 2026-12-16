/* s19a_800DC028.c  —  tail of "pkjp_mrl.c" + "pk_gate.c" (parking-lot gate)
 *
 * The stub merges two retail sources that are adjacent in .text:
 *
 *   "pkjp_mrl.c" (jeep work, control 0x028 / body 0x0A4)
 *     0x800DC028  s19a_800DC028   state dispatcher (frame counter + handler)
 *     0x800DC0A0  s19a_800DC0A0   flag-mask wrapper, called by the jeep act
 *     0x800DC0D4  s19a_800DC0D4   spawn an ANIMATION (rand anim speed 0..2)
 *
 *   "pk_gate.c" (gate work: actor 0x000, map 0x020, body 0x024, target 0x108,
 *                hzd 0x10C, HZD_SEG 0x110, 0x120, 0x124; sizeof 0x128)
 *     0x800DC18C  Act
 *     0x800DC2A0  Die
 *     0x800DC2E4  InitTarget
 *     0x800DC364  GetResources
 *     0x800DC414  NewParkingGate
 */

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "anime/animconv/anime.h"
#include "strcode.h"
#include "takabe/thing.h"

extern void       Takabe_FreeObjs(DG_OBJS *objs);
extern DG_OBJS   *Takabe_ReshadeModel(DG_OBJS *objs, LIT *lit);
extern void       s15c_dyncon_800D3EBC(OBJECT *obj, int id, int flag);

/* anime script, same bytes as s19b_dword_800DDB60 (s19b janime2.c) */
const char s19a_dword_800E03AC[] = {
    0x00, 0x07, 0x01, 0x00, 0x05, 0x09, 0x01, 0xf4,
    0x02, 0x00, 0x01, 0x0f
};

ANIMATION s19a_dword_800C3910 = {PCX_M60_FLASH, 2, 2, 3, 1, 300, 1, 800, 800, 128, NULL, (char *)s19a_dword_800E03AC};

SVECTOR s19a_dword_800C392C = {2500, 2000, 500};
SVECTOR s19a_dword_800C3934 = {-500, 2000, -5000};
SVECTOR s19a_dword_800C393C = {-3500, 0, -5000};
SVECTOR s19a_dword_800C3944 = {1500, 4000, -5000};
extern int        s19a_dword_800E0E20;

/* ------------------------------------------------------------------ */
/* pkjp_mrl.c                                                          */
/* ------------------------------------------------------------------ */

typedef struct _JeepWork
{
    GV_ACT   actor;                                     /* 0x000 */
    CONTROL *root_ctrl;                                 /* 0x020 */
    MATRIX  *root_mat;                                  /* 0x024 */
    CONTROL  control;                                   /* 0x028 */
    OBJECT   body;                                      /* 0x0A4 */
    char     pad_188[0x750 - 0x0A4 - sizeof(OBJECT)];
    SVECTOR  field_750;                                 /* 0x750 */
    char     pad_758[0x7A0 - 0x758];
    MATRIX   field_7A0;                                 /* 0x7A0 */
    char     pad_7C0[0x7E0 - 0x7C0];
    int      field_7E0;                                 /* 0x7E0 */
    int      field_7E4;                                 /* 0x7E4 */
    TARGET  *target;                                    /* 0x7E8 */
    void   (*field_7EC)(struct _JeepWork *, int);       /* 0x7EC */
    char     pad_7F0[0x7F4 - 0x7F0];
    int      field_7F4;                                 /* 0x7F4 frame counter */
    char     pad_7F8[0x7FC - 0x7F8];
    int      field_7FC;                                 /* 0x7FC action id */
    int      field_800;                                 /* 0x800 flags */
} JeepWork;

extern void s19a_800DBA54(void *work, int mode);

void s19a_800DC028(JeepWork *work)
{
    void (*handler)(JeepWork *, int);
    int    frame;
    int    action;

    frame = work->field_7F4;
    handler = work->field_7EC;
    work->field_7F4 = frame + 1;

    if (handler == NULL)
    {
        handler = (void (*)(JeepWork *, int))s19a_800DBA54;
        action = 14;

        work->field_7EC = handler;
        /* retail stores the action before the call; the materialisation of
         * the constant in $a1 is what feeds $v0 here. */
        work->field_7FC = action;
        GM_ConfigObjectAction(&work->body, action, 0, 0);
    }

    handler(work, frame);
}

void s19a_800DC0A0(JeepWork *work)
{
    int mask;

    mask = s19a_dword_800E0E20;
    work->field_800 = mask;
    s19a_dword_800E0E20 = mask & 0xFFFF0000;

    s19a_800DC028(work);
}

void s19a_800DC0D4(MATRIX *world)
{
    PRESCRIPT pre;
    int       n;

    pre.pos.vx = world->t[0];
    pre.pos.vy = world->t[1];
    pre.pos.vz = world->t[2];
    pre.speed = DG_ZeroVector;
    pre.scr_num = 0;
    pre.s_anim = 0;

    n = GV_RandU(16);
    if (n >= 5)
    {
        pre.s_anim = 2;
    }
    else if (n > 0)
    {
        pre.s_anim = 1;
    }
    else
    {
        pre.s_anim = 0;
    }

    s19a_dword_800C3910.pre_script = &pre;
    NewAnime(NULL, 0, &s19a_dword_800C3910);
}

/* ------------------------------------------------------------------ */
/* pk_gate.c                                                           */
/* ------------------------------------------------------------------ */

typedef struct _GateWork
{
    GV_ACT   actor;                                     /* 0x000 */
    int      map;                                       /* 0x020 */
    OBJECT   body;                                      /* 0x024 */
    TARGET  *target;                                    /* 0x108 */
    HZD_HDL *hzd;                                       /* 0x10C */
    HZD_SEG  seg;                                       /* 0x110 */
    int      field_120;                                 /* 0x120 */
    int      field_124;                                 /* 0x124 */
} GateWork;

static void Act(GateWork *work)
{
    OBJECT *body;
    TARGET *target;
    int     map;

    map = work->map;
    GM_CurrentMap = map;

    if (work->field_124 == 0)
    {
        Takabe_ReshadeModel(work->body.objs, GM_GetMap(map)->lit);
        work->field_124 = 1;
    }

    target = work->target;
    if (target->damaged & TARGET_POWER)
    {
        target->damaged &= ~TARGET_POWER;

        if (target->a_mode == 2)
        {
            if (work->field_120 == 0)
            {
                work->field_120 = 1;
                body = &work->body;
                Takabe_FreeObjs(body->objs);
                s15c_dyncon_800D3EBC(body, GV_StrCode("19a_o1b"), 0x57);
                Takabe_ReshadeModel(body->objs, GM_GetMap(GM_CurrentMap)->lit);
                work->target->side = 3;
                work->seg.p1.x = 500;
            }
        }
    }

    DG_SetPos(&DG_ZeroMatrix);
    GM_ActObject2(&work->body);
}

static void Die(GateWork *work)
{
    HZD_DequeueDynamicSegment(work->hzd, &work->seg);
    Takabe_FreeObjs(work->body.objs);
    GM_FreeTarget(work->target);
}

static void InitTarget(GateWork *work)
{
    TARGET *target;

    target = GM_AllocTarget();
    work->target = target;

    GM_SetTarget(target, 0x14, 2, &s19a_dword_800C392C);
    GM_SetPowerTarget(target, 1, -1, 3, 0, &DG_ZeroVector);
    GM_MoveTarget(target, &s19a_dword_800C3934);
}

static int GetResources(GateWork *work, int name, int where)
{
    OBJECT *body;

    GM_CurrentMap = where;
    work->map = where;

    body = &work->body;
    s15c_dyncon_800D3EBC(body, GV_StrCode("19a_o1a"), 0x57);
    THING_Hzd_800C45C4(&work->seg, NULL, &s19a_dword_800C393C, &s19a_dword_800C3944);

    work->hzd = GM_GetMap(where)->hzd;
    HZD_QueueDynamicSegment2(work->hzd, &work->seg, 0x200);

    InitTarget(work);

    work->field_124 = 0;
    work->field_120 = 0;
    return 0;
}

void *NewParkingGate(int name, int where)
{
    GateWork *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(GateWork));
    if (work != NULL)
    {
        GV_SetNamedActor(work, Act, Die, "pk_gate.c");

        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}
