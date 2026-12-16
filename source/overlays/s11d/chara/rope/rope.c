#include "common.h"
#include "linkvar.h"
#include "game/camera.h"
#include "game/control.h"
#include "game/game.h"
#include "game/target.h"
#include "game/vibrate.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "okajima/blood.h"
#include "chara/snake/shadow.h"

typedef struct _Work
{
    GV_ACT      actor;
    CONTROL     control;
    OBJECT         object;
    MOTION_CONTROL m_ctrl;         /* 0x180 */
    MOTION_SEGMENT m_segs1[17];    /* 0x1D0 */
    MOTION_SEGMENT m_segs2[17];    /* 0x434 */
    SVECTOR        rots[16];       /* 0x698 */
    char           pad2b[0x79C - 0x698 - 16 * sizeof(SVECTOR)];
    MATRIX         field_79C;
    char        pad2b2[0x7DC - 0x79C - sizeof(MATRIX)];
    DG_PRIM    *field_7DC;
    SVECTOR     field_7E0[4];
    void       *field_800;
    TARGET     *target;
    SVECTOR     field_808;
    DG_PRIM    *field_810;
    SVECTOR     field_814[64];
    DG_PRIM    *field_A14;
    SVECTOR     field_A18[128];      /* 0xA18 */
    int         field_E18[32];       /* 0xE18 */
    int         field_E98;
    int         field_E9C;
    int         field_EA0;
    short      *field_EA4;
    GV_PAD     *pad;
    int         field_EAC;
    int         field_EB0;
    int         field_EB4;
    int         field_EB8;
    short       field_EBC;
    short       field_EBE;
    short       field_EC0;
    short       field_EC2;
    short       field_EC4;
    char        pad3c[0xEC8 - 0xEC4 - sizeof(short)];
    int         field_EC8;
    int         field_ECC;
    int         field_ED0;
    int         field_ED4;
    int         field_ED8;
    int         field_EDC;
    int         field_EE0;
    int         field_EE4;
    int         field_EE8;
    int         field_EEC;
    int         field_EF0;
    int         field_EF4;
    int         field_EF8;
    int         field_EFC;
    int         field_F00;
    int         field_F04;
    int         field_F08;
    int         field_F0C;
    int         field_F10;
    int         field_F14;
    int         field_F18;
    int         field_F1C;
    int         field_F20;
    int         field_F24;
    int         field_F28;
    int         field_F2C;
    int         field_F30;
    int         field_F34;
    int         field_F38;
    int         field_F3C;
    int         field_F40;
    short       field_F44;
    short       field_F46;
    int         field_F48;
    int         field_F4C;
    SVECTOR     field_F50;
    SVECTOR     field_F58;
    char        pad3d01[0xF60 - 0xF58 - sizeof(SVECTOR)];
    int         field_F60;
    int         field_F64;
    int         field_F68;
    char        pad3d1[0xF6C - 0xF68 - sizeof(int)];
    int         field_F6C;
    int         field_F70;
    int         field_F74;
    int         field_F78;
    int         field_F7C;
    char        pad5[0xF84 - 0xF7C - sizeof(int)];
    short       field_F84;
    short       field_F86;
    short       field_F88;
    char        pad6a0[0xF8C - 0xF88 - sizeof(short)];
    short       field_F8C;
    short       field_F8E;
    char        pad6a1[0xF94 - 0xF8E - sizeof(short)];
    short       field_F94;
    short       field_F96;
    short       field_F98;
    char        pad6a3[0xF9C - 0xF98 - sizeof(short)];
    int         field_F9C;
    int         field_FA0;
    int         field_FA4[16];
    SVECTOR     field_FE4[16];
    char        pad6a4[0x1074 - 0xFE4 - sizeof(SVECTOR) * 16];
    short       field_1074;
    u_short     field_1076;
    int         field_1078;
    int         field_107C[3];
    int         field_1088[4];
} Work;

#define EXEC_LEVEL  GV_ACTOR_USER
#define TARGET_FLAG ( TARGET_AVAIL | TARGET_POWER | TARGET_SEEK )

extern CONTROL *GM_WhereList[96];
extern int GM_N_WhereList;

extern GM_CameraSystemWork GM_Camera;
extern GM_SnakeCameraWork GM_SnakeCamera;

static u_char s11d_dword_800C32B4[] = { 0x7F, 0x01, 0x00, 0x00 };
static u_char s11d_dword_800C32B8[] = { 0xD2, 0x02, 0x00, 0x00 };
static SVECTOR s11d_dword_800C32BC = { 0, 0, 100 };
static SVECTOR s11d_dword_800C32C4 = { -1024, 0, 0 };
static SVECTOR target_size = { 300, 900, 300 };

extern int   s11d_dword_800D1F78;
extern short s11d_word_800D1F7C;
extern short s11d_word_800D1F7E;
extern short s11d_word_800D1F80;
extern short s11d_word_800D1F82;
extern int   s11d_dword_800D1F84;
extern int s11d_dword_800C328C;
extern int s11d_dword_800C3290;
extern int s11d_dword_800C329C;
extern int s11d_dword_800C32A4;

extern const char s11d_aTosi_800D1D5C[]; // "to_s11i"

extern void TortureInfoKill(void);
extern void s03b_boxall_800C9328(void);
extern int  s03b_boxall_800C93AC(int arg0);
extern void s03b_boxall_800C93F0(int arg0, int arg1);
extern void s03b_boxall_800C9404(void);
extern void OpenCinemaScreen(int type, int time);
extern void CloseCinemaScreen(void);

extern void s11d_rope_800C3E50(CONTROL *control, OBJECT *object, int height);
extern void s11d_rope_800C44A4(Work *work);
extern void s11d_rope_800C44F0(Work *work);
extern void s11d_rope_800C4574(Work *work);
extern void s11d_rope_800C45F8(Work *work);
extern void s11d_rope_800C4648(Work *work);
extern void s11d_rope_800C481C(Work *work);
extern void s11d_rope_800C48EC(Work *work);
extern void s11d_rope_800C4B78(Work *work);
extern void s11d_rope_800C4ECC(Work *work);
extern void s11d_rope_800C502C(Work *work);
extern void s11d_rope_800C5348(Work *work);
extern void s11d_rope_800C5584(Work *work, int *arg1, int arg2);
extern void s11d_rope_800C6264(Work *work);
extern void s11d_rope_800C62E0(Work *work);
extern void s11d_rope_800C5410(void);
extern void s11d_rope_800C5B10(Work *work);
extern void s11d_rope_800C5E74(Work *work);
extern void s11d_rope_800C6478(Work *work);
extern void s11d_rope_800C650C(void);
extern void s11d_rope_800C6544(Work *work, int arg1);
extern void s11d_rope_800C6834(Work *work, int arg1);
extern void s11d_rope_800C697C(Work *work, int arg1);
extern void s11d_rope_800C6B18(Work *work, int arg1);
extern void s11d_rope_800C6CD4(Work *work, int arg1);
extern void s11d_rope_800C6F28(Work *work, int arg1);
extern void s11d_rope_800C7138(Work *work, int arg1);
extern void s11d_rope_800C7320(Work *work, int arg1);
extern void s11d_rope_800C7530(Work *work, int arg1);
extern void s11d_rope_800C766C(Work *work, int arg1);
extern void s11d_rope_800C61D8(Work *work, int index);
extern void s11d_rope_800C7A4C(Work *work, int arg1);
extern void s11d_rope_800C7B2C(Work *work, int arg1);
extern void s11d_rope_800C7EC4(Work *work, int arg1);
extern void s11d_rope_800C7F8C(Work *work, int arg1);
extern void s11d_rope_800C8200(Work *work, int arg1);
extern void s11d_rope_800C8364(Work *work);
extern int  s11d_rope_800C882C(Work *work);
extern void s11d_rope_800C868C(Work *work);
extern int  s11d_rope_800C91AC(Work *work, int arg1, int arg2);

extern GM_SnakeCameraWork GM_SnakeCamera;
extern void               AN_DamageSmoke1(SVECTOR *world);
extern int                s11d_dword_800C3260;
extern int                s11d_dword_800C3264;
extern int                s11d_dword_800C326C;
extern int                s11d_dword_800C3270;
extern int                s11d_dword_800C327C;
extern int                s11d_dword_800C3280;
extern int                s11d_dword_800C32B0;

int s11d_rope_800C3D50(CONTROL *control, int arg1)
{
    if (arg1 == 0)
    {
        return 0;
    }

    HZD_GetNearHazard(control->segs);
    HZD_GetNearVector(control->vecs);

    if (control->vecs[0].vx != 0)
    {
        arg1--;
        if (arg1 == 1)
        {
            control->vecs[0] = control->vecs[1];
            control->segs[0] = control->segs[1];
            if (control->vecs[0].vx != 0)
            {
                arg1 = 0;
            }
        }
    }
    return arg1;
}

void s11d_rope_800C3DF0(CONTROL *control, HZD_HDL *hzd)
{
    if (!(control->skip_flag & CTRL_SKIP_TRAP))
    {
        control->evt.mov = control->mov;
        control->evt.mov.pad = control->rot.vy;
        HZD_EnterTrap(hzd, &control->evt);
    }
}

void s11d_rope_800C3E50(CONTROL *control, OBJECT *object, int height)
{
    HZD_HDL *hzd;
    SVECTOR sv;
    int vy;
    int i;
    int ret;
    int flags;
    int time;

    hzd = control->map->hzd;
    GM_CurrentMap = control->map->index;
    s11d_rope_800C3DF0(control, hzd);

    control->mov.vx += control->step.vx;
    control->mov.vz += control->step.vz;
    control->n_touches = 0;

    if (control->r_sphere > 0)
    {
        SVECTOR react, vec1, vec2, vec3;

        do
        {
            vec1 = control->mov;
            vec3 = vec1;
            vec2 = vec3;
            vec2.vy += 0x1F0;
            vec3.vy -= 0x1F0;
            s11d_dword_800D1F78 = 0;
        } while (0);
        if (control->n_touches == 0)
        {
            i = s11d_rope_800C3D50(control, HZD_NearHazardCheck(hzd, &vec3, 0x1F4, 0xC, control->seg_flag));
            if (i == 0)
            {
                i = s11d_rope_800C3D50(control, HZD_NearHazardCheck(hzd, &vec1, 0x1F4, 0xC, control->seg_flag));
            }
            else
            {
                s11d_dword_800D1F78 = 1;
            }
            if (i == 0)
            {
                i = s11d_rope_800C3D50(control, HZD_NearHazardCheck(hzd, &vec2, 0x1F4, 0xC, control->seg_flag));
            }
            if (i > 0)
            {
                control->n_touches = i;
                HZD_HazardReaction(control->vecs, i, control->r_sphere, &react);
                control->mov.vx += react.vx;
                if (react.vz > 0)
                {
                    control->mov.vz += react.vz;
                }
            }
        }
        if (control->mov.vx < s11d_word_800D1F82)
        {
            control->mov.vx = s11d_word_800D1F82;
        }
        else if (s11d_word_800D1F80 < control->mov.vx)
        {
            control->mov.vx = s11d_word_800D1F80;
        }
    }

    time = control->interp;
    if (time == 0)
    {
        GV_NearExp4PV(&control->rot.vx, &control->turn.vx, 3);
    }
    else
    {
        GV_NearTimePV(&control->rot.vx, &control->turn.vx, time, 3);
        control->interp = time - 1;
    }

    if (control->r_sphere >= -1)
    {
        int levels[2];
        int iVar11;

        flags = 0;
        control->grounded = 0;
        vy = control->mov.vy + control->step.vy;
        height = control->height;
        ret = HZD_LevelHazardCheck(hzd, &control->mov, 3);
        HZD_GetLevelHeight(levels);
        if (!(ret & 1))
        {
            levels[0] = s11d_word_800D1F7E;
        }
        if (!(ret & 2))
        {
            levels[1] = s11d_word_800D1F7C;
        }
        iVar11 = height;
        if (ret & 1)
        {
            iVar11 += levels[0];
        }
        if (vy < iVar11)
        {
            vy = iVar11;
            flags |= 1;
            control->grounded |= flags;
        }
        if (ret & 2)
        {
            iVar11 = levels[1] - height * 3 / 4;
            if (vy > iVar11)
            {
                vy = iVar11;
                flags |= 2;
                control->grounded |= 2;
            }
        }
        control->levels[0] = levels[0];
        control->levels[1] = levels[1];
        if (s11d_word_800D1F7C < vy)
        {
            vy = s11d_word_800D1F7C;
            flags |= 2;
            control->grounded |= 2;
        }
        else if (vy < s11d_word_800D1F7E)
        {
            vy = s11d_word_800D1F7E;
        }
        control->mov.vy = vy;
        if (flags == 3)
        {
            control->mov.vx -= control->step.vx;
        }
    }
    else
    {
        control->mov.vy += control->step.vy;
    }

    sv = control->rot;
    sv.vy = 0x800;
    DG_SetPos2(&control->mov, &sv);
}

void s11d_rope_800C4274(Work *work)
{
    DG_SetPos2(&work->control.mov, &work->control.rot);
    if (work->field_F70 & 0x80)
    {
        SVECTOR vec;
        vec.vz = 0;
        vec.vx = 0;
        vec.vy = work->control.turn.vy;
        GV_NearExp4PV(&work->field_F58, &vec, 3);
        DG_SetPos2(&work->control.mov, &work->field_F58);
    }
}

void s11d_rope_800C42F4(DG_OBJS *objs, VECTOR *out)
{
    MATRIX   mat;
    MATRIX   rot;
    SVECTOR *rots;
    DG_OBJ  *obj;
    DG_MDL  *mdl;
    int      i;

    mat = objs->world;
    rots = objs->rots;
    obj = objs->objs;

    for (i = 0; i < 5; i++)
    {
        mdl = obj->model;
        RotMatrixZYX(rots, &rot);
        rot.t[0] = mdl->pos.vx;
        rot.t[1] = mdl->pos.vy;
        rot.t[2] = mdl->pos.vz;
        CompMatrix(&mat, &rot, &mat);
        obj++;
        rots++;
    }

    out->vx = mat.t[0];
    out->vy = mat.t[1];
    out->vz = mat.t[2];
}

void s11d_rope_800C4404(Work *work)
{
    int target_y;
    int delta;
    int field_98_val;

    if (work->field_F60 < 0)
    {
        return;
    }
    if (work->field_EAC == (int)s11d_rope_800C7138)
    {
        return;
    }

    field_98_val = work->control.levels[0];

    if (work->target->size.vy == 200)
    {
        target_y = work->control.mov.vy - 250;
    }
    else
    {
        target_y = work->control.mov.vy - 950;
    }

    delta = target_y - field_98_val;

    if (delta > 0 && delta < 500)
    {
        work->control.mov.vy -= delta;
        return;
    }
    if (delta >= 0)
    {
        return;
    }
    if (delta < -499)
    {
        return;
    }
    work->control.mov.vy += delta;
}

void s11d_rope_800C44A4(Work *work)
{
    int flag = work->field_F74 & ~2;

    work->field_F74 = flag;
    if (work->field_F70 & 0x2000)
    {
        return;
    }
    if (work->field_EA4[2] > work->field_F88)
    {
        work->field_F74 = flag | 2;
    }
}

void s11d_rope_800C44F0(Work *work)
{
    if (work->field_F78 != 0)
    {
        if (work->field_F78 > 0)
        {
            if (GM_Camera.first_person == 0 && --work->field_F78 == 0)
            {
                DG_VisibleObjs(work->object.objs);
            }
        }
        else
        {
            if (GM_Camera.first_person != 0 && ++work->field_F78 == 0)
            {
                DG_InvisibleObjs(work->object.objs);
            }
        }
    }
}

void s11d_rope_800C4574(Work *work)
{
    GV_PAD *pad;
    u_char *analog;
    int     i;

    work->field_F74 &= ~0x8000;

    pad = work->pad;
    if (pad->analog == 0)
    {
        return;
    }

    if (!(pad->status & PAD_UDLR))
    {
        return;
    }

    analog = &pad->right_dx;
    for (i = 0; i < 4; i++)
    {
        if ((u_char)(*analog - 64) > 128)
        {
            work->field_F74 |= 0x8000;
            break;
        }
        analog++;
    }
}

void s11d_rope_800C45F8(Work *work)
{
    int diff;

    diff = 3000 - work->control.mov.vy;
    if (diff < 0)
    {
        work->field_A14->prim_count = 32;
    }
    else
    {
        diff /= 500;
        work->field_A14->prim_count = 32 - diff;
    }
}

void s11d_rope_800C4648(Work *work)
{
    int     index;
    int     next;
    SVECTOR rot;
    SVECTOR diff;

    if (work->field_EAC == (int)s11d_rope_800C6544)
    {
        return;
    }
    if (work->field_F70 & 0x1000)
    {
        return;
    }

    next = -1;
    index = work->field_FA0;
    if (index != work->field_F9C - 1)
    {
        next = index + 1;
    }

    if (work->field_FA4[index] < work->control.mov.vy)
    {
        if (index > 0)
        {
            index--;
        }
    }
    else if (next != -1 &&
             work->control.mov.vy < work->field_FA4[index + 1])
    {
        index++;
    }

    work->field_FA0 = index;
    rot = GM_SnakeCamera.rotate;
    rot.vz = GM_SnakeCamera.track;
    GV_SubVec3(&work->field_FE4[index], &rot, &diff);

    if (abs(diff.vz) >= 0x41)
    {
        diff.vz = diff.vz > 0 ? 0x40 : -0x40;
    }

    GM_SnakeCamera.track += diff.vz;
    GM_CameraSetTrack(GM_SnakeCamera.track);

    diff.vz = 0;
    if (abs(diff.vx) >= 9)
    {
        diff.vx = diff.vx > 0 ? 8 : -8;
    }

    if (abs(diff.vy) >= 9)
    {
        diff.vy = diff.vy > 0 ? 8 : -8;
    }

    GV_AddVec3(&GM_SnakeCamera.rotate, &diff, &GM_SnakeCamera.rotate);
    GM_CameraSetRotation(&GM_SnakeCamera.rotate);
}

void s11d_rope_800C481C(Work *work)
{
    GM_SnakeCamera.rotate.vy = work->field_EDC / 48 + 2048;
    GM_CameraSetRotation(&GM_SnakeCamera.rotate);
}

void s11d_rope_800C486C(Work *work)
{
    TARGET *target = work->target;
    work->field_F7C = 32;
    work->field_F70 |= 0x8000;
    target->class &= ~(TARGET_POWER | TARGET_SEEK);

}

void s11d_rope_800C4898(Work *work, int arg1)
{
    TARGET *target = work->target;
    work->field_F7C = arg1;
    work->field_F70 |= 0x8000;
    target->class &= ~(TARGET_POWER | TARGET_SEEK);
}

void s11d_rope_800C48C0(Work *work)
{
    TARGET *target = work->target;
    work->field_F70 &= ~0x8000;
    target->class |= (TARGET_POWER | TARGET_SEEK);
}

void s11d_rope_800C48EC(Work *work)
{
    TARGET *target;
    int     flags;
    int     new_var;
    int     countdown;
    unsigned short damaged;

    flags = work->field_F70;
    if (flags & 0x2100)
    {
        return;
    }

    target = work->target;
    damaged = target->damaged;

    if (flags & 0x8000)
    {
        new_var = work->field_F7C;
        countdown = new_var;
        if (countdown > 0)
        {
            countdown--;
            work->field_F7C = countdown;

            if (countdown > 0)
            {
                if (!(work->field_F70 & 0x1000))
                {
                    if (countdown & 3)
                    {
                        work->object.objs->flag &= ~0x80;
                    }
                    else
                    {
                        work->object.objs->flag |= 0x80;
                    }
                }
                else
                {
                    GM_SnakeCamera.position.vy += GV_RandU(16) * work->field_F7C;
                }
                return;
            }

            if (!(work->field_F70 & 0x1000))
            {
                work->object.objs->flag &= ~0x80;
            }
            s11d_rope_800C48C0(work);
        }
    }

    if (!(damaged & 4))
    {
        return;
    }

    if (target->a_mode == 2)
    {
        AN_DamageSmoke1((SVECTOR *)&work->control);
        NewPadVibration((unsigned char *)&s11d_dword_800C3260, 1);
        NewPadVibration((unsigned char *)&s11d_dword_800C3264, 2);
        work->field_F44 = 0;
    }
    else
    {
        NewPadVibration((unsigned char *)&s11d_dword_800C326C, 1);
        NewPadVibration((unsigned char *)&s11d_dword_800C3270, 2);
        s11d_rope_800C61D8(work, GV_RandU(16));
        work->field_F44 = 0;
    }

    target->damage = 0;
    target->faint = 0;
    target->damaged &= ~4;
    target->force = DG_ZeroVector;

    if (target->vital <= 0)
    {
        work->field_EAC = (int)s11d_rope_800C7F8C;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        GM_GameStatus |= 0x2000;
        return;
    }

    if (work->field_F70 & 0x1000)
    {
        s11d_rope_800C486C(work);
        GM_SeSet(&work->control.mov, 0x19);
        return;
    }

    if (work->field_F74 & 0x2000)
    {
        work->field_EAC = (int)s11d_rope_800C7A4C;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else
    {
        work->field_EAC = (int)s11d_rope_800C7B2C;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }

    work->target->size.vy = 0x384;
}
void s11d_rope_800C4B78(Work *work)
{
    int     *cluster1;
    int     *cluster2;
    CONTROL *control;
    int      height;
    int      flags;
    int      ydiff;
    int      xdiff;
    int      zdiff;
    int      rot;

    work->field_F74 &= 0xFFEF8FFF;
    control = &work->control;

    if (work->field_F60 < 0)
    {
        work->field_F60++;
    }
    if ((control->grounded & 1) && work->field_F60 == 0)
    {
        work->field_F74 |= 0x2000;
    }

    if (work->field_F64 < 0)
    {
        work->field_F64++;
    }
    if ((control->grounded & 2) && work->field_F64 == 0)
    {
        work->field_F74 |= 0x1000;
    }

    if (work->field_F68 < 0)
    {
        work->field_F68++;
    }
    if (control->n_touches != 0 && work->field_F68 == 0)
    {
        flags = work->field_F74 | 0x4000;
        work->field_F74 = flags;

        if (control->mov.vz >= (height = control->segs[0]->p1.z) && work->field_F88 < height)
        {
            work->field_F74 = flags | 0x100000;
        }
    }

    work->field_F74 |= 0x30;

    cluster1 = &work->field_EC8;
    cluster2 = &work->field_F04;
    ydiff    = work->field_F96 - control->mov.vy;
    xdiff    = *(short *)cluster1[13] - cluster1[12];
    rot      = ratan2(xdiff, ydiff);

    if (!(work->field_F74 & 0x4000))
    {
        work->field_F74 &= ~0x20;
    }

    cluster1[7] = rot;
    cluster1[5] = xdiff;
    cluster1[6] = ydiff;
    *(short *)cluster1[14] = -rot;

    zdiff = *(short *)cluster2[13] - cluster2[12];
    rot   = ratan2(zdiff, ydiff);

    if (!(work->field_F74 & 0x4000))
    {
        work->field_F74 &= ~0x10;
    }

    cluster2[7] = rot;
    cluster2[5] = zdiff;
    cluster2[6] = ydiff;
    *(short *)cluster2[14] = rot;

    work->field_F40 = SquareRoot0((xdiff >> 2) * (xdiff >> 2) +
                                  (ydiff >> 2) * (ydiff >> 2) +
                                  (zdiff >> 2) * (zdiff >> 2)) << 2;
}

int s11d_rope_800C4DE0(Work *work)
{
    int flags;
    int newflags;

    flags = work->field_F74;
    newflags = flags & ~0x1020000;
    work->field_F74 = newflags;

    if (!(flags & 0x10))
    {
        return 0;
    }
    if (newflags & 0x00200000)
    {
        return 0;
    }
    if (work->field_F6C >= 0)
    {
        return 0;
    }

    work->field_F74 = newflags | 0x00200000;
    work->field_EB4 = 0;

    if (work->pad->status & PAD_RIGHT)
    {
        work->field_EB4 = 1;
    }
    else if (work->pad->status & PAD_LEFT)
    {
        work->field_EB4 = -1;
    }

    if (work->pad->status & PAD_DOWN)
    {
        work->field_F74 |= 0x00020000;
    }
    else if (work->pad->status & PAD_UP)
    {
        work->field_F74 |= 0x01000000;
    }

    if (work->field_F7C != 0)
    {
        return 1;
    }
    s11d_rope_800C4898(work, 0);
    return 1;
}

void s11d_rope_800C4ECC(Work *work)
{
    int flags = work->field_F70;

    if (flags & 0x6033)
    {
        return;
    }

    if (work->pad->status & PAD_TRIANGLE)
    {
        if (GM_Camera.first_person == 0)
        {
            work->field_F70 = flags | 0x1000;
            work->field_F78 = -4;
            GM_Camera.first_person = 1;
            work->field_F50 = GM_SnakeCamera.rotate2;
        }
    }
    else
    {
        if (GM_Camera.first_person != 0)
        {
            work->field_F70 = flags & ~0x1000;
            work->field_F78 = 4;
            GM_Camera.first_person = 0;
        }
    }
}

int s11d_rope_800C4F84(Work *work)
{
    if (!(work->pad->status & (PAD_LEFT | PAD_RIGHT)))
    {
        return 0;
    }

    if (work->pad->status & PAD_RIGHT)
    {
        work->field_EB4 = 1;
    }
    else
    {
        work->field_EB4 = -1;
    }
    return 1;
}

int s11d_rope_800C4FC8(Work *work)
{
    if (!(work->pad->status & PAD_RIGHT) && work->field_EB4 == 1)
    {
        return 1;
    }

    if (!(work->pad->status & PAD_LEFT) && work->field_EB4 == -1)
    {
        return 1;
    }

    return 0;
}

void s11d_rope_800C502C(Work *work)
{
    int  flags;
    int *p_EC8;
    int *p_F04;

    p_EC8 = &work->field_EC8;
    p_F04 = &work->field_F04;

    if (work->field_F74 & 0x10000)
    {
        work->field_F74 &= ~0x800000;
        work->field_EC2 = 0;
    }

    if (work->field_F74 & 0x800000)
    {
        if (work->object.action != 15)
        {
            GM_ConfigObjectAction(&work->object, 15, 0, 0);
        }

        work->field_EC2--;
        if ((short)work->field_EC2 == 0)
        {
            work->field_F74 = (work->field_F74 & ~0x800000) | 0x100;
            if (p_EC8[2] != 0)
            {
                work->control.turn.vy = -(p_EC8[2] * 0x600);
            }
        }
    }

    flags = work->field_F74;
    if (flags & 0x810000)
    {
        if (flags & 0x10000)
        {
            work->field_F74 = flags & ~0xF00;
            p_EC8[0] = 0;
            p_EC8[2] = 0;
        }
        else
        {
            work->field_F74 = flags & ~0x500;
            p_F04[0] = 0;
            p_F04[2] = 0;
        }
    }
    else
    {
        if (!(flags & 0x100))
        {
            s11d_rope_800C6264(work);
        }
        if (!(work->field_F74 & 0x200))
        {
            s11d_rope_800C62E0(work);
        }
    }

    if (work->field_F74 & 0x300)
    {
        if (work->object.action != 5 && work->object.action != 7 && work->object.action != 9)
        {
            if (work->object.action != 1)
            {
                GM_ConfigObjectAction(&work->object, 1, 0, 4);
            }

            flags = work->pad->status;
            if (flags & 0xA000)
            {
                if (flags & 0x8000)
                {
                    work->control.turn.vy = 0x600;
                }
                else
                {
                    work->control.turn.vy = -0x600;
                }
            }
        }
    }

    if (work->field_F74 & 0x100)
    {
        s11d_rope_800C5584(work, &work->field_EC8, 0);
    }
    if (work->field_F74 & 0x200)
    {
        s11d_rope_800C5584(work, &work->field_F04, 1);
    }

    if (work->field_F74 & 0x400)
    {
        p_EC8[2] = 0;
        p_EC8[0] = 0;
        work->field_F74 &= ~0x400;
    }
    if (work->field_F74 & 0x800)
    {
        p_F04[2] = 0;
        p_F04[0] = 0;
        work->field_F74 &= ~0x800;
    }
}

int s11d_rope_800C5298(Work *work)
{
    if (!(work->field_F74 & 0x4000))
    {
        return 0;
    }

    if (work->field_F74 & 0x1000)
    {
        return 0;
    }

    if (work->field_F74 & 0x400000)
    {
        return 0;
    }

    if (work->pad->status & PAD_CIRCLE)
    {
        work->field_F74 |= 0x400000;
        return 1;
    }

    return 0;
}

int s11d_rope_800C52F0(Work *work)
{
    if (work->field_F74 & PAD_RIGHT)
    {
        return 0;
    }
    else if (!(work->pad->status & ( PAD_LEFT | PAD_RIGHT )))
    {
        return 0;
    }
    else if (work->pad->status & PAD_RIGHT)
    {
        work->field_EB4 = 1;
    }
    else
    {
        work->field_EB4 = -1;
    }

    return 1;
}

void s11d_rope_800C5348(Work *work)
{
    int     code;
    u_short *names;
    int     count;
    TARGET *target;

    code = GV_StrCode(s11d_aTosi_800D1D5C);

    names = work->control.evt.inside;
    count = work->control.evt.n_inside;
    target = work->target;

    while (count > 0)
    {
        count--;
        if (*names == code)
        {
            s11d_rope_800C4898(work, 0);
            target->vital += target->damage;
            target->damage = 0;
            target->faint = 0;
            target->damaged &= ~4;
            target->force = DG_ZeroVector;
            return;
        }
        names++;
    }
}

void s11d_rope_800C5410(void)
{
    int action;
    int frame;
    int sound;

    action = GM_PlayerAction;
    frame = dword_800AB9D4;
    sound = 0;

    switch (action)
    {
    case 2:
    case 3:
        if (frame == 9)
        {
            sound = 2;
        }
        if (frame == 17)
        {
            sound = 3;
        }
        break;

    case 12:
        if (frame == 8)
        {
            sound = 3;
        }
        if (frame == 16)
        {
            sound = 2;
        }
        break;

    case 16:
    case 17:
        if (frame == 14)
        {
            sound = 3;
        }
        if (frame == 27)
        {
            sound = 2;
        }
        break;
    }

    if (sound != 0)
    {
        GM_SeSetMode(&GM_PlayerPosition, sound, 1);
    }
}

const char s11d_aWire_800D1DA4[] = "wire";
const char s11d_aShadow_800D1DAC[] = "shadow";
const char s11d_aSnake_800D1DB4[] = "snake";
const char s11d_aSned_800D1DBC[] = "sne_11d";

void s11d_rope_800C54CC(Work *work)
{
    CONTROL **wherelist;
    int      i;
    u_short  target_name;
    CONTROL *ctrl;

    if (work->field_EA4)
    {
        return;
    }
    if (!work->field_EA0)
    {
        return;
    }

    wherelist = GM_WhereList;
    i = GM_N_WhereList;
    target_name = (u_short)work->field_EA0;
    if (i <= 0)
    {
        return;
    }
    do
    {
        ctrl = *wherelist++;
        if (ctrl->name == target_name)
        {
            work->field_EA4 = (short *)ctrl;
            return;
        }
    } while (--i > 0);
}

void s11d_rope_800C5538(Work *work)
{
    int *cluster1 = &work->field_EC8;  /* offsets EC8..EF4 */
    int *cluster2 = &work->field_F04;  /* offsets F04..F30 */

    cluster2[1]  = 0;  /* field_F08 */
    cluster1[1]  = 0;  /* field_ECC */
    cluster1[8]  = 0;  /* field_EE8 */
    cluster1[4]  = 0;  /* field_ED8 */
    cluster1[2]  = 0;  /* field_ED0 */
    cluster1[0]  = 0;  /* field_EC8 */
    cluster2[8]  = 0;  /* field_F24 */
    cluster2[4]  = 0;  /* field_F14 */
    cluster2[2]  = 0;  /* field_F0C */
    cluster2[0]  = 0;  /* field_F04 */
    cluster1[11] = 0;  /* field_EF4 */
    cluster1[10] = 0;  /* field_EF0 */
    cluster1[9]  = 0;  /* field_EEC */
    cluster2[11] = 0;  /* field_F30 */
    cluster2[10] = 0;  /* field_F2C */
    cluster2[9]  = 0;  /* field_F28 */
}

void s11d_rope_800C5584(Work *work, int *arg1, int arg2)
{
    CONTROL *control;
    SVECTOR  vec;
    int      angle;
    int      px;
    int      mul;
    int      f;
    int      py;
    int      dist;
    int      vx;
    int      vy;
    int      mode;
    int      saved;

    control = &work->control;
    angle = arg1[7];
    px = arg1[0];
    mul = arg1[3];
    f = work->field_F40;
    py = arg1[1];

    dist = (mul * (f << 1) * (rcos(angle) - rcos(py))) / 4096 + px * px;
    if (dist < 0)
    {
        dist = 0;
    }
    dist = SquareRoot0(dist);

    if (arg2 == 0)
    {
        saved = arg1[8];
        if (angle * saved <= 0 && saved != 0)
        {
            px = px * 700 / 1000;
            arg1[9] = px;
            arg1[10] = py * 850 / 1000;
            arg1[11] = 8;
        }
        if (arg1[11] != 0)
        {
            arg1[0] = GV_NearTime(arg1[0], arg1[9], arg1[11]);
            arg1[1] = GV_NearTime(arg1[1], arg1[10], arg1[11]);
            if (arg1[0] < 16 && abs(arg1[1]) < 32)
            {
                work->field_F74 |= 0x400;
                work->field_F74 &= ~0x100;
                arg1[11] = 0;
                return;
            }
            arg1[11]--;
        }
    }
    else if (arg1[2] == -1 && (work->field_F74 & 0x4000))
    {
        work->control.turn.vy = 0x800;
        GM_SeSet(&control->mov, 0xB7);
        work->field_EC2 = 2;
        work->field_F74 |= 0x800800;
        work->field_F74 &= ~0x200;
    }

    dist *= arg1[2];
    vx = dist * rcos(angle) / 4096;
    vy = dist * rsin(angle) / 4096;

    mode = 0;
    if (abs(vx) + abs(vy) < 16)
    {
        mode = 1;
    }
    else
    {
        if (arg2 == 0 && (work->field_F74 & 0x1000))
        {
            if (work->control.mov.vy != s11d_word_800D1F7C)
            {
                GM_SeSet(&work->control.mov, 0xB7);
            }
            mode = 2;
        }
        else
        {
            vec = control->mov;
            vec.vx += arg1[2] * 225;
            if (arg2 == 0)
            {
                int inb;
                if (vec.vx < work->field_F84 || work->field_F8C < vec.vx)
                    inb = 1;
                else
                    inb = 0;
                if (inb)
                {
                    GM_SeSet(&work->control.mov, 0xB7);
                    mode = 2;
                }
            }
        }
    }

    saved = arg1[8];
    if (mode != 0)
    {
        dist = abs(arg1[4]);
        angle = saved;

        if (mode == 1)
        {
            if (arg2 == 0)
            {
                arg1[2] = arg1[5] > 0 ? -1 : 1;
            }
            else
            {
                arg1[2] = -1;
            }
        }
        else if (mode == 2)
        {
            if (work->control.mov.vy != s11d_word_800D1F7C)
            {
                GM_SeSet(&work->control.mov, 0xB8);
            }
            arg1[2] = -arg1[2];
            arg1[8] = angle;
            arg1[4] = -dist;
            arg1[0] = px * 750 / 1000;
            arg1[1] = py * 850 / 1000;
            if (abs(dist) >= 65)
            {
                NewPadVibration((unsigned char *)&s11d_dword_800C32B0, 2);
            }
        }

        dist *= arg1[2];
        vx = dist * rcos(angle) / 4096;
        vy = dist * rsin(angle) / 4096;
    }
    else
    {
        arg1[8] = angle;
        arg1[4] = dist;
    }

    if (arg2 == 0)
    {
        control->step.vx += vx;
    }
    else
    {
        control->step.vz += vx;
    }
    control->step.vy += vy;
}

extern void GM_CheckShukanReverse(unsigned short *pInput);
extern void GM_CheckShukanReverseAnalog(unsigned char *pInput);

void s11d_rope_800C5B10(Work *work)
{
    short         flags;
    short         target;
    unsigned char analog;
    unsigned int  saved;
    int           value;
    int           denom;
    SVECTOR      *rot;

    if (!(work->field_F70 & 0x1000))
    {
        return;
    }

    flags = work->pad->status;
    analog = work->pad->left_dy;
    rot = &work->field_F50;

    GM_CheckShukanReverse((unsigned short *)&flags);
    GM_CheckShukanReverseAnalog(&analog);

    target = 0;
    saved = work->pad->press;

    if (flags & 0x1000)
    {
        if (work->field_F74 & 0x8000)
        {
            value = 0x40 - analog;
        }
        else
        {
            value = 1;
        }
        if (work->field_F74 & 0x8000)
        {
            denom = 0x40;
        }
        else
        {
            denom = 1;
        }
        target -= (((value & 0xFF) * 3) << 8) / denom;
    }
    else if (flags & 0x4000)
    {
        if (work->field_F74 & 0x8000)
        {
            value = analog + 0x40;
        }
        else
        {
            value = 1;
        }
        if (work->field_F74 & 0x8000)
        {
            denom = 0x3F;
        }
        else
        {
            denom = 1;
        }
        target += (((value & 0xFF) * 3) << 8) / denom;
    }

    GV_NearExp8V(rot, &target, 1);

    if (flags & 0xA000)
    {
        target = rot->vy;

        if (flags & 0x8000)
        {
            if (work->field_F74 & 0x8000)
            {
                value = 0x40 - work->pad->left_dx;
            }
            else
            {
                value = 1;
            }
            if (work->field_F74 & 0x8000)
            {
                denom = 0x40;
            }
            else
            {
                denom = 1;
            }
            target += (((value & 0xFF) * 3) << 4) / denom;
        }
        else
        {
            if (work->field_F74 & 0x8000)
            {
                value = work->pad->left_dx + 0x40;
            }
            else
            {
                value = 1;
            }
            if (work->field_F74 & 0x8000)
            {
                denom = 0x3F;
            }
            else
            {
                denom = 1;
            }
            target -= (((value & 0xFF) * 3) << 4) / denom;
        }

        rot->vy = target & 0xFFF;
    }

    GM_SnakeCamera.rotate2 = *rot;

    denom = work->pad->release;
    flags &= 0xF1F;
    work->pad->press = saved & 0xF1F;
    work->pad->status = flags;
    denom &= 0xF1F;
    work->pad->release = denom;

}

void s11d_rope_800C5E74(Work *work)
{
    SVECTOR *verts = work->field_A18;
    int     *angles = work->field_E18;
    SVECTOR *mov = &work->control.mov;
    SVECTOR *dst = &work->field_808;
    DG_PRIM *prim = work->field_A14;
    int      e9c = work->field_E9C;
    VECTOR   t;
    int      dvx;
    int      i;
    int      c;
    int      xacc, yacc;
    int      x1, x2;
    int      k, sub;

    t = *(VECTOR *)prim->world.t;
    prim->world = DG_ZeroMatrix;
    *(VECTOR *)prim->world.t = t;

    dvx = work->control.mov.vx - work->field_808.vx;
    if (abs(dvx) <= abs(e9c))
    {
        dvx = e9c * 80 / 100;
    }
    if (dvx == 0)
    {
        dvx = work->field_E9C;
        if (abs(dvx) < 5)
        {
            sub = dvx;
        }
        else if (dvx > 0)
        {
            sub = 4;
        }
        else
        {
            sub = -4;
        }
        work->field_E9C -= sub;
        dvx = work->field_E9C;
    }
    else
    {
        work->field_E9C = dvx;
    }

    *dst = *mov;
    angles[0] = -dvx;

    k = 0x60;
    for (i = 31; i > 0; i--)
    {
        if (i < 8)
        {
            k = 0x6C;
        }
        angles[i] = angles[i - 1] * k / 100;
    }

    verts += 2;
    yacc = -0x1F4;
    xacc = 0;
    for (i = 0; i < 31; i++)
    {
        dvx = (rsin(*angles) * 500) / 4096;
        c = (rcos(*angles) * 500) / 4096;
        x1 = xacc - 0x22;
        verts[0].vx = verts[2].vx = dvx + x1;
        verts[0].vy = verts[2].vy = yacc - c;
        verts++;
        yacc -= c;
        x2 = xacc + 0x22;
        xacc += dvx;
        verts[0].vx = verts[2].vx = dvx + x2;
        verts[0].vy = verts[2].vy = yacc;
        angles++;
        verts += 3;
    }

    dvx = (rsin(*angles) * 500) / 4096;
    c = (rcos(*angles) * 500) / 4096;
    x1 = xacc - 0x22;
    verts[0].vx = dvx + x1;
    verts[0].vy = yacc - c;
    verts++;
    x2 = xacc + 0x22;
    verts[0].vx = dvx + x2;
    verts[0].vy = yacc - c;
}

void s11d_rope_800C61D8(Work *work, int index)
{
    MATRIX *mat;
    MATRIX  sp10;

    mat = &work->object.objs->objs[index].world;

    DG_SetPos(mat);
    DG_MovePos(&s11d_dword_800C32BC);
    DG_RotatePos(&s11d_dword_800C32C4);
    ReadRotMatrix(&sp10);
    NewBlood(&sp10, 1);
}

void s11d_rope_800C6240(Work *work)
{
    work->control.turn.vy = 0x800;
    work->control.rot.vz = 0;
    work->control.rot.vx = 0;
    work->field_F70 &= ~0x80;
}

void s11d_rope_800C6264(Work *work)
{
    int *cluster = &work->field_EC8;   /* [0]=EC8 [1]=ECC [2]=ED0 [5]=EDC [7]=EE4 */
    int  val = cluster[7];
    int  abs_val = (val < 0) ? -val : val;
    int  flag;

    if (abs_val < 0x21)
    {
        return;
    }

    cluster[2] = (cluster[5] > 0) ? -1 : 1;
    cluster[0] = 0x18;
    cluster[1] = cluster[7];
    work->field_F60 = -8;
    flag = work->field_F74 | 0x100;
    work->field_F74 = flag;
    if (flag & 0x1000)
    {
        work->field_F64 = -8;
    }
}

void s11d_rope_800C62E0(Work *work)
{
    int *p_F04 = &work->field_F04;

    if (work->field_F74 & 0x4000)
    {
        return;
    }
    p_F04[2] = (work->field_F74 & 0x10) ? 1 : -1;
    p_F04[0] = 0x30;
    work->field_F74 |= 0x200;
    p_F04[1] = p_F04[7];
    work->field_F60 = -8;
    work->field_F68 = -8;
    if (work->field_F74 & 0x1000)
    {
        work->field_F64 = -8;
    }
}

void s11d_rope_800C634C(Work *work)
{
    int *cluster1;
    int *cluster2;
    int  input;
    int  velocity;
    int  value;

    cluster1 = &work->field_EC8;
    cluster2 = &work->field_F04;
    input = work->field_EB4;

    if (input != 0)
    {
        if (cluster1[2] == 0)
        {
            cluster1[2] = input;
        }

        velocity = cluster1[2];
        value = 128;
        if (velocity * input < 0)
        {
            value = -128;
        }
        value += cluster1[0];
        if (value < 0)
        {
            cluster1[2] = -velocity;
            value = -value;
        }
        if (value < 16)
        {
            value = 16;
        }
        if (value > 180)
        {
            value = 180;
        }

        cluster1[0] = value;
        work->field_F74 |= 0x100;
        cluster1[1] = cluster1[7];
        work->control.turn.vy = -(input * 3 * 512);
        work->field_EC0 = 0;
    }
    else if (cluster1[7] != 0)
    {
        work->control.turn.vy = 0x800;
    }

    work->field_F74 |= 0x200;
    value = 128;
    cluster2[0] = value;
    value = cluster2[7];
    cluster2[2] = 1;
    cluster2[1] = value;
    work->field_F60 = -8;
    if (work->field_F74 & 0x4000)
    {
        work->field_F68 = -8;
    }
    if (work->field_F74 & 0x1000)
    {
        work->field_F64 = -8;
    }
}

void s11d_rope_800C6478(Work *work)
{
    if (work->pad->press & PAD_CROSS)
    {
        work->field_F6C = -8;
    }

    if (work->field_F6C < 0)
    {
        work->field_F6C++;
    }

    if (!(work->pad->status & PAD_CROSS))
    {
        work->field_F74 &= ~0x200000;
    }

    if (!(work->pad->status & PAD_CIRCLE))
    {
        work->field_F74 &= ~0x400000;
    }
}

void s11d_rope_800C650C(void)
{
    NewPadVibration(s11d_dword_800C32B4, 1);
    NewPadVibration(s11d_dword_800C32B8, 2);
}

void s11d_rope_800C6544(Work *work, int arg1)
{
    SVECTOR vec;
    int     target;

    if (arg1 == 0)
    {
        work->field_F74 |= 0x10000;
        GM_GameStatus |= STATE_PADRELEASE | STATE_LIFEBAR_OFF;
        OpenCinemaScreen(1, 0x7530);

        vec.vx = -0x2A8;
        vec.vy = 0x800;
        vec.vz = 0;
        GM_CameraSetRotation(&vec);
        GM_CameraSetTrack(0x8FC);

        work->field_F70 |= 0x2;
        if (work->object.action != 0x11)
        {
            GM_ConfigObjectAction(&work->object, 0x11, 0, 4);
        }

        work->field_EBE = 0x8FC;
        s11d_rope_800C4898(work, 0);
        s03b_boxall_800C9328();
        s03b_boxall_800C93F0(work->field_1088[1], 4);
        work->field_810->raise = 0x1F4;
        work->field_A14->raise = 0x1F4;
    }

    s03b_boxall_800C9404();

    switch (work->field_EBC)
    {
    case 0:
        if (work->field_EBE < 0x3E80)
        {
            work->field_EBE += 0x60;
            GM_CameraSetTrack(work->field_EBE);
        }
        if (work->field_F74 & 0x2000)
        {
            work->field_810->raise = 0x5DC;
            work->field_A14->raise = 0x5DC;
            s11d_rope_800C650C();
            GM_SeSetMode(&work->control.mov, 0xB2, 1);
            if (work->object.action != 0xB)
            {
                GM_ConfigObjectAction(&work->object, 0xB, 0, 4);
            }
            work->field_EBE = 0;
            work->field_F44 = 0;
            work->field_EBC++;
        }
        work->control.step.vy -= 0xC;
        break;

    case 1:
        target = work->field_F98;
        GV_NearExp4V(&work->control.mov.vz, &target, 1);
        if (++work->field_EBE == 0x3C)
        {
            GCL_ExecProc(work->field_107C[0], 0);
            work->field_EBC++;
        }
        break;

    case 2:
        if (++work->field_EBE == 0xBE)
        {
            GCL_ExecProc(work->field_107C[1], 0);
        }
        if (work->field_EBE == 0xC4)
        {
            GM_SeSetMode((SVECTOR *)work->field_EA4, 0xBC, 1);
        }
        if (work->field_EBE == 0x64)
        {
            s03b_boxall_800C93AC(work->field_1088[3]);
        }
        if (work->field_EBE == 0x118)
        {
            GCL_ExecProc(work->field_107C[2], 0);
            GM_GameStatus = (GM_GameStatus & ~(STATE_PADRELEASE | STATE_LIFEBAR_OFF)) | STATE_SHOW_LIFEBAR;
            work->field_EAC = (int)s11d_rope_800C6834;
            work->field_EB0 = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
            CloseCinemaScreen();
            s11d_rope_800C48C0(work);
        }
        break;
    }
}

void s11d_rope_800C6834(Work *work, int arg1)
{
    short target;

    if (arg1 == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F58 = work->control.rot;
        work->field_F70 = (work->field_F70 & ~0xFF) | 0x80;
        work->field_F74 &= ~0xF00;
        s11d_rope_800C5538(work);

        if (work->object.action != 11)
        {
            GM_ConfigObjectAction(&work->object, 11, 0, 4);
        }
        work->field_F44 = 0;
    }

    target = work->field_F98;
    GV_NearExp4V(&work->control.mov.vz, &target, 1);

    if (s11d_rope_800C5298(work))
    {
        s11d_rope_800C6240(work);
        GM_SeSetMode(&work->control.mov, 0xB7, 1);
        work->field_EAC = (int)s11d_rope_800C6B18;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (s11d_rope_800C4DE0(work))
    {
        s11d_rope_800C6240(work);
        work->field_EAC = (int)s11d_rope_800C766C;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (s11d_rope_800C4F84(work))
    {
        work->field_EAC = (int)s11d_rope_800C697C;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else
    {
        work->control.step.vy -= 0x80;
    }
}
void s11d_rope_800C697C(Work *work, int arg1)
{
    SVECTOR temp;
    SVECTOR target;

    if (arg1 == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F70 = (work->field_F70 & ~0xFF) | 0x80;
        if (work->object.action != 0xC)
        {
            GM_ConfigObjectAction(&work->object, 0xC, 0, 4);
        }
        if (work->field_EB4 == 1)
        {
            work->control.turn.vy = 0x400;
        }
        else
        {
            work->control.turn.vy = -0x400;
        }
        work->field_F44 = 0;
    }

    target.vx = work->field_F98;
    GV_NearExp4V(&work->control.mov.vz, &target, 1);

    if (s11d_rope_800C4DE0(work))
    {
        s11d_rope_800C6240(work);
        work->field_EAC = (int)s11d_rope_800C766C;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (s11d_rope_800C4FC8(work))
    {
        work->field_EAC = (int)s11d_rope_800C6834;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (s11d_rope_800C5298(work))
    {
        s11d_rope_800C6240(work);
        GM_SeSetMode(&work->control.mov, 0xB7, 1);
        work->field_EAC = (int)s11d_rope_800C6B18;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else
    {
        short *tp = &temp.vx;
        int    oor;

        work->control.step.vy -= 0x80;
        *tp = work->control.mov.vx + work->field_EB4 * 80;
        if ((temp.vx < work->field_F84) || (work->field_F8C < temp.vx))
            oor = 1;
        else
            oor = 0;
        if (!oor)
        {
            work->control.step.vx += work->field_EB4 * 80;
        }
    }
}
void s11d_rope_800C6B18(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F70 = (work->field_F70 & ~0xFF) | 1;
        if (work->object.action != 7)
        {
            GM_ConfigObjectAction(&work->object, 7, 0, 4);
        }
        work->field_EB8 = 0;
        work->field_EB4 = 0;
        work->target->size.vy = 0xC8;
        work->control.turn.vy = 0x800;
        work->field_F44 = 0x1C2;
    }

    if (arg1 < 4)
    {
        work->field_EBC++;
        work->control.step.vy += 0x50;
    }

    if (work->object.is_end != 0)
    {
        work->field_EAC = (int)s11d_rope_800C6CD4;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (!(work->pad->status & 0x20))
    {
        work->field_F68 = -4;
        if (work->field_EBC >= 5)
        {
            work->field_EBC = 4;
        }
        work->field_EBE = 1;
    }

    if (work->field_EBE == 1)
    {
        int ebc;

        work->control.step.vy -= 0x50;
        ebc = (unsigned short)work->field_EBC - 1;
        work->field_EBC = ebc;
        if ((short)ebc == 0)
        {
            work->target->size.vy = 0x384;
            if (work->field_F74 & 0x2000)
            {
                GM_SeSetMode(&work->control.mov, 0xB2, 1);
                s11d_rope_800C650C();
                work->field_EAC = (int)s11d_rope_800C6834;
            }
            else
            {
                work->field_EAC = (int)s11d_rope_800C7530;
            }
            work->field_EB0 = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
        }
    }

    work->control.step.vz -= 0x6C;
}
void s11d_rope_800C6CD4(Work *work, int arg1)
{
    int flag1;
    int flag2;

    if (arg1 == 0)
    {
        if (work->object.action != 8)
        {
            GM_ConfigObjectAction(&work->object, 8, 0, 4);
        }
        work->field_F74 |= 0x10000;
        work->field_EB8 = 0;
        work->field_EB4 = 0;
        work->target->size.vy = 0xC8;
        work->control.turn.vy = 0x800;
        work->field_EBC = 4;
        work->field_F44 = 0x1C2;
    }

    if (s11d_rope_800C4DE0(work))
    {
        work->target->size.vy = 0x384;
        work->field_EAC = (int)s11d_rope_800C766C;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        work->field_F74 &= ~0x400000;
        return;
    }

    if (work->field_F74 & 0x1000)
    {
        flag1 = 0;
    }
    else
    {
        flag1 = (work->pad->status & 0x1000) >= 0x1000;
    }
    if (flag1)
    {
        work->target->size.vy = 0x384;
        work->field_EAC = (int)s11d_rope_800C7138;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (work->field_F74 & 0x2000)
    {
        flag2 = 0;
    }
    else
    {
        flag2 = (work->pad->status & 0x4000) >= 0x4000;
    }
    if (flag2)
    {
        work->target->size.vy = 0x384;
        work->field_EAC = (int)s11d_rope_800C7320;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (s11d_rope_800C52F0(work))
    {
        work->target->size.vy = 0x384;
        work->field_EAC = (int)s11d_rope_800C6F28;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        return;
    }

    if (!(work->pad->status & 0x20))
    {
        work->field_F68 = -4;
        work->field_EBE = 1;
    }

    if (work->field_EBE == 1)
    {
        int ebc;

        ebc = (unsigned short)work->field_EBC - 1;
        work->field_EBC = ebc;
        if ((short)ebc == 0)
        {
            work->target->size.vy = 0x384;
            if (work->field_F74 & 0x2000)
            {
                GM_SeSetMode(&work->control.mov, 0xB2, 1);
                s11d_rope_800C650C();
                work->field_EAC = (int)s11d_rope_800C6834;
            }
            else
            {
                work->field_EAC = (int)s11d_rope_800C7530;
            }
            work->field_EB0 = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
        }
    }

    work->control.step.vz -= 0x6C;
}
void s11d_rope_800C6F28(Work *work, int arg1)
{
    int   field_EB4;
    int   action;
    void *state_fn;

    field_EB4 = work->field_EB4;

    if (arg1 == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F70 = (work->field_F70 & ~0xFF) | 0x10;
        action = (field_EB4 == 1) ? 2 : 3;
        if (work->object.action != action)
        {
            GM_ConfigObjectAction(&work->object, action, 0, 4);
        }
        work->field_F44 = 0x1C2;
    }

    if (s11d_rope_800C4DE0(work))
    {
        state_fn = s11d_rope_800C766C;
        goto store;
    }
    if (s11d_rope_800C52F0(work))
    {
        goto recheck;
    }
    if (work->field_F74 & 0x2000)
    {
        GM_SeSetMode(&work->control.mov, 0xB2, 1);
        s11d_rope_800C650C();
        state_fn = s11d_rope_800C6834;
        goto store;
    }
    state_fn = s11d_rope_800C6CD4;
    goto store;

recheck:
    field_EB4 = work->field_EB4;
    action = (field_EB4 == 1) ? 2 : 3;
    if (work->object.action != action)
    {
        GM_ConfigObjectAction(&work->object, action, 0, 4);
    }
    if (work->pad->status & 0x20)
    {
        goto physics;
    }
    state_fn = s11d_rope_800C7530;
store:
    work->field_EAC = (int)state_fn;
    work->field_EB0 = 0;
    work->field_EBE = 0;
    work->field_EBC = 0;
    return;

physics:
    if (!(work->field_F74 & 0x1000))
    {
        int   delta = field_EB4 << 6;
        short temp;
        short *tp = &temp;
        int   oor;
        *tp = work->control.mov.vx + delta;
        if ((temp < work->field_F84) || (work->field_F8C < temp))
            oor = 1;
        else
            oor = 0;
        if (!oor)
        {
            work->control.step.vx += delta;
            work->control.step.vz -= 0x6C;
            if (work->pad->status & 0x1000)
                work->control.step.vy += 0xC;
            else if (work->pad->status & 0x4000)
                work->control.step.vy -= 0xC;
        }
    }
}
void s11d_rope_800C7138(Work *work, int arg1)
{
    int   scale;
    int   angle;
    int   c;
    int   flag;
    void *state_fn;

    if (arg1 == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F70 = (work->field_F70 & ~0xFF) | 0x20;
        if (work->object.action != 16)
        {
            GM_ConfigObjectAction(&work->object, 16, 0, 4);
        }
        work->field_F44 = 0;
    }

    if (s11d_rope_800C4DE0(work))
    {
        state_fn = s11d_rope_800C766C;
    }
    else if (s11d_rope_800C52F0(work))
    {
        state_fn = s11d_rope_800C6F28;
    }
    else
    {
        if (work->field_F74 & 0x1000)
        {
            flag = 0;
        }
        else
        {
            flag = (work->pad->status & 0x1000) >> 12;
        }

        if (!flag)
        {
            state_fn = s11d_rope_800C6CD4;
        }
        else
        {
            if (work->pad->status & 0x20)
            {
                goto physics;
            }
            if (work->field_F74 & 0x2000)
            {
                GM_SeSetMode(&work->control.mov, 0xB2, 1);
                s11d_rope_800C650C();
                state_fn = s11d_rope_800C6834;
            }
            else
            {
                state_fn = s11d_rope_800C7530;
            }
        }
    }

    work->field_EAC = (int)state_fn;
    work->field_EB0 = 0;
    work->field_EBE = 0;
    work->field_EBC = 0;
    return;

physics:
    scale = work->field_ED0;
    angle = work->field_EE4;
    c = 12;
    if (work->field_F40 >= 10001)
    {
        *(unsigned short *)&work->control.step.vx += ((scale * c * rsin(angle)) / 4096);
        *(unsigned short *)&work->control.step.vy += ((rcos(angle) * c) / 4096);
    }

    *(unsigned short *)&work->control.step.vz -= 0x6C;
}

void s11d_rope_800C7320(Work *work, int arg1)
{
    int   scale;
    int   angle;
    int   c;
    int   flag;

    if (arg1 == 0)
    {
        work->field_F74 |= 0x10000;
        work->field_F70 = (work->field_F70 & ~0xFF) | 0x20;
        if (work->object.action != 17)
        {
            GM_ConfigObjectAction(&work->object, 17, 0, 4);
        }
        work->field_F44 = 0;
    }

    if (s11d_rope_800C4DE0(work))
    {
        work->field_EAC = (int)s11d_rope_800C766C;
    }
    else if (s11d_rope_800C52F0(work))
    {
        work->field_EAC = (int)s11d_rope_800C6F28;
    }
    else
    {
        if (work->field_F74 & 0x2000)
        {
            flag = 0;
        }
        else
        {
            flag = (work->pad->status & 0x4000) >= 0x4000;
        }

        if (!flag)
        {
            if (work->field_F74 & 0x2000)
            {
                GM_SeSetMode(&work->control.mov, 0xB2, 1);
                s11d_rope_800C650C();
                work->field_EAC = (int)s11d_rope_800C6834;
            }
            else
            {
                work->field_EAC = (int)s11d_rope_800C6CD4;
            }
        }
        else
        {
            if (work->pad->status & 0x20)
            {
                goto physics;
            }
            if (s11d_rope_800C4DE0(work))
            {
                work->target->size.vy = 0x384;
                work->field_EAC = (int)s11d_rope_800C766C;
            }
            else
            {
                work->field_EAC = (int)s11d_rope_800C7530;
            }
        }
    }

    work->field_EB0 = 0;
    work->field_EBE = 0;
    work->field_EBC = 0;
    return;

physics:
    scale = work->field_ED0;
    angle = work->field_EE4 / 2;
    c = 12;
    *(unsigned short *)&work->control.step.vx += ((scale * c * rsin(angle)) / 4096);
    *(unsigned short *)&work->control.step.vy -= ((rcos(angle) * c) / 4096);
    work->control.step.vz -= 0x6C;
}

void s11d_rope_800C7530(Work *work, int arg1)
{
    void *state_fn;

    if (arg1 == 0)
    {
        work->field_F74 &= ~0x10000;
        work->field_F70 &= ~0xFF;
        if (work->object.action != 1)
        {
            GM_ConfigObjectAction(&work->object, 1, 0, 4);
        }
        work->field_F44 = 0;
    }

    if (!(work->field_F74 & 0x300))
    {
        if (work->object.action != 1)
        {
            GM_ConfigObjectAction(&work->object, 1, 0, 4);
        }

        if (work->pad->status & PAD_LEFT)
        {
            work->control.turn.vy = 1536;
        }
        else if (work->pad->status & PAD_RIGHT)
        {
            work->control.turn.vy = -1536;
        }
    }

    if (work->field_F74 & 0x2000)
    {
        GM_SeSetMode(&work->control.mov, 0xb2, 1);
        s11d_rope_800C650C();
        state_fn = s11d_rope_800C6834;
    }
    else if (s11d_rope_800C5298(work))
    {
        state_fn = s11d_rope_800C6B18;
    }
    else if (s11d_rope_800C4DE0(work))
    {
        state_fn = s11d_rope_800C766C;
    }
    else
    {
        return;
    }

    work->field_EAC = (int)state_fn;
    work->field_EB0 = 0;
    work->field_EBE = 0;
    work->field_EBC = 0;
}

void s11d_rope_800C766C(Work *work, int arg1)
{
    int t;
    int s2v;
    int diff;
    int half;

    if (arg1 == 0)
    {
        work->field_F74 &= ~0x10000;
        work->field_F70 &= ~0xFF;
        if (work->object.action != 5)
        {
            GM_ConfigObjectAction(&work->object, 5, 0, 4);
        }
        work->field_F60 = -8;
        work->field_F68 = -8;
        work->field_F64 = -8;
        work->field_EC4 = 0;
        work->field_F44 = 0x1C2;
        work->field_1076 = 0;
        work->field_1074 = 0;
        NewPadVibration((unsigned char *)&s11d_dword_800C329C, 1);
        NewPadVibration((unsigned char *)&s11d_dword_800C32A4, 2);
    }

    if (arg1 == 1)
    {
        s11d_rope_800C634C(work);
        GM_SeSetMode(&work->control.mov, 0x80, 1);
        GM_SeSetMode(&work->control.mov, 0xB2, 1);
    }

    if (arg1 == 0x10 && work->field_F7C == 0)
    {
        s11d_rope_800C48C0(work);
    }

    if (work->object.is_end != 0 && work->object.action == 5)
    {
        GM_ConfigObjectAction(&work->object, 1, 0, 4);
    }

    if (arg1 != 0 && (work->field_F74 & 0x2000))
    {
        GM_SeSetMode(&work->control.mov, 0xB2, 1);
        GM_SeSet2(0, 0x3F, 0x80);
        s11d_rope_800C650C();
        work->field_EAC = (int)s11d_rope_800C6834;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (s11d_rope_800C5298(work))
    {
        work->field_EAC = (int)s11d_rope_800C6B18;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (arg1 >= 4)
    {
        {
            int u = *(u_short *)&work->field_1076;
            t = *(short *)&work->field_1076;
            s2v = work->field_1074;
            if (t > 0)
            {
                work->field_1076 = u + 1;
            }
        }
        if (t < 0x20)
        {
            if ((work->pad->status & PAD_DOWN) && s2v >= 0)
            {
                if (t == 0)
                {
                    GM_SeSetMode(&work->control.mov, 0xB9, 1);
                    work->field_1076 = 1;
                    work->field_1074 = 1;
                }
                *(u_short *)&work->field_EBC += 4;
                if (work->field_EBC > 0x2A)
                {
                    work->field_EBC = 0x2A;
                }
            }
            else
            {
                *(u_short *)&work->field_EBC -= 4;
                if (work->field_EBC < 0)
                {
                    work->field_EBC = 0;
                }
            }
            if ((work->pad->status & PAD_UP) && s2v <= 0)
            {
                if (t == 0)
                {
                    GM_SeSetMode(&work->control.mov, 0xB9, 1);
                    work->field_1076 = 1;
                    work->field_1074 = -1;
                }
                *(u_short *)&work->field_EBE += 4;
                if (work->field_EBE > 0x18)
                {
                    work->field_EBE = 0x18;
                }
            }
            else
            {
                *(u_short *)&work->field_EBE -= 4;
                if (work->field_EBE < 0)
                {
                    work->field_EBE = 0;
                }
            }
        }
        else
        {
            *(u_short *)&work->field_EBC -= 4;
            if (work->field_EBC < 0)
            {
                work->field_EBC = 0;
            }
            *(u_short *)&work->field_EBE -= 4;
            if (work->field_EBE < 0)
            {
                work->field_EBE = 0;
            }
        }

        {
        int scale = work->field_ED0;
        half = work->field_EE4 / 2;
        diff = work->field_EBC - work->field_EBE;
        *(unsigned short *)&work->control.step.vx += ((scale * diff * rsin(half)) / 4096);
        }
        *(unsigned short *)&work->control.step.vy -= ((diff * rcos(half)) / 4096);
        if (arg1 == 0x38)
        {
            work->field_1076 = 0;
            work->field_1074 = 0;
            work->field_EAC = (int)s11d_rope_800C7530;
            work->field_EB0 = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
        }
    }
}

void s11d_rope_800C7A4C(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_F74 = (work->field_F74 & 0xFF9FFFFF) | 0x00010000;
        GM_SeSetMode(&work->control.mov, 25, 1);
        work->field_F70 |= 0x100;
        if (work->object.action != 9)
        {
            GM_ConfigObjectAction(&work->object, 9, 0, 4);
        }
        work->control.turn.vy = 0x800;
        s11d_rope_800C4898(work, 0);
    }
    if (work->object.is_end != 0)
    {
        s11d_rope_800C486C(work);
        work->field_EAC = (int)s11d_rope_800C6834;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
        work->field_F70 &= ~0x100;
    }
    work->control.step.vy -= 0x80;
}

void s11d_rope_800C7B2C(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_F74 &= ~0x600000;
        work->field_F74 &= ~0x10000;
        GM_SeSetMode(&work->control.mov, 25, 1);
        work->field_F70 |= 0x100;
        if (work->object.action != 9)
        {
            GM_ConfigObjectAction(&work->object, 9, 0, 4);
        }
        work->control.turn.vy = 0x800;
        s11d_rope_800C4898(work, 0);
    }

    if (work->field_F74 & 0x2000)
    {
        if (work->field_EBC == 0)
        {
            work->field_EBC = 1;
        }
    }

    if (work->field_EBC == 1)
    {
        work->field_EBC = 2;
        work->field_F74 |= 0x10000;
        *(unsigned short *)&work->control.step.vy -= 0x80;
    }

    if (work->field_F74 & 0x2000)
    {
        s11d_rope_800C486C(work);
        work->field_F70 &= ~0x100;
        GM_SeSetMode(&work->control.mov, 0xB2, 1);
        s11d_rope_800C650C();
        work->field_EAC = (int)s11d_rope_800C6834;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (s11d_rope_800C5298(work))
    {
        s11d_rope_800C486C(work);
        work->field_F70 &= ~0x100;
        GM_SeSetMode(&work->control.mov, 0xB7, 1);
        work->field_EAC = (int)s11d_rope_800C6B18;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (s11d_rope_800C4DE0(work))
    {
        s11d_rope_800C486C(work);
        work->field_EAC = (int)s11d_rope_800C766C;
        work->field_F70 &= ~0x100;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (work->object.is_end != 0)
    {
        s11d_rope_800C486C(work);
        work->field_EAC = (int)s11d_rope_800C7530;
        work->field_F70 &= ~0x100;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
}
void s11d_rope_800C7D20(Work *work, int arg1)
{
    int value;

    if (arg1 == 0)
    {
        if (work->object.action != 13)
        {
            GM_ConfigObjectAction(&work->object, 13, 0, 4);
        }

        work->field_F44 = 0x1C2;
        if (work->control.mov.vy < -6000)
        {
            GM_SeSetMode(&work->control.mov, 0xB3, 1);
        }
        else
        {
            GM_SeSetMode(&work->control.mov, 0xB1, 1);
        }

        NewPadVibration((unsigned char *)&s11d_dword_800C328C, 1);
        NewPadVibration((unsigned char *)&s11d_dword_800C3290, 2);
        work->field_F74 |= 0x2000000;
    }

    if (work->control.mov.vy >= -13999)
    {
        work->control.step.vz = 0x30;
    }
    else
    {
        work->control.step.vz = 0;
    }

    if (arg1 < 10)
    {
        work->control.step.vy = -32;
    }
    else
    {
        work->control.step.vy = -128;
    }

    if (!(work->control.grounded & 1))
    {
        work->control.turn.vx = -1024;
    }

    value = -work->control.step.vy;
    if (work->object.height < value)
    {
        work->control.step.vy = 8 - (unsigned short)work->object.height;
    }

    if (arg1 == 16)
    {
        if (work->control.mov.vy < -16000)
        {
            work->field_EAC = (int)s11d_rope_800C7EC4;
            work->field_EB0 = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
        }
        else
        {
            work->field_EAC = (int)s11d_rope_800C7F8C;
            work->field_EB0 = 0;
            work->field_EBE = 0;
            work->field_EBC = 0;
            work->field_F74 &= ~0x2000000;
        }
    }

    work->control.step.vy /= 2;
}

void s11d_rope_800C7EC4(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        work->field_F74 |= 0x02000000;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_SnakeCurrentHealth = 0;
        if (work->object.action != 14)
        {
            GM_ConfigObjectAction(&work->object, 14, 0, 4);
        }
    }
    work->control.step.vy -= 0x20;
    if (arg1 == 8)
    {
        GM_PlayerPosition = work->control.mov;
    }
    if (arg1 == 24)
    {
        GM_GameOver();
    }
}

void s11d_rope_800C7F8C(Work *work, int arg1)
{
    GV_MSG msg;
    int    oor;

    if (arg1 == 0)
    {
        s11d_word_800D1F7E = -0x7530;
        work->control.r_sphere = -1;
        work->field_F74 |= 0x10000;
        work->control.skip_flag |= 2;
        work->field_F70 &= ~0xFF;
        if (!(work->field_F70 & 0x2000))
        {
            NewPadVibration((unsigned char *)&s11d_dword_800C327C, 1);
            NewPadVibration((unsigned char *)&s11d_dword_800C3280, 2);
            GM_SeSet2(0, 0x3F, 0x1A);
        }
        work->field_F70 |= 0x2000;
        work->target->class = 0;
        if (work->object.action != 10)
        {
            GM_ConfigObjectAction(&work->object, 10, 0, 4);
        }
        if (GM_Camera.first_person != 0)
        {
            work->field_F78 = 4;
            work->field_F70 &= ~0x1000;
            GM_Camera.first_person = 0;
        }
        work->field_7DC->type |= 0x100;
        if (work->field_EA0 != 0)
        {
            msg.address = work->field_EA0;
            msg.message[0] = 0x983F;
            msg.message[1] = 0;
            msg.message_len = 2;
            GV_SendMessage(&msg);
        }
    }

    if (work->control.mov.vx < work->field_F84 || work->field_F8C < work->control.mov.vx)
    {
        oor = 1;
    }
    else
    {
        oor = 0;
    }

    if (!oor)
    {
        work->field_EB4 = GV_NearExp8(work->field_EB4, 0);
        work->control.step.vx = work->field_EB4;
    }

    if (work->control.grounded & 1)
    {
        work->control.step.vy = 0;
        work->field_EAC = (int)s11d_rope_800C7D20;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else if (work->control.mov.vy <= s11d_word_800D1F7E)
    {
        work->field_EAC = (int)s11d_rope_800C8200;
        work->field_EB0 = 0;
        work->field_EBE = 0;
        work->field_EBC = 0;
    }
    else
    {
        work->control.turn.vx += 0x40;
        work->control.turn.vy += 0x40;
        work->control.turn.vz += 0x40;
        work->control.step.vy -= 0x80 + arg1 * 6;
        if (work->control.step.vy < -0x436)
        {
            work->control.step.vy = -0x436;
        }
        work->control.step.vy /= 2;
    }
}

void s11d_rope_800C8200(Work *work, int arg1)
{
    if (arg1 == 0)
    {
        DG_InvisibleObjs(work->object.objs);
        DG_InvisiblePrim(work->field_7DC);
        GM_GameOver();
    }
}

void s11d_rope_800C8250(Work *work)
{
    void (*state_fn)(Work *, int);

    work->control.step = DG_ZeroVector;

    s11d_rope_800C54CC(work);
    s11d_rope_800C44A4(work);
    s11d_rope_800C4648(work);
    s11d_rope_800C481C(work);
    s11d_rope_800C4574(work);
    s11d_rope_800C44F0(work);
    s11d_rope_800C5348(work);
    s11d_rope_800C48EC(work);
    s11d_rope_800C4B78(work);
    s11d_rope_800C4ECC(work);
    s11d_rope_800C45F8(work);
    s11d_rope_800C6478(work);
    s11d_rope_800C5B10(work);

    state_fn = (void (*)(Work *, int))work->field_EAC;
    state_fn(work, work->field_EB0++);

    s11d_rope_800C5E74(work);
    s11d_rope_800C502C(work);

    s11d_dword_800D1F84 = (work->field_F70 & 2) > 0;
    GM_PlayerAction = work->object.action;
    dword_800AB9D4 = work->m_ctrl.info1.frame;
    s11d_rope_800C5410();
}

void s11d_rope_800C8364(Work *work)
{
    VECTOR   out;
    MATRIX   mat;
    OBJECT  *object;
    long    *t;
    u_short  param;

    object = &work->object;

    GM_PlayerPosition = work->control.mov;
    GM_GameStatus |= STATE_MENU_OFF;
    GM_ActMotion(object);

    if (work->target->vital <= 0)
    {
        work->control.skip_flag |= CTRL_SKIP_TRAP;
    }

    param = (work->field_F74 & 0x2000000) ? (u_short)work->object.height : 0x43E;
    work->control.height = param;
    s11d_rope_800C3E50(&work->control, object, param);

    if (!(work->field_F70 & 0x2000))
    {
        DG_PutPrim(work->field_810);
        DG_PutPrim(work->field_A14);
    }
    else
    {
        work->field_810->type |= DG_PRIM_INVISIBLE;
    }

    s11d_rope_800C4274(work);

    if (work->field_F44 > 0 || work->field_F46 > 0)
    {
        ReadRotMatrix(&mat);
        work->field_F46 = GV_NearExp4(work->field_F46, work->field_F44);
        mat.t[2] += work->field_F46;
        DG_SetPos(&mat);
    }

    GM_ActObject(&work->object);
    DG_GetLightMatrix(&work->control.mov, &work->field_79C);
    GM_MoveTarget(work->target, &work->control.mov);
    s11d_rope_800C4404(work);

    work->field_7DC->world.t[0] = work->control.mov.vx;
    work->field_7DC->world.t[1] = work->control.mov.vy;
    work->field_7DC->world.t[2] = work->control.mov.vz;
    work->field_7DC->world.t[2] = work->field_F88;

    if (work->field_F88 + 0x4E2 < work->control.mov.vz)
    {
        work->field_7DC->raise = 0x3E8;
    }
    else
    {
        work->field_7DC->raise = 0xFA;
    }

    if (!(work->field_F70 & 0x2000))
    {
        s11d_rope_800C42F4(work->object.objs, &out);
        work->field_810->world.t[0] = out.vx;
        work->field_810->world.t[1] = out.vy;
        work->field_810->world.t[2] = out.vz;
        work->field_A14->world.t[0] = out.vx;
        work->field_A14->world.t[1] = out.vy;
        work->field_A14->world.t[2] = out.vz;
    }

    t = work->object.objs->objs[6].world.t;
    GM_SnakeCamera.position.vx = (u_short)t[0];
    GM_SnakeCamera.position.vy = (u_short)t[1];
    GM_SnakeCamera.position.vz = (u_short)t[2];
    GM_SnakeCamera.position.vy -= work->target->size.vy;
    GM_SnakeCamera.position.vz += 0x1F4;
    GM_SnakeCamera.rotate2 = work->control.rot;

    GM_SnakeCurrentHealth = (u_short)work->target->vital;
    if (GM_SnakeCurrentHealth < 0)
    {
        GM_SnakeCurrentHealth = 0;
    }

    s11d_rope_800C8250(work);
}

void s11d_rope_800C868C(Work *work)
{
    TortureInfoKill();

    GV_DestroyActor(work->field_800);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->object);
    GM_FreeTarget(work->target);

    GM_FreePrim(work->field_810);
    GM_FreePrim(work->field_A14);
    GM_FreePrim(work->field_7DC);

    GM_GameStatus &= ~STATE_MENU_OFF;

    if (GM_PlayerControl == &work->control)
    {
        GM_PlayerControl = NULL;
    }

    if (GM_PlayerBody == &work->object)
    {
        GM_PlayerBody = NULL;
    }

    s03b_boxall_800C9328();
}

int s11d_rope_800C879C(Work *work)
{
    TARGET *target;
    int     vital;

    work->target = target = GM_AllocTarget();
    if (target == NULL)
    {
        return -1;
    }

    GM_SetTarget(target, TARGET_FLAG, PLAYER_SIDE, &target_size);
    vital = GM_SnakeMaxHealth;
    GM_SetPowerTarget(target, POWER_DECREASE, -1, vital, 0, &DG_ZeroVector);
    GM_SnakeCurrentHealth = vital;

    return 0;
}

typedef struct _RopeData
{
    DG_PRIM *prim_00;
    SVECTOR  verts_04[64];
    DG_PRIM *prim_204;
    SVECTOR  verts_208[128];
    int      field_608[32];
    int      field_688;
    int      field_68C;
} RopeData;

int s11d_rope_800C882C(Work *work)
{
    RopeData  *rope;
    DG_PRIM   *p;
    SVECTOR   *verts;
    SVECTOR   *v2;
    DG_TEX    *tex2;
    DG_TEX    *tex;
    int        y;
    POLY_FT4  *pack;
    int        i, j, k;
    DG_PRIM   *prim;
    int        r;

    rope = (RopeData *)&work->field_810;

    p = GM_MakePrim(DG_PRIM_POLY_FT4, 0x10, work->field_814, NULL);
    prim = p;
    prim->raise = 0x5DC;
    if (prim == NULL)
    {
        return -1;
    }

    tex = DG_GetTexture(GV_StrCode(s11d_aWire_800D1DA4));
    if (tex == NULL)
    {
        return -1;
    }

    verts = work->field_814;
    for (i = 0; i < 2; i++)
    {
        y = 0x1F4;
        pack = prim->packs[i];
        for (j = 0; j < 0x10; j++)
        {
            setPolyFT4(pack);
            setRGB0(pack, 0x30, 0x30, 0x30);
            SetSemiTrans(pack, 1);
            DG_SetPacketTexture4(pack, tex);

            if (i == 0)
            {
                for (k = 0; k < 4; k++)
                {
                    verts->vz = 0;
                    verts->vy = (k & 2) ? y : y - 0x1F4;
                    verts->vx = (k & 1) ? 0x22 : -0x22;
                    verts++;
                }
                y += 0x1F4;
            }
            pack++;
        }
    }

    rope->prim_00 = prim;
    p = GM_MakePrim(DG_PRIM_POLY_FT4, 0x20, rope->verts_208, NULL);
    prim = p;

    r = 0x5DC;
    if (prim)
    {
        prim->raise = r;
    }
    else
    {
        return -1;
    }

    tex2 = DG_GetTexture(GV_StrCode(s11d_aWire_800D1DA4));
    if (tex2 == NULL)
    {
        return -1;
    }

    v2 = rope->verts_208;
    for (i = 0; i < 2; i++)
    {
        y = 0;
        pack = prim->packs[i];
        for (j = 0; j < 0x20; j++)
        {
            setPolyFT4(pack);
            setRGB0(pack, 0x30, 0x30, 0x30);
            SetSemiTrans(pack, 1);
            DG_SetPacketTexture4(pack, tex2);

            if (i == 0)
            {
                for (k = 0; k < 4; k++)
                {
                    v2->vz = 0;
                    v2->vy = (k & 2) ? y - 0x1F4 : y;
                    v2->vx = (k & 1) ? 0x22 : -0x22;
                    v2++;
                }
                y -= 0x1F4;
            }
            pack++;
        }
    }

    for (i = 0x1F; i >= 0; i--)
    {
        rope->field_608[i] = 0;
    }
    rope->prim_204 = prim;
    rope->field_68C = 0;
    rope->field_688 = 0;
    return 0;
}

void s11d_rope_800C8C04(Work *work)
{
    int *cluster1;
    int *cluster2;

    s11d_rope_800C5538(work);

    cluster1 = &work->field_EC8;
    cluster2 = &work->field_F04;

    cluster1[6]  = 0;                           /* field_EE0 */
    cluster1[5]  = 0;                           /* field_EDC */
    cluster2[6]  = 0;                           /* field_F1C */
    cluster2[5]  = 0;                           /* field_F18 */
    cluster1[3]  = 0x18;                        /* field_ED4 */
    cluster2[3]  = 0x40;                        /* field_F10 */
    cluster1[12] = work->field_F94;             /* field_EF8 */
    cluster2[12] = work->field_F98;             /* field_F34 */
    cluster1[13] = (int)&work->control.mov;     /* field_EFC */
    cluster2[13] = (int)&work->control.mov.vz;  /* field_F38 */
    cluster1[14] = (int)&work->control.turn.vz; /* field_F00 */
    cluster2[14] = (int)&work->control.turn.vx; /* field_F3C */
}

int s11d_rope_800C8C88(Work *work)
{
    DG_PRIM  *prim;
    DG_TEX   *tex;
    int       i;
    int       j;
    POLY_FT4 *packs;
    SVECTOR  *vert;
    int       x;
    int       offx;
    int       offy;
    int       width;
    int       height;
    int       raise;

    raise = 250;

    prim = GM_MakePrim(DG_PRIM_POLY_FT4, 1, work->field_7E0, NULL);
    if (prim == NULL)
    {
        return -1;
    }

    prim->raise = raise;

    tex = DG_GetTexture(GV_StrCode(s11d_aShadow_800D1DAC));
    if (tex == NULL)
    {
        return -1;
    }

    for (i = 0; i < 2; i++)
    {
        packs = prim->packs[i];
        for (j = 0; j < 1; j++, packs++)
        {
            setPolyFT4(packs);
            SetSemiTrans(packs, 1);
            setRGB0(packs, 0x48, 0x48, 0x48);

            offx = tex->off_x;
            width = tex->w;
            packs->u0 = packs->u2 = offx;
            packs->u1 = packs->u3 = width + offx;

            height = tex->h + 1;
            offy = tex->off_y;
            packs->v0 = packs->v1 = offy + height * j;
            packs->v2 = packs->v3 = offy + height * (j + 1) - 1;

            packs->tpage = tex->tpage;
            packs->clut = tex->clut;
        }
    }

    vert = work->field_7E0;
    x = -0x2BC;
    for (i = 0; i < 1; i++, x += 0x1F4)
    {
        vert[0].vx = -0x190; vert[0].vy = x;         vert[0].vz = 0;
        vert[1].vx = 0x190;  vert[1].vy = x;         vert[1].vz = 0;
        vert[2].vx = -0x190; vert[2].vy = x + 0x5DC; vert[2].vz = 0;
        vert[3].vx = 0x190;  vert[3].vy = x + 0x5DC; vert[3].vz = 0;
        vert += 4;
    }

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            prim->world.m[i][j] = (i == j) ? 0x1000 : 0;
        }
    }

    work->field_7DC = prim;
    return 0;
}

void s11d_rope_800C8EE4(Work *work)
{
    short  *base = (short *)&work->field_F84;
    u_char *param;

    param = GCL_GetOption('a');
    if (param)
    {
        GCL_StrToSV(param, &base[4]);
    }
    else
    {
        base[4] = 0x1770;
        base[5] = 0x6590;
    }
    s11d_word_800D1F7C = base[5];
    s11d_word_800D1F80 = base[4];

    param = GCL_GetOption('i');
    if (param)
    {
        GCL_StrToSV(param, base);
    }
    else
    {
        base[0] = -0x1B58;
        base[1] = -0x30D4;
        base[2] = 0;
    }
    s11d_word_800D1F7E = base[1];
    s11d_word_800D1F82 = base[0];

    param = GCL_GetOption('r');
    if (param)
    {
        GCL_StrToSV(param, (short *)&base[8]);
    }
    else
    {
        base[8] = -0xBB8;
        base[9] = 0x7530;
        base[10] = 0x258;
    }
}

int s11d_rope_800C8FDC(Work *work)
{
    int      i;
    int      j;
    SVECTOR *p1;
    int     *p2;

    i = 0;
    j = 0;

    if (GCL_GetOption('c'))
    {
        p1 = work->field_FE4;
        while (GCL_NextStr())
        {
            if (j == 16)
            {
                break;
            }
            GCL_StrToSV(GCL_NextStr(), (short *)p1);
            p1++;
            j++;
        }
    }

    if (GCL_GetOption('h'))
    {
        u_char *param;
        p2 = work->field_FA4;
        while ((param = GCL_NextStr()))
        {
            if (i == 16)
            {
                break;
            }
            *p2 = GCL_StrToInt(param);
            p2++;
            i++;
        }
    }

    work->field_F9C = j;
    work->field_FA0 = 0;
    return 0;
}

void s11d_rope_800C90BC(Work *work)
{
    int  *p;
    int   i;
    u_char *param;

    if (!GCL_GetOption('w'))
    {
        return;
    }

    i = 0;
    p = work->field_107C;
    while ((param = GCL_NextStr()))
    {
        if (i == 3)
        {
            return;
        }
        *p = GCL_StrToInt(param);
        p++;
        i++;
    }
}

void s11d_rope_800C9134(Work *work)
{
    int  *p;
    int   i;
    u_char *param;

    if (!GCL_GetOption('v'))
    {
        return;
    }

    i = 0;
    p = work->field_1088;
    while ((param = GCL_NextStr()))
    {
        if (i == 4)
        {
            return;
        }
        *p = GCL_StrToInt(param);
        p++;
        i++;
    }
}

int s11d_rope_800C91AC(Work *work, int arg1, int arg2)
{
    SVECTOR  indices;
    CONTROL *control;
    OBJECT  *object;
    char    *str;

    control = &work->control;
    work->pad = &GV_PadData[2];

    if (GM_InitControl(control, arg1, arg2) < 0)
    {
        return -1;
    }

    str = GCL_GetOption('p');
    GM_ConfigControlString(control, str, GCL_GetOption('d'));
    GM_ConfigControlHazard(control, 0, 0x1C2, 0x1C2);
    work->field_F44 = 0x1C2;
    control->seg_flag = 1;
    GM_ConfigControlAttribute(control, 1);
    GM_ConfigControlTrapCheck(control);
    GM_PlayerControl = control;
    GM_PlayerPosition = control->mov;

    object = &work->object;
    GM_InitObject(object, GV_StrCode(s11d_aSnake_800D1DB4), 0x2D,
                  GV_StrCode(s11d_aSned_800D1DBC));
    GM_ConfigObjectJoint(object);
    GM_ConfigMotionControl(object, &work->m_ctrl, GV_StrCode(s11d_aSned_800D1DBC),
                           work->m_segs1, work->m_segs2, control, work->rots);
    GM_ConfigObjectLight(object, &work->field_79C);
    GM_ConfigObjectAction(object, 0, 0, 0);
    work->object.objs->objs[0].raise = 0x1F4;
    work->object.objs->objs[1].raise = 0x1F4;

    if (s11d_rope_800C879C(work) < 0)
    {
        return -1;
    }
    if (s11d_rope_800C882C(work) < 0)
    {
        return -1;
    }
    if (s11d_rope_800C8C88(work) < 0)
    {
        return -1;
    }

    if (s11d_rope_800C8FDC(work) < 0)
    {
        return -1;
    }

    s11d_rope_800C8EE4(work);
    s11d_rope_800C90BC(work);
    s11d_rope_800C9134(work);

    if (GCL_GetOption('n'))
    {
        work->field_EA0 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->field_EA0 = 0;
    }

    if (GCL_GetOption('e'))
    {
        work->field_1078 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->field_1078 = -1;
    }

    GM_PlayerBody = object;
    work->field_EAC = (int)s11d_rope_800C6544;
    work->field_EB0 = 0;
    work->field_EB8 = 0;
    work->field_EB4 = 0;
    work->field_EBE = 0;
    work->field_EBC = 0;
    s11d_rope_800C8C04(work);

    work->field_F50 = DG_ZeroVector;
    work->field_808 = work->control.mov;
    work->field_F40 = 0x2710;
    work->field_F44 = 0x1C2;
    work->field_F4C = -1;
    work->field_F48 = 0;
    work->field_F70 = 0;
    work->field_F74 = 0;
    work->field_F78 = 0;
    work->field_F7C = 0;
    work->field_F60 = 0;
    work->field_F64 = 0;
    work->field_F68 = 0;

    indices.vx = 0;
    indices.vy = 6;
    indices.vz = 0xC;
    indices.pad = 0xF;
    work->field_800 = NewShadow(control, object, indices);
    if (work->field_800 == NULL)
    {
        return -1;
    }

    s11d_dword_800D1F84 = 0;
    GM_GameStatus |= PLAYER_PAD_OFF;
    return 0;
}

void *NewRope(int name, int where)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work == NULL)
    {
        return NULL;
    }

    GV_SetNamedActor(work, s11d_rope_800C8364, s11d_rope_800C868C, "rope.c");

    if (s11d_rope_800C91AC(work, name, where) < 0)
    {
        GV_DestroyActor(work);
        return NULL;
    }

    return (void *)work;
}
