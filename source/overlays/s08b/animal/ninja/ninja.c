#include "overlays/s08b/animal/ninja/ninja.h"

const char s08b_aNjafist_800E3740[] = "nja_fist";
const char s08b_aNjab_800E374C[] = "nja_08b";
const char s08b_aKatana_800E3754[] = "katana";
const char s08b_aShadow_800E375C[] = "shadow";
const char s08b_aErrerrerrsoundbuffover_800E3764[] = "Err Err Err Sound Buff Over !!\n";
const char s08b_aNumd_800E3784[] = "@@@@ num=%d \n";
const char s08b_aPunchdamaged_800E3794[] = " punch damage=%d \n";
const char s08b_aKickdamaged_800E37A8[] = " kick damage=%d \n";
const char s08b_aSlashdamaged_800E37BC[] = " slash damage=%d \n";
const char s08b_aJumpdamaged_800E37D0[] = " jump damage=%d \n";
const char s08b_aEledamaged_800E37E4[] = " ele damage=%d \n";
const char s08b_aNinjac_800E37F8[] = "ninja.c";

void s08b_ninja_800C811C(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & 8)
    {
        GV_AddVec3(&target->offset, &work->control.step, &work->control.step);
        target->damaged &= 0xFFF7;
    }
}

int s08b_ninja_800C8170(void)
{
    HZD_EVT *evt = &GM_PlayerControl->evt;
    int      i;

    for (i = 0; i < evt->n_inside; i++)
    {
        if (evt->inside[i] == 0xFFC0)
        {
            return 1;
        }
    }

    return 0;
}

void s08b_ninja_800C81C8(Work *work)
{
    if (work->field_1B24 == 0)
    {
        if (s08b_ninja_800C8170() && (GM_PlayerStatus & PLAYER_CHECK_WALL) &&
            GM_NoisePower == 0x64)
        {
            work->field_1B24 = 0x5A;
        }
    }
    else if (work->field_1B24 == 0x4B)
    {
        GM_SeSet((SVECTOR *)&work->control, 0x8F);
    }

    work->field_1B24--;
    if (work->field_1B24 < 0)
    {
        work->field_1B24 = 0;
    }
}

void s08b_ninja_800C8264(Work *work) // Act
{
    CONTROL *c = &work->control;

    s08b_ninja_800C811C(work);

    GM_ActControl(c);
    GM_ActObject2(&work->body);

    DG_GetLightMatrix2((SVECTOR *)c, work->light);

    s08b_bunsin2_800CDB10(work);

    if (work->field_7D8 == 0)
    {
        GM_MoveTarget(work->target, (SVECTOR *)&work->control);
        GM_PushTarget(work->target);
    }

    work->field_19D8++;

    if (work->field_7D8 == 0)
    {
        if (work->field_19E4 < 0)
        {
            work->field_19E4 = 0;
        }

        if (work->field_19E4 < s08b_dword_800C338C)
        {
            s08b_dword_800C338C--;
        }

        MENU_DrawBar(16, 28, s08b_dword_800C338C << 2, work->field_19E4 << 2, (MENU_BAR_CONF *)&s08b_dword_800C3380);
    }

    s08b_ninja_800C81C8(work);
}

void s08b_ninja_800C8354(Work *work)
{
    TARGET *t = work->target;

    GM_SetTarget(t, 0x1F, 2, (SVECTOR *)&s08b_dword_800C3390);
    GM_SetPowerTarget(t, 1, -1, 0xFF, 0xFF, (SVECTOR *)&s08b_dword_800C3398);
    GM_SetCaptureTarget(t, -1, 0xFF, (int *)0, (SVECTOR *)0);
}

int s08b_ninja_800C83CC(Work *work, int name, int where)
{
    CONTROL *control;
    OBJECT  *body;
    OBJECT  *weapon;
    char    *mov;
    int      body_name;

    control = &work->control;
    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }

    mov = GCL_GetOption('p');
    GM_ConfigControlString(control, mov, GCL_GetOption('d'));
    GM_ConfigControlAttribute(control, 5);
    control->seg_flag = 2;
    GM_ConfigControlInterp(control, 4);

    body = &work->body;
    body_name = GV_StrCode(s08b_aNjafist_800E3740);
    GM_InitObject(body, body_name, 0x32D, GV_StrCode(s08b_aNjab_800E374C));
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, GV_StrCode(s08b_aNjab_800E374C),
                           work->m_segs1, work->m_segs2, control, work->rots);
    GM_ConfigObjectLight(body, work->light);

    weapon = &work->weapon;
    GM_InitObject(weapon, GV_StrCode(s08b_aKatana_800E3754), 0x6D, 0);
    GM_ConfigObjectLight(weapon, work->light);
    GM_ConfigObjectRoot(weapon, body, 4);

    work->field_1A20 = NewBunsin2(body, 4, &work->field_19FC);
    work->field_1A24 = NewBunsin2(body, 8, &work->field_19FC);
    work->field_19FC = 0;
    return 0;
}

int s08b_ninja_800C8558(Work *work)
{
    HZD_DEF    *hzd;
    HZD_PAT    *route;
    HZD_PTP    *point;
    NinjaClone *clone;
    int         n_routes;
    int         n_points;
    int         i;
    int         j;

    hzd = work->control.map->hzd->def;
    n_routes = hzd->n_routes;
    route = hzd->routes;
    clone = work->clones;

    if (n_routes >= 17)
    {
        return -1;
    }

    work->field_1960 = n_routes;

    for (i = 0; i < n_routes; clone++, i++, route++)
    {
        n_points = route->n_points;
        clone->field_0 = n_points;

        if ((unsigned int)(n_points - 1) >= 32)
        {
            return -1;
        }

        point = route->points;

        for (j = 0; j < clone->field_0; point++, j++)
        {
            clone->field_4[j].vx = point->x;
            clone->field_4[j].vy = point->y;
            clone->field_4[j].vz = point->z;
            clone->field_4[j].pad = point->command;
        }
    }

    return 0;
}
static inline void SetShadowVertex(SVECTOR *vec, short x, short y, short z)
{
    vec->vx = x;
    vec->vy = y;
    vec->vz = z;
}

int s08b_ninja_800C8624(Work *work)
{
    DG_PRIM *prim;
    DG_TEX *tex;
    POLY_FT4 *poly;
    int i;

    SetShadowVertex(&work->field_1A60[0], -500, 0, -500);
    SetShadowVertex(&work->field_1A60[1], 500, 0, -500);
    SetShadowVertex(&work->field_1A60[2], -500, 0, 500);
    SetShadowVertex(&work->field_1A60[3], 500, 0, 500);
    prim = GM_MakePrim(DG_PRIM_POLY_FT4, 1, work->field_1A60, NULL);
    work->field_1A80 = prim;
    if (!prim)
    {
        return -1;
    }
    tex = DG_GetTexture(GV_StrCode(s08b_aShadow_800E375C));
    if (!tex)
    {
        return -1;
    }
    for (i = 0; i < 2; i++)
    {
        poly = prim->packs[i];
        setPolyFT4(poly);
        setSemiTrans(poly, 1);
        setRGB0(poly, 52, 52, 52);
        DG_SetPacketTexture4(poly, tex);
    }
    s08b_bunsin2_800CD914(work, 2);
    return 0;
}


void s08b_ninja_800C8798(Work *work) // Die
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreeObject(&work->weapon);
    GM_FreeHomingTarget(work->field_910);
    GV_DestroyActorQuick(work->field_1A20);
    GV_DestroyActorQuick(work->field_1A24);

    if (work->field_19BC != NULL)
    {
        GV_DestroyActorQuick(work->field_19BC);
    }

    if (work->field_7D8 == 0)
    {
        GM_FreeTarget(work->target);
        GM_FreePrim(work->field_1A80);
    }
}

extern int s08b_dword_800E4314;
extern void s08b_ninja_800C800C(void);

void s08b_ninja_800C8848(Work *work)
{
    s08b_dword_800E4314 = (int)&work->control;
    s08b_dword_800E4318 = (int)&work->field_19EC;
    s08b_dword_800E431C = (char *)work;
    s08b_dword_800E4320 = 0;
    GM_SetCameraCallbackFunc(1, s08b_ninja_800C800C);

    GM_Camera.interp_mode = 2;
    GM_Camera.interp = 0;
    GM_Camera.rotate.vx = 640;
    GM_Camera.rotate.vy = 2048;
    GM_Camera.rotate.vz = 0;
    GM_Camera.track = 4000;
    GM_Camera.type = 0;
    GM_Camera.bound[1][0].vx = -8830;
    GM_Camera.bound[1][0].vy = -30000;
    GM_Camera.bound[1][0].vz = -30000;
    GM_Camera.bound[0][0].vx = 4115;
    GM_Camera.bound[0][0].vy = 30000;
    GM_Camera.bound[0][0].vz = 6315;
    GM_Camera.limit[1][0].vx = -8830;
    GM_Camera.limit[1][0].vy = -8830;
    GM_Camera.limit[1][0].vz = -8830;
    GM_Camera.limit[0][0].vx = 4115;
    GM_Camera.limit[0][0].vy = 30000;
    GM_Camera.limit[0][0].vz = 5415;
    GM_Camera.flag |= 2;
    work->field_19EC = 1;
}


int s08b_ninja_800C8930(char *unused, int *out)
{
    int   count = 0;
    char *s;

    (void)unused;
    while ((s = GCL_NextStr()) != NULL)
    {
        *out = GCL_StrToInt(s);
        out++;
        count++;
    }
    return count;
}

int s08b_ninja_800C8988(Work *work)
{
    char *opt = GCL_GetOption('v');

    if (opt == NULL)
    {
        return 0;
    }
    if (s08b_ninja_800C8930(opt, work->field_1A98) < 0x23)
    {
        return 0;
    }
    fprintf(0, s08b_aErrerrerrsoundbuffover_800E3764);
    return -1;
}

int s08b_ninja_800C89E8(char *unused, char *out)
{
    int   count = 0;
    char *s;

    (void)unused;
    while ((s = GCL_NextStr()) != NULL)
    {
        *out = GCL_StrToInt(s);
        out++;
        count++;
    }
    return count;
}

int s08b_ninja_800C8A40(Work *work)
{
    char  *opt;
    int    difficulty;

    difficulty = GM_DifficultyFlag;
    if (difficulty == DIFFICULTY_NORMAL)
    {
        work->field_1B2C = 3;
        work->field_1B2D = 6;
        work->field_1B2E = 0xC8;
        work->field_1B2F = 0x50;
        work->field_1B30 = 0xC8;
        work->field_1B31 = 0x96;
    }
    else
    {
        if (difficulty > DIFFICULTY_EASY)
        {
            if (difficulty < 4)
            {
                work->field_1B2C = 3;
                work->field_1B2D = 6;
                work->field_1B2E = 0xFF;
                work->field_1B2F = 0x64;
                work->field_1B30 = 0xFF;
                work->field_1B31 = 0x96;
                goto difficulty_done;
            }
        }

        work->field_1B2C = 4;
        work->field_1B2D = 8;
        work->field_1B2E = 0xA2;
        work->field_1B2F = 0x32;
        work->field_1B30 = 0x80;
        work->field_1B31 = 0x32;
    }

difficulty_done:
    opt = GCL_GetOption('y');
    if (opt != NULL)
    {
        int count;

        count = s08b_ninja_800C89E8(opt, (char *)&work->field_1B2C);
        printf(s08b_aNumd_800E3784, count);
        if (count != 2)
        {
            goto error;
        }
    }
    printf(s08b_aPunchdamaged_800E3794, work->field_1B2C);
    printf(s08b_aKickdamaged_800E37A8, work->field_1B2D);

    opt = GCL_GetOption('z');
    if (opt != NULL)
    {
        int count;

        count = s08b_ninja_800C89E8(opt, (char *)&work->field_1B2E);
        printf(s08b_aNumd_800E3784, count);
        if (count == 4)
        {
            goto output;
        }
        goto error;
    }

    goto output;

error:
    fprintf(0, s08b_aErrerrerrsoundbuffover_800E3764);
    return -1;

output:
    printf(s08b_aSlashdamaged_800E37BC, work->field_1B2E);
    printf(s08b_aNumd_800E3784 + 0x10, work->field_1B2F);
    printf(s08b_aJumpdamaged_800E37D0, work->field_1B30);
    printf(s08b_aEledamaged_800E37E4, work->field_1B31);
    return 0;
}

int s08b_ninja_800C8BE8(Work *work, int name, int where)
{
    SVECTOR vec1;
    SVECTOR vec2;

    if (s08b_ninja_800C83CC(work, name, where) < 0)
    {
        return -1;
    }
    if (s08b_ninja_800C8558(work) < 0)
    {
        return -1;
    }
    if (s08b_ninja_800C8988(work) < 0)
    {
        return -1;
    }
    if (s08b_ninja_800C8A40(work) < 0)
    {
        return -1;
    }

    if (work->field_7D8 == 0)
    {
        work->target = GM_AllocTarget();
        if (work->target == NULL)
        {
            return -1;
        }
        s08b_ninja_800C8354(work);
        s08b_ninja_800C8624(work);
        s08b_ninja_800C8848(work);
    }

    work->field_910 = GM_AllocHomingTarget(&work->body.objs->objs[6].world,
                                           &work->control);
    GM_ConfigMotionAdjust(&work->body, work->adjust);

    vec1.vx = 0;
    vec1.vy = -0x41;
    vec1.vz = -0x373;
    vec2.vx = 0;
    vec2.vy = -0x41;
    vec2.vz = -0x2D;
    NewKatana(&work->body.objs->objs[4].world, &vec1, &vec2,
              &work->field_19F8);
    NewTenmetu(&work->body.objs->objs[6].world, &work->field_19F4);
    s08b_bunsin2_800CD914(work, 1);
    work->control.mov = work->clones[0].field_4[0];
    work->control.mov.vx = -0x1D65;
    work->control.mov.vz = -0x80F;
    work->field_1964 = 0;
    work->field_1966 = 0;
    work->field_199C = 0;
    work->field_19A0 = 0;
    work->field_1994 = NULL;
    work->field_1998 = 0;
    work->field_19BC = NULL;
    work->field_19C0 = 0;
    if (work->field_7D8 == 0)
    {
        work->field_19C4 = 0;
    }
    else
    {
        work->field_19C4 = 5;
    }
    work->field_19E4 = 0xFF;
    work->field_19C8 = 0;
    work->field_19CC = 0;
    work->field_19D0 = 0;
    work->field_19D8 = 0;
    work->field_19DC = 0;
    work->field_19B8 = 1;
    work->field_1A3C = 0;
    work->field_8C0 = 0;
    work->field_19F0 = 0;
    work->field_1A84 = DG_ZeroVector;
    work->field_19F8 = 1;
    work->field_1B24 = 0;
    work->field_1A14 = 0;
    return 0;
}

void *NewNinjaBoss(int name, int where)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, s08b_ninja_800C8264, s08b_ninja_800C8798, s08b_aNinjac_800E37F8);

        if (GCL_GetOption('e'))
        {
            work->field_1A8C = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->field_1A8C = -1;
        }
        if (GCL_GetOption('w'))
        {
            work->field_1A90 = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->field_1A90 = -1;
        }
        if (GCL_GetOption('b'))
        {
            work->field_1A94 = GCL_StrToInt(GCL_NextStr());
        }
        else
        {
            work->field_1A94 = -1;
        }

        work->field_7D8 = 0;

        if (s08b_ninja_800C8BE8(work, name, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }

        s08b_dword_800E4340 = 0;
        s08b_dword_800E4334[0] = 1;
        s08b_dword_800E4334[1] = 0;
        s08b_dword_800E4334[2] = 0;
    }
    return (void *)work;
}

int Bunsin2_800C8F04()
{
    return 0;
}

void s08b_bunsin2_800C8F0C(Work *work)
{
    MATRIX world;

    world = DG_ZeroMatrix;
    world.t[0] = work->control.mov.vx;
    world.t[1] = 20;
    world.t[2] = work->control.mov.vz;

    switch (GM_DifficultyFlag)
    {
    case 1:
        NewWindcrcl_800CF784(&world, 200, 100, 300, 10);
        break;
    case 2:
    case 3:
        NewWindcrcl_800CF784(&world, 200, 100, 400, 10);
        break;
    default:
        NewWindcrcl_800CF784(&world, 200, 100, 200, 10);
        break;
    }
}
void s08b_bunsin2_800C8FF8(Work *work)
{
    MATRIX world;

    world = DG_ZeroMatrix;
    world.t[0] = work->control.mov.vx;
    world.t[1] = 20;
    world.t[2] = work->control.mov.vz;
    NewWindcrcl_800CF784(&world, 200, 100, 200, 10);
}
void s08b_bunsin2_800C908C(Work *work)
{
    MATRIX world;

    world = DG_ZeroMatrix;
    world.t[0] = work->control.mov.vx;
    world.t[1] = 20;
    world.t[2] = work->control.mov.vz;
    NewWindcrcl_800CF784(&world, 400, 400, 400, 10);
}
void s08b_bunsin2_800C9F74(Work *work, int time);
void s08b_bunsin2_800CA11C(Work *work, int time);
void s08b_bunsin2_800CA298(Work *work, int time);
void s08b_bunsin2_800CA414(Work *work, int time);
void s08b_bunsin2_800CA5D8(Work *work, int time);
void s08b_bunsin2_800CA858(Work *work, int time);
void s08b_bunsin2_800CAA78(Work *work, int arg);
void s08b_bunsin2_800CAB50(Work *work, int skip_action);
void s08b_bunsin2_800CAC3C(Work *work, int arg);
void s08b_bunsin2_800CAE14(Work *work, int time);
void s08b_bunsin2_800CB52C(Work *work, int time);
void s08b_bunsin2_800CB7A0(Work *work, int time);
void s08b_bunsin2_800CB914(Work *work, int time);
void s08b_bunsin2_800CBAA4(Work *work, int time);
void s08b_bunsin2_800CBCEC(Work *work, int arg1);
void s08b_bunsin2_800CBE30(Work *work, int time);
void s08b_bunsin2_800CC080(Work *work, int time);
void s08b_bunsin2_800CC2F8(Work *work, int arg1);
void s08b_bunsin2_800CC434(Work *work, int time);
void s08b_bunsin2_800CAD28(Work *work, int action);
void s08b_bunsin2_800CAF6C(Work *work, int skip_action);
void s08b_bunsin2_800CAFF8(Work *work, int skip_action);
void s08b_bunsin2_800CB0A8(Work *work, int skip_action);
void s08b_bunsin2_800CCA4C(Work *work, int arg);
void s08b_bunsin2_800CB158(Work *work, int skip_action);
void s08b_bunsin2_800CB210(Work *work, int skip_action);
void s08b_bunsin2_800CB2AC(Work *work, int arg);
void s08b_bunsin2_800CB444(Work *work, int time);
void s08b_bunsin2_800CB38C(Work *work, int skip_action);

static inline void SetNinjaActionMode(Work *work, NinjaFunc mode)
{
    work->field_1994 = mode;
    work->field_199C = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

int s08b_bunsin2_800C9120(Work *work)
{
    switch (work->field_19B0)
    {
    case 1:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800C9F74);
        return 1;
    case 2:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CA11C);
        return 1;
    case 3:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CA298);
        return 1;
    case 4:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CA414);
        return 1;
    case 5:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CA5D8);
        return 1;
    case 6:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CA858);
        return 1;
    case 7:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CAA78);
        return 1;
    case 8:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CAB50);
        return 1;
    case 9:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CAC3C);
        return 1;
    case 21:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CAD28);
        return 1;
    case 10:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CAE14);
        return 1;
    case 22:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CAF6C);
        return 1;
    case 23:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CAFF8);
        return 1;
    case 24:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB0A8);
        return 1;
    case 12:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB52C);
        return 1;
    case 13:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB7A0);
        return 1;
    case 14:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB914);
        return 1;
    case 15:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CBAA4);
        return 1;
    case 16:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CBCEC);
        return 1;
    case 17:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CBE30);
        return 1;
    case 18:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC080);
        return 1;
    case 19:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC2F8);
        return 1;
    case 20:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC434);
        return 1;
    case 25:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CCA4C);
        return 1;
    case 26:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB158);
        return 1;
    case 27:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB210);
        return 1;
    case 28:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB2AC);
        return 1;
    case 29:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB444);
        return 1;
    case 30:
        SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CB38C);
        return 1;
    }
    return 0;
}

const char s08b_aWeaponxxamodexx_800E3878[] = "WEAPON=0x%x a_mode=0x%x \n";
const SVECTOR s08b_dword_800E3894 = { -200, 200, 200, 0 };
const SVECTOR s08b_dword_800E389C = { -200, -500, 400, 0 };
const SVECTOR s08b_dword_800E38A4 = { 0, -500, 0, 0 };
const SVECTOR s08b_dword_800E38AC = { 500, 400, 800, 0 };
const SVECTOR s08b_dword_800E38B4 = { 3000, 2000, 3000, 0 };
const SVECTOR s08b_dword_800E38BC = { 1000, 2000, 1000, 0 };
const SVECTOR s08b_dword_800E38C4 = { 1500, 2000, 1500, 0 };
const SVECTOR s08b_dword_800E38CC = { 2000, 2000, 2000, 0 };
const SVECTOR s08b_dword_800E38D4 = { 5, 0, 50, 0 };
const char s08b_dword_800E38DC[] = {0x0, 0x0, 0x0, 0x0};



void s08b_bunsin2_800CC578(Work *work, int arg1);
void s08b_bunsin2_800CC71C(Work *work, int skip_action);
void s08b_bunsin2_800CCAF0(Work *work, int arg1);
void s08b_bunsin2_800CC90C(Work *work, int arg1);
void s08b_bunsin2_800CC7EC(Work *work, int arg1);

int s08b_bunsin2_800C933C(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        fprintf(1, s08b_aWeaponxxamodexx_800E3878, GM_CurrentWeaponId, target->a_mode);
        switch (target->a_mode)
        {
        case 3:
            target->force = DG_ZeroVector;
            SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC578);
            break;
        case 4:
            SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC71C);
            break;
        case 1:
            target->force = DG_ZeroVector;
            if (work->field_1A08)
            {
                SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC578);
            }
            else
            {
                SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CCAF0);
            }
            break;
        case 2:
            if (work->field_1A08)
            {
                SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC71C);
            }
            else
            {
                work->field_19F0 = 30;
                SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800C9B38);
            }
            break;
        }
        target->damage = 0;
        target->damaged = 0;
        return 1;
    }
    if (target->damaged & TARGET_CAPTURE)
    {
        if (target->a_mode == 36)
        {
            if (work->field_1A08)
            {
                SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC90C);
            }
            else
            {
                SetNinjaActionMode(work, (NinjaFunc)s08b_bunsin2_800CC7EC);
            }
        }
        else
        {
            target->captured = 0;
        }
        target->damaged = 0;
        return 1;
    }
    return 0;
}

int s08b_bunsin2_800C933C(Work *work);

int s08b_bunsin2_800C9514(Work *work)
{
    TARGET *target = work->target;

    if (target->damaged & TARGET_POWER)
    {
        target->damage = 0;
        target->damaged = 0;
        return target->a_mode;
    }

    return -1;
}

int s08b_bunsin2_800C9548(Work *work)
{
    if (s08b_bunsin2_800C933C(work))
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }
    return 0;
}

int s08b_bunsin2_800C9588(Work *work, int mode)
{
    SVECTOR vec;
    SVECTOR punch1 = s08b_dword_800E3894;
    SVECTOR punch2 = s08b_dword_800E389C;
    SVECTOR kick = s08b_dword_800E38A4;
    SVECTOR origin = {0, 0, 0, 0};
    SVECTOR size = s08b_dword_800E38AC;
    SVECTOR large = s08b_dword_800E38B4;
    SVECTOR easy = s08b_dword_800E38BC;
    SVECTOR normal = s08b_dword_800E38C4;
    SVECTOR hard = s08b_dword_800E38CC;
    SVECTOR force = s08b_dword_800E38D4;
    TARGET *target;

    if (work->field_7D8)
    {
        return 0;
    }
    DG_SetPos2(&work->control.mov, &work->control.rot);
    target = &work->punch;
    if (mode == 5)
    {
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &large);
    }
    else if (mode == 6)
    {
        switch (GM_DifficultyFlag)
        {
        case 1:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &normal);
            break;
        case 2:
        case 3:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &hard);
            break;
        default:
            GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &easy);
            break;
        }
    }
    else
    {
        GM_SetTarget(target, TARGET_POWER, ENEMY_SIDE, &size);
    }
    DG_RotVector(&force, &vec, 1);
    switch (mode)
    {
    case 0:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->field_1B2E, 1, &vec);
        DG_PutVector(&punch1, &vec, 1);
        break;
    case 1:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->field_1B2E, 1, &vec);
        DG_PutVector(&punch2, &vec, 1);
        break;
    case 2:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->field_1B30, 1, &vec);
        DG_PutVector(&kick, &vec, 1);
        break;
    case 3:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->field_1B2F, 1, &vec);
        DG_PutVector(&punch1, &vec, 1);
        break;
    case 4:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->field_1B2F, 1, &vec);
        DG_PutVector(&punch2, &vec, 1);
        break;
    case 5:
    case 6:
        GM_SetPowerTarget(target, POWER_ONCE, 2, work->field_1B31, 1, &vec);
        DG_PutVector(&origin, &vec, 1);
        break;
    default:
        GM_SetPowerTarget(target, POWER_ONCE, 2, 5, 1, &vec);
        DG_PutVector(&punch2, &vec, 1);
        break;
    }
    GM_MoveTarget(target, &vec);
    return GM_PowerTarget(target);
}

int s08b_bunsin2_800C9978(OBJECT *body)
{
    int r;

    if ((GV_Time & 7) == 0)
    {
        r = GV_RandU(8);

        switch (r)
        {
        case 0:
            NewPlasma_800CD1A4(body, 3, 1, 4, 0, 1000);
            return 1;

        case 1:
            NewPlasma_800CD1A4(body, 5, 6, 4, 0, 1000);
            return 1;

        case 2:
            NewPlasma_800CD1A4(body, 7, 8, 4, 0, 1000);
            break;

        case 3:
            NewPlasma_800CD1A4(body, 8, 9, 4, 0, 1000);
            break;

        case 4:
            NewPlasma_800CD1A4(body, 0, 5, 4, 0, 1000);
            break;

        case 5:
        case 6:
        case 7:
            break;
        }
    }

    return 0;
}

int s08b_bunsin2_800C9A58(OBJECT *body)
{
    if ((GV_Time & 3) == 0)
    {
        NewPlasma_800CD1A4(body, 6, 0, 4, 4, 1000);
        NewPlasma_800CD1A4(body, 1, 9, 4, 4, 1000);
        NewPlasma_800CD1A4(body, 5, 4, 4, 4, 1000);
        NewPlasma_800CD1A4(body, 0, 0xF, 4, 4, 1000);
        NewPlasma_800CD1A4(body, 0xA, 0xC, 4, 4, 1000);
        return 1;
    }

    return 0;
}

const char s08b_aJumpfctrlturnvyd_800E3920[] = " jumpf ctrl turn vy =%d \n";
const char s08b_dword_800E393C[] = "Punch Damage life = %d combo %d\n";

void s08b_bunsin2_800C9B38(Work *work, int arg)
{
    work->target->class |= 0x1F;

    if (arg == 0)
    {
        *(volatile int *)&work->field_19A4 = 0;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33A0)[0], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            GM_ConfigObjectOverride(&work->body, ((short *)&s08b_dword_800C33A0)[0], 0, 4, 0);
            work->field_1998 = 0;
            work->field_19A0 = 0;
        }
        else
        {
            if (work->field_19B4 < 0)
            {
                return;
            }
            work->field_1994 = s08b_bunsin2_800C9C74;
            work->field_199C = 0;
        }
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
int s08b_bunsin2_800C9BF8(SVECTOR *position)
{
    if ((unsigned short)(position->vx - 5001) < 749)
    {
        if (position->vz < -499)
        {
            goto second_region;
        }
        if (position->vz < 6000)
        {
            return 1;
        }
    }

second_region:
    if ((unsigned short)(position->vx + 3249) < 5749)
    {
        if (position->vz < -249)
        {
            goto outside;
        }
        if (position->vz < 250)
        {
            return 1;
        }
    }

outside:
    return 0;
}
extern int s08b_dword_800C33A4;
extern int s08b_dword_800C33A8;
extern int s08b_dword_800C33AC;
extern int s08b_dword_800C33C8;

#ifdef MGS_PC_PORT
static const short s08b_pc_action_tbl[40] = {
    0x0000, 0x0002, 0x0012, 0x000A, 0x0028, 0x0003, 0x0004, 0x0005,
    0x0001, 0x0000, 0x000B, 0x000C, 0x0013, 0x0014, 0x0015, 0x0016,
    0x0022, 0x001E, 0x0017, 0x0018, 0x001B, 0x001C, 0x002B, 0x000D,
    0x000E, 0x000F, 0x0019, 0x001A, 0x0023, 0x0024, 0x0025, 0x0026,
    0x0020, 0x0021, 0x0027, 0x0019, 0x0029, 0x002A, 0x002C, 0x002D,
};
#endif

static inline void SetNinjaMovementAction(Work *work, int action, int interp)
{
    work->field_19A4 = action;
#ifdef MGS_PC_PORT
    if (action >= 0 && action < 40)
    {
        GM_ConfigObjectAction(&work->body, s08b_pc_action_tbl[action], 0, interp);
    }
#else
    GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33A0)[action], 0, interp);
#endif
}

static inline void UnsetNinjaMovementAction(Work *work, int action)
{
#ifdef MGS_PC_PORT
    if (action >= 0 && action < 40)
    {
        GM_ConfigObjectOverride(&work->body, s08b_pc_action_tbl[action], 0, 4, 0);
    }
#else
    GM_ConfigObjectOverride(&work->body, ((short *)&s08b_dword_800C33A0)[action], 0, 4, 0);
#endif
    work->field_1998 = 0;
    work->field_19A0 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s08b_bunsin2_800C9C74(Work *work, int time)
{
    CONTROL *control;
    int      turn;

    if (work->field_19B8 != 3)
    {
        work->target->class |= 0x1F;
    }
    turn = work->field_19B4;
    control = &work->control;
    if (time == 0)
    {
        switch (work->field_19B8)
        {
        case 1:
            if (work->field_8C0 == 1)
            {
                SetNinjaMovementAction(work, 2, 4);
            }
            else
            {
                SetNinjaMovementAction(work, 1, 4);
            }
            break;
        case 0:
            SetNinjaMovementAction(work, 3, 4);
            break;
        case 2:
            SetNinjaMovementAction(work, 8, 4);
            break;
        case 3:
            SetNinjaMovementAction(work, 4, 4);
            break;
        }
    }
    switch (work->field_19A4)
    {
    case 3:
        if (work->field_19B8 == 1)
        {
            if (work->field_8C0 == 1)
            {
                SetNinjaMovementAction(work, 2, 4);
            }
            else
            {
                SetNinjaMovementAction(work, 1, 4);
            }
        }
        else if (work->field_19B8 == 2)
        {
            SetNinjaMovementAction(work, 8, 4);
        }
        break;
    case 1:
    case 2:
        if (work->field_19B8 == 0)
        {
            SetNinjaMovementAction(work, 3, 4);
        }
        else if (work->field_19B8 == 2)
        {
            SetNinjaMovementAction(work, 8, 4);
        }
        break;
    case 8:
        if (work->field_19B8 == 0)
        {
            SetNinjaMovementAction(work, 3, 4);
        }
        else if (work->field_19B8 == 1)
        {
            SetNinjaMovementAction(work, 1, 4);
        }
        break;
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            UnsetNinjaMovementAction(work, 0);
        }
        else if (turn < 0)
        {
            work->field_1994 = s08b_bunsin2_800C9B38;
            work->field_199C = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
            UnsetNinjaMovementAction(work, 0);
        }
        else
        {
            if (work->body.objs->bound_mode == 0)
            {
                control->rot.vy = turn;
            }
            control->turn.vy = turn;
            turn = 1;
            if (s08b_bunsin2_800C9BF8(&control->mov) == 0)
            {
                work->field_1A10 = turn;
            }
        }
    }
}

void s08b_bunsin2_800C9F74(Work *work, int time)
{
    CONTROL *control;
    int      frame;
    int      s2;
    short    s2s;

    control = &work->control;
    s2 = work->field_19B4;
    frame = work->m_ctrl.info1.frame;

    if (time == 0)
    {
        *(volatile int *)&work->field_19A4 = 5;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33A8)[1], 0, 4);
        s2s = s2;
        work->field_918 = work->control.mov;
        control->turn.vy = s2;
        printf(s08b_aJumpfctrlturnvyd_800E3920, s2s);
    }
    s2 = 0x1A;
    if (time == s2)
    {
        GM_SeSetMode(&control->mov, 188, 1);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 0xD)
    {
        GM_SeSetMode(&control->mov, 56, 1);
    }
    if (time >= 8)
    {
        work->field_19FC = 1;
    }
    if (work->body.is_end)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    if (frame >= 7 && frame < 26)
    {
        control->step.vx = (work->field_1968.vx - work->field_918.vx) / 18;
        control->step.vz = (work->field_1968.vz - work->field_918.vz) / 18;
    }
    else if (control || work)
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    control->mov.vy = (u_short)work->body.height;
    control->seg_flag = 4;
}

void s08b_bunsin2_800CA11C(Work *work, int time)
{
    CONTROL *control;
    int      frame;

    frame = work->m_ctrl.info1.frame;
    control = &work->control;
    work->field_19FC = 1;
    if (time == 0)
    {
        SetNinjaMovementAction(work, 7, 4);
        work->field_918 = work->control.mov;
    }
    if (time == 18)
    {
        GM_SeSetMode(&control->mov, 188, 1);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 8)
    {
        GM_SeSetMode(&control->mov, 56, 1);
    }
    if (work->body.is_end)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    if (frame >= 7 && frame < 26)
    {
        control->step.vx = (work->field_1968.vx - work->field_918.vx) / 18;
        control->step.vz = (work->field_1968.vz - work->field_918.vz) / 18;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    control->mov.vy = work->body.height;
    control->seg_flag = 4;
}

void s08b_bunsin2_800CA298(Work *work, int time)
{
    CONTROL *control;
    int      frame;

    frame = work->m_ctrl.info1.frame;
    control = &work->control;
    work->field_19FC = 1;
    if (time == 0)
    {
        SetNinjaMovementAction(work, 6, 4);
        work->field_918 = work->control.mov;
    }
    if (time == 18)
    {
        GM_SeSetMode(&control->mov, 188, 1);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 8)
    {
        GM_SeSetMode(&control->mov, 56, 1);
    }
    if (work->body.is_end)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    if (frame >= 7 && frame < 26)
    {
        control->step.vx = (work->field_1968.vx - work->field_918.vx) / 18;
        control->step.vz = (work->field_1968.vz - work->field_918.vz) / 18;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    control->mov.vy = work->body.height;
    control->seg_flag = 4;
}

void s08b_bunsin2_800CA414(Work *work, int time)
{
    CONTROL *control;
    int      frame;

    frame = work->m_ctrl.info1.frame;
    control = &work->control;
    work->field_19FC = 1;
    if (time == 0)
    {
        *(volatile int *)&work->field_19A4 = 0x14;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33C8)[0], 0, 4);
        work->field_918 = control->mov;
    }
    if (time == 0x11)
    {
        GM_SeSetMode(&control->mov, 0xBC, 1);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 0x28)
    {
        GM_SeSetMode(&control->mov, 0xBC, 1);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 0x11)
    {
        GM_SeSetMode(&control->mov, 0xB6, 1);
    }
    if (time == 8 || time == 0x1C)
    {
        GM_SeSetMode(&control->mov, 0x38, 1);
    }
    if (work->body.is_end)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    if (frame >= 7 && frame < 26)
    {
        control->step.vx = (work->field_1968.vx - work->field_918.vx) / 18;
        control->step.vz = (work->field_1968.vz - work->field_918.vz) / 18;
    }
    else if (control || work)
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
    }
    control->mov.vy = (u_short)work->body.height;
    control->seg_flag = 4;
}

void s08b_bunsin2_800CA5D8(Work *work, int time)
{
    CONTROL *control;
    int      turn;
    turn = work->field_19B4;
    control = &work->control;

    if (time == 0)
    {
        SetNinjaMovementAction(work, 5, 4);
        work->field_918 = work->control.mov;
        control->turn.vy = turn;
    }
    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    if (time == 7)
    {
        GM_SeSetMode(&control->mov, 188, 1);
    }
    if (time == 70)
    {
        GM_SeSetMode(&control->mov, 188, 1);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 13 || time == 60)
    {
        GM_SeSetMode(&control->mov, 0xBB, 1);
    }
    if (time == 79)
    {

        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    if (work->body.is_end)
    {
        work->body.is_end = 0;
    }
    if ((unsigned int)(time - 7) < 62)
    {
        work->field_19F8 = 0;
        work->field_19C0 |= 2;
        if (time == 9)
        {
            DG_InvisibleObjs(work->body.objs);
            DG_InvisiblePrim(work->field_1A80);
        }
        if (time == 65)
        {
            DG_VisibleObjs(work->body.objs);
            DG_VisiblePrim(work->field_1A80);
        }
    }
    if (time == 39)
    {
        control->mov.vx = work->field_1968.vx;
        control->mov.vz = work->field_1968.vz;
    }
    if ((unsigned int)(time - 7) < 9 || (unsigned int)(time - 56) < 10)
    {
        control->mov.vy = control->levels[0] + work->body.height * 2;
    }
    else if ((unsigned int)(time - 16) < 40)
    {
        control->mov.vy = 6000;
        control->step.vy = 0;
    }
    else
    {
        control->mov.vy = work->body.height + control->levels[0];
    }
    if (time >= 67)
    {
        work->target->class |= 0x1F;
    }
    control->step.vx = 0;
    control->step.vz = 0;
}

void s08b_bunsin2_800CA858(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;
    work->field_19FC = 1;
    if (time == 0)
    {
        SetNinjaMovementAction(work, 5, 4);
        work->field_918 = work->control.mov;
    }

    if (time == 7)
    {
        GM_SeSetMode(&control->mov, 188, 1);
    }
    if (time == 26)
    {
        GM_SeSetMode(&control->mov, 188, 1);
        s08b_bunsin2_800C8FF8(work);
    }
    if (time == 13)
    {
        GM_SeSetMode(&control->mov, 0xBB, 1);
    }
    if (time == 39)
    {
        work->field_19A8 = 1;
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;

        return;
    }
    if (work->body.is_end)
    {
        work->body.is_end = 0;
    }
    if ((unsigned int)(time - 7) < 22)
    {

        work->field_19C0 |= 2;
        if (time == 9)
        {
            DG_InvisibleObjs(work->body.objs);
            DG_InvisiblePrim(work->field_1A80);
        }
        if (time == 25)
        {
            DG_VisibleObjs(work->body.objs);
            DG_VisiblePrim(work->field_1A80);
        }
    }
    if (time == 15)
    {
        control->mov.vx = work->field_1968.vx;
        control->mov.vz = work->field_1968.vz;
    }
    if ((unsigned int)(time - 9) < 17)
    {
        control->mov.vy = control->levels[0] + work->body.height * 2;
    }
    else
    {
        control->mov.vy = work->body.height + control->levels[0];
    }
    control->step.vx = 0;
    control->step.vz = 0;
}


void s08b_bunsin2_800CAA78(Work *work, int arg)
{
    CONTROL *control = &work->control;
    int      ret;

    if (arg == 0)
    {
        *(volatile int *)&work->field_19A4 = 8;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33B0)[0], 0, 4);
    }

    if (work->field_19B4 >= 0)
    {
        control->turn.vy = (u_short)work->field_19B4;
    }

    ret = s08b_bunsin2_800C9514(work);
    if (ret > 0)
    {
        if (ret < 5)
        {
            if (ret > 2)
            {
                GM_SeSetMode(&control->mov, 0xBD, 1);
            }
        }
    }

    if (work->field_19B0 != 7)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    work->target->class |= 0x1F;
}
void s08b_bunsin2_800CAB50(Work *work, int skip_action)
{
    extern int s08b_dword_800C33A0;
    extern int s08b_dword_800C33B0;
    CONTROL *control;

    control = &work->control;
    work->target->class |= 0x1F;

    if (skip_action == 0)
    {
        work->field_19A4 = 9;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33B0)[1], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) != 0)
    {
        return;
    }

    if (work->field_19B4 >= 0)
    {
        control->turn.vy = work->field_19B4;
    }

    if (work->field_19B0 == 8)
    {
        return;
    }

    if (s08b_bunsin2_800C9120(work) != 0)
    {
        GM_ConfigObjectOverride(&work->body, *(short *)&s08b_dword_800C33A0, 0, 4, 0);
        work->field_1998 = 0;
        work->field_19A0 = 0;
    }
    else
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
    }

    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}
void s08b_bunsin2_800CAC3C(Work *work, int arg)
{
    CONTROL *control;

    work->target->class |= 0x1F;
    control = &work->control;

    if (arg == 0)
    {
        *(volatile int *)&work->field_19A4 = 8;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33B0)[0], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) == 0)
    {
        if (work->field_19B4 >= 0)
        {
            control->turn.vy = (u_short)work->field_19B4;
        }
        if (work->field_19B0 != 9)
        {
            if (s08b_bunsin2_800C9120(work) != 0)
            {
                GM_ConfigObjectOverride(&work->body, ((short *)&s08b_dword_800C33A0)[0], 0, 4, 0);
                work->field_1998 = 0;
                work->field_19A0 = 0;
            }
            else
            {
                work->field_1994 = s08b_bunsin2_800C9B38;
                work->field_199C = 0;
            }
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
    }
}
void s08b_bunsin2_800CAD28(Work *work, int action)
{
    extern int s08b_dword_800C33DC;

    if (action == 0)
    {
        work->field_19A4 = 0x1F;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33DC)[1], 0, 4);
    }

    work->field_19F8 = 2;

    if ((unsigned int)(action - 1) < 6 || (unsigned int)(action - 0x14) < 0x10 ||
        (unsigned int)(action - 0x65) < 5)
    {
        work->field_19FC = 1;
    }

    if (action == 0x16 || action == 0x1E || action == 0x64)
    {
        GM_SeSet2(0, 0x3F, 0xB4);
    }

    if (s08b_bunsin2_800C9120(work) == 0 && work->body.is_end != 0)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s08b_bunsin2_800CAE14(Work *work, int time)
{
    extern int s08b_dword_800C33DC;
    CONTROL *control = &work->control;

    work->field_19FC = 1;
    if (time == 0)
    {
        *(volatile int *)&work->field_19A4 = 0x1E;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33DC)[0], 0, 4);
        GM_SeSet2(0, 0x3F, 0xB4);
    }
    if (time == 0x5A)
    {
        *(volatile int *)&work->field_19A4 = 0;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33A0)[0], 0, 0xF);
    }
    if (work->field_19B4 >= 0)
    {
        control->turn.vy = (u_short)work->field_19B4;
    }
    if ((u_int)(time - 0x15) < 13 || (u_int)(time - 0x39) < 13)
    {
        work->field_19FC = 1;
    }
    if (time == 0x14)
    {
        GM_SeSet2(0, 0x3F, 0xB4);
    }
    if (time == 0x21)
    {
        GM_SeSet2(0, 0x3F, 0xB3);
        work->field_8C0 = 1;
    }
    if (time < 0x21)
    {
        work->field_19F8 = 2;
    }
    if (s08b_bunsin2_800C9120(work) == 0 && time == 0x68)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s08b_bunsin2_800CAF6C(Work *work, int skip_action)
{
    CONTROL *control;

    control = &work->control;

    if (skip_action == 0)
    {
        work->field_19A4 = 0x1B;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33D4)[1], 0, 4);
    }

    if (work->field_19B0 != 0x16)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }

        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    control->step.vx = 0;
    control->step.vz = 0;
}
void s08b_bunsin2_800CAFF8(Work *work, int skip_action)
{
    CONTROL *control;

    control = &work->control;

    if (skip_action == 0)
    {
        work->field_19A4 = 0x1C;
        GM_ConfigObjectAction(&work->body, *(short *)&s08b_dword_800C33D8, 0, 4);
    }

    work->field_1A00 = 1;

    if (work->field_19B0 != 0x17)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }

        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        work->target->class |= 0x1F;
    }
}
void s08b_bunsin2_800CB0A8(Work *work, int skip_action)
{
    CONTROL *control;

    control = &work->control;

    if (skip_action == 0)
    {
        work->field_19A4 = 0x1D;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33D8)[1], 0, 4);
    }

    work->field_1A00 = 1;

    if (work->field_19B0 != 0x18)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }

        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    else
    {
        control->step.vx = 0;
        control->step.vz = 0;
        work->target->class |= 0x1F;
    }
}
void s08b_bunsin2_800CB158(Work *work, int skip_action)
{
    CONTROL *control;

    control = &work->control;

    if (skip_action == 0)
    {
        work->field_19A4 = 0x20;
        GM_ConfigObjectAction(&work->body, *(short *)&s08b_dword_800C33E0, 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) != 0)
    {
        return;
    }

    work->field_1A00 = 1;

    if (work->field_19B0 != 0x1A)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }

        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    control->step.vx = 0;
    control->step.vz = 0;
    work->target->class |= 0x1F;
}
void s08b_bunsin2_800CB210(Work *work, int skip_action)
{
    CONTROL *control;

    control = &work->control;

    if (skip_action == 0)
    {
        work->field_19A4 = 0x1B;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33D4)[1], 0, 4);
    }

    work->field_1A00 = 1;

    if (work->field_19B0 != 0x1B)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }

        work->field_19F0 = 0x1E;
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    control->step.vx = 0;
    control->step.vz = 0;
}
void s08b_bunsin2_800CB2AC(Work *work, int arg)
{
    CONTROL *control = &work->control;

    if (arg == 0)
    {
        work->field_19A4 = 0x22;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33E4)[0], 0, 4);
        s08b_bunsin2_800C9588(work, 5);
        s08b_bunsin2_800C908C(work);
    }

    if ((arg & 3) == 0)
    {
        GM_SeSetMode(&control->mov, 0xB7, 1);
        s08b_bunsin2_800C8F0C(work);
    }

    work->field_1A00 = 2;
    if (work->field_19B0 != 0x1C)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    s08b_bunsin2_800C9588(work, 6);
    control->step.vx = 0;
    control->step.vz = 0;
}
void s08b_bunsin2_800CB38C(Work *work, int skip_action)
{
    CONTROL *control;

    control = &work->control;

    if (skip_action == 0)
    {
        work->field_19A4 = 0x23;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33E4[1], 0, 4);
    }

    if (s08b_bunsin2_800C9548(work) != 0)
    {
        return;
    }

    work->field_1A00 = 1;

    if (work->field_19B0 != 0x1E)
    {
        if (s08b_bunsin2_800C9120(work) != 0)
        {
            return;
        }

        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    control->step.vx = 0;
    control->step.vz = 0;
    work->target->class |= 0x1F;
}
void s08b_bunsin2_800CB444(Work *work, int time)
{
    CONTROL *control;

    control = &work->control;
    if (time == 0)
    {
        work->field_19A4 = 34;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33E4[0], 0, 4);
    }
    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    if ((time & 3) == 0)
    {
        GM_SeSetMode(&control->mov, 0xB7, 1);
        s08b_bunsin2_800C8F0C(work);
    }
    if (work->field_19B0 != 29)
    {
        if (s08b_bunsin2_800C9120(work))
        {
            return;
        }
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    s08b_bunsin2_800C9588(work, 6);
    control->step.vx = 0;
    control->step.vz = 0;
    work->target->class |= 0x1F;
}
extern short s08b_dword_800C33B4[2];

void s08b_bunsin2_800CB52C(Work *work, int time)
{
    CONTROL *control;
    int result;

    result = 0;
    control = &work->control;
    work->field_19F8 = 2;
    if (time == 0)
    {
        work->field_19A4 = 10;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33B4[0], 0, 4);
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
        work->field_1B26 = 1;
    }
    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    if (time == 3)
    {
        GM_SeSetMode(&control->mov, 0x51, 1);
    }
    if (time == 5)
    {
        GM_SeSetMode(&control->mov, 0xB4, 1);
    }
    if (time == 16)
    {
        GM_SeSetMode(&control->mov, 0x51, 1);
    }
    if ((unsigned int)(time - 5) < 15)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 0);
    }
    if (result && work->field_1B26)
    {
        GM_SeSetMode(&control->mov, 0xB1, 1);
        work->field_1B26 = 0;
    }
    if (work->body.is_end != 0)
    {
        if (work->field_8C0 == 1)
        {
            GM_SeSet2(0, 0x3F, 0xB3);
        }
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    work->target->class |= 0x1F;
    switch (GM_DifficultyFlag)
    {
    case 1:
        control->step.vx *= 2;
        control->step.vz *= 2;
        break;
    case 2:
        control->step.vx = control->step.vx * 3 / 2;
        control->step.vz = control->step.vz * 3 / 2;
        if ((time & 3) == 0)
        {
            control->turn.vy = work->field_1A28;
        }
        break;
    case 3:
        control->step.vx *= 2;
        control->step.vz *= 2;
        control->turn.vy = work->field_1A28;
        break;
    }
}

void s08b_bunsin2_800CB7A0(Work *work, int time)
{
    CONTROL *control;
    int result;

    result = 0;
    control = &work->control;
    work->field_19F8 = 2;
    if (time == 0)
    {
        work->field_19A4 = 11;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33B4[1], 0, 4);
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
        work->field_1B26 = 1;
    }
    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    if (time == 6 || time == 17)
    {
        GM_SeSetMode(&control->mov, 0xB4, 1);
    }
    if ((unsigned int)(time - 7) < 23)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 0);
    }
    if (result && work->field_1B26)
    {
        GM_SeSetMode(&work->control.mov, 0xB1, 1);
        work->field_1B26 = 0;
    }
    if (work->body.is_end != 0)
    {
        if (work->field_8C0 == 1)
        {
            GM_SeSet2(0, 0x3F, 0xB3);
        }
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    work->target->class |= 0x1F;
}
void s08b_bunsin2_800CB914(Work *work, int time)
{
    CONTROL *control;
    int result;

    result = 0;
    control = &work->control;
    work->target->class |= 0x1F;
    if (time == 0)
    {
        work->field_19A4 = 12;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33B8[0], 0, 4);
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
        work->field_1B26 = 1;
    }
    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    if (time == 12 || time == 38 || time == 56)
    {
        GM_SeSetMode(&work->control.mov, 0x38, 1);
    }
    if ((unsigned int)(time - 13) < 5)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 3);
    }
    if ((unsigned int)(time - 39) < 3)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 3);
    }
    if ((unsigned int)(time - 57) < 3)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 4);
    }
    if (result && work->field_1B26)
    {
        GM_SeSetMode(&work->control.mov, 0x34, 1);
        work->field_1B26 = 0;
    }
    if (work->body.is_end != 0)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
    }
}
void s08b_bunsin2_800CBAA4(Work *work, int time)
{
    CONTROL *control;
    int result;

    result = 0;
    control = &work->control;
    if (time == 0)
    {
        work->field_19A4 = 13;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33B8[1], 0, 4);
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
        work->field_1B26 = 1;
    }
    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    if (time == 13 || time == 21 || time == 34)
    {
        GM_SeSetMode(&work->control.mov, 0x38, 1);
    }
    if ((unsigned int)(time - 14) < 5)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 3);
    }
    if ((unsigned int)(time - 22) < 18)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 3);
    }
    if (result && work->field_1B26)
    {
        GM_SeSetMode(&work->control.mov, 0x34, 1);
        work->field_1B26 = 0;
    }
    if (work->body.is_end != 0)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    work->target->class |= 0x1F;
    switch (GM_DifficultyFlag)
    {
    case 1:
        control->step.vx *= 2;
        control->step.vz *= 2;
        break;
    case 2:
        control->step.vx = control->step.vx * 3 / 2;
        control->step.vz = control->step.vz * 3 / 2;
        if ((time & 3) == 0)
        {
            control->turn.vy = work->field_1A28;
        }
        break;
    case 3:
        control->step.vx *= 2;
        control->step.vz *= 2;
        control->turn.vy = work->field_1A28;
        break;
    }
}
void s08b_bunsin2_800CBCEC(Work *work, int arg1)
{
    CONTROL *control;
    int      result;

    control = &work->control;
    result = 0;

    if (arg1 == 0)
    {
        work->field_19A4 = 0xE;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33B8[2], 0, 4);
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) != 0)
    {
        return;
    }

    if (arg1 == 0xD)
    {
        GM_SeSetMode(&control->mov, 0x38, 1);
    }

    if ((unsigned int)(arg1 - 0xE) < 7)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 0);
    }

    if (result != 0 && work->field_1B26 != 0)
    {
        GM_SeSetMode(&control->mov, 0x34, 1);
        work->field_1B26 = 0;
    }

    if (work->body.is_end != 0)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }

    work->target->class |= 0x1F;
}
void s08b_bunsin2_800CBE30(Work *work, int time)
{
    CONTROL *control;
    int result;

    result = 0;
    control = &work->control;
    if (time == 0)
    {
        work->field_19A4 = 15;
        GM_ConfigObjectAction(&work->body, s08b_dword_800C33B8[3], 0, 4);
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
        work->field_1B26 = 1;
    }
    if (time == 6)
    {
        GM_SeSetMode(&control->mov, 0xB6, 1);
    }
    if (time == 10)
    {
        GM_SeSetMode(&control->mov, 0x39, 1);
    }
    if (time == 24)
    {
        GM_SeSetMode(&control->mov, 0xBC, 1);
    }
    if ((unsigned int)(time - 11) < 17)
    {
        result = s08b_bunsin2_800C9588(work, 0);
        work->field_19FC = 1;
    }
    if (result && work->field_1B26)
    {
        GM_SeSetMode(&control->mov, 0x34, 1);
        work->field_1B26 = 0;
    }
    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    if (work->body.is_end != 0)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    work->target->class |= 0x1F;
    switch (GM_DifficultyFlag)
    {
    case 1:
        control->step.vx *= 2;
        control->step.vz *= 2;
        break;
    case 2:
        control->step.vx = control->step.vx * 3 / 2;
        control->step.vz = control->step.vz * 3 / 2;
        if ((time & 3) == 0)
        {
            control->turn.vy = work->field_1A28;
        }
        break;
    case 3:
        control->step.vx *= 2;
        control->step.vz *= 2;
        control->turn.vy = work->field_1A28;
        break;
    }
}
void s08b_bunsin2_800CC080(Work *work, int time)
{
    CONTROL *control;
    int result;
    int frame;
    int limit;

    result = 0;
    frame = work->m_ctrl.info1.frame;
    control = &work->control;
    if (time == 0)
    {
        work->field_19A4 = 16;
        /* result == 0 here; indexing by it reproduces the original scheduling. */
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33C0)[result], 0, 4);
        work->field_918 = work->control.mov;
        control->turn.vy = control->rot.vy = work->field_1A28;
        work->field_1B26 = 1;
    }
    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    switch (GM_DifficultyFlag)
    {
    case 1:
        limit = 60;
        break;
    case 2:
    case 3:
        limit = 50;
        break;
    default:
        limit = 100;
        break;
    }
    if (work->body.is_end != 0 || time > limit)
    {
        work->field_19A8 = 1;
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }
    if (time == 10)
    {
        GM_SeSetMode(&work->control.mov, 0xBB, 1);
    }
    if (time == 39)
    {
        GM_SeSetMode(&work->control.mov, 0x39, 1);
    }
    if (time == 41)
    {
        GM_SeSetMode(&work->control.mov, 0xBC, 1);
        s08b_bunsin2_800C908C(work);
    }
    if ((unsigned int)(time - 21) < 22)
    {
        work->field_19FC = 1;
    }
    if ((unsigned int)(time - 31) < 12)
    {
        result = s08b_bunsin2_800C9588(work, 2);
    }
    if (result && work->field_1B26)
    {
        GM_SeSetMode(&work->control.mov, 0x35, 1);
        work->field_1B26 = 0;
    }
    if ((unsigned int)(frame - 7) < 19)
    {
        control->step.vx = (GM_PlayerPosition.vx - work->field_918.vx) / 18;
        control->step.vz = (GM_PlayerPosition.vz - work->field_918.vz) / 18;
    }
    else
    {
        if (frame != 26)
        {
            work->target->class |= 0x1F;
        }
        control->step.vx = 0;
        control->step.vz = 0;
    }
    control->mov.vy = work->body.height;
}

void s08b_bunsin2_800CC2F8(Work *work, int arg1)
{
    CONTROL *control;
    int      result;

    control = &work->control;

    if (arg1 == 0)
    {
        work->field_19A4 = 0x11;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33C0)[1], 0, 4);
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
        work->field_1B26 = 1;
    }

    if (s08b_bunsin2_800C9548(work) != 0)
    {
        return;
    }

    if (arg1 == 0x10)
    {
        GM_SeSetMode(&control->mov, 0x38, 1);
    }

    result = 0;
    if ((unsigned int)(arg1 - 0x12) < 5)
    {
        work->field_19FC = 1;
        result = s08b_bunsin2_800C9588(work, 0);
    }

    if (result != 0 && work->field_1B26 != 0)
    {
        GM_SeSetMode(&control->mov, 0x34, 1);
        work->field_1B26 = 0;
    }

    if (work->body.is_end != 0)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }

    work->target->class |= 0x1F;
}
void s08b_bunsin2_800CC434(Work *work, int time)
{
    MATRIX world;
    CONTROL *control;

    control = &work->control;
    if (time == 0)
    {
        work->field_19A4 = 33;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33E0)[1], 0, 4);
    }
    work->field_19FC = 1;
    if (time < 150)
    {
        DG_SetPos(&work->body.objs->objs[4].world);
        DG_RotatePos(&s08b_dword_800C33F0);
        ReadRotMatrix(&world);
        NewBullet2(&world, 2, 1, 0, 50, 3, 10000, 750);
        GM_SeSetMode(&control->mov, 0x49, 1);
    }

    if (s08b_bunsin2_800C9548(work))
    {
        return;
    }
    if (time >= 181)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
        return;
    }
    work->target->class |= 0x1F;
    control->step.vx = 0;
    control->step.vz = 0;
    control->rot.vy += 128;
    control->turn.vy += 128;
}
void s08b_bunsin2_800CC578(Work *work, int arg1)
{
    CONTROL *control;
    TARGET  *target;
    OBJECT  *body;
    int      random;
    int      value;

    control = &work->control;
    work->field_19FC = 1;

    if (s08b_bunsin2_800C9548(work) != 0)
    {
        work->field_1A3C++;
        return;
    }

    target = work->target;
    if (arg1 == 0)
    {
        work->field_19E4 -= work->field_1B2C;
        fprintf(1, s08b_dword_800E393C,
                work->field_19E4, work->field_1A3C);
        *(volatile int *)&work->field_19A4 = 0x12;
        body = &work->body;
        GM_ConfigObjectAction(body, *(short *)&s08b_dword_800C33C4, 0, 4);
        GM_SeSetMode(&control->mov, 0x89, 1);
        if (target->a_mode != 1)
        {
            GM_SeSetMode(&control->mov, 0x34, 1);
        }
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
        random = GV_RandU(0x10);
        value = random + 2;
        if (value >= 0x10)
        {
            value = random - 0xE;
        }
        NewPlasma_800CD1A4(body, random, value, 4, 0, 0);
    }

    if (work->body.is_end != 0)
    {
        work->field_19A8 = 1;
        work->field_19F0 = 0x1E;
        work->field_1A3C = 0;
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }

    if (work->field_1A3C < 2 && arg1 < 0xA)
    {
        work->target->class |= 0x1F;
    }
}
void s08b_bunsin2_800CC71C(Work *work, int skip_action)
{
    CONTROL *control;

    control = &work->control;

    if (skip_action == 0)
    {
        work->field_19A4 = 0x13;
        work->field_19E4 -= work->field_1B2D;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33C4)[1], 0, 4);
        GM_SeSetMode(&control->mov, 0x8A, 1);
        GM_SeSetMode(&control->mov, 0x34, 1);
        control->rot.vy = work->field_1A28;
        control->turn.vy = work->field_1A28;
    }

    if (work->body.is_end != 0)
    {
        work->field_19A8 = 1;
        work->field_19F0 = 0x1E;
        work->field_1A3C = 0;
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s08b_bunsin2_800CC7EC(Work *work, int arg1)
{
    TARGET *target;

    target = work->target;

    if (arg1 == 0)
    {
        work->field_19A4 = 0x15;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33C4)[3], 0, 4);
    }

    work->field_19FC = 1;

    if (arg1 == 0x1E)
    {
        GM_SeSetMode(&work->control.mov, 0xB5, 1);
    }

    if (arg1 == 0x24)
    {
        GM_SeSetMode(&work->control.mov, 0xB6, 1);
    }

    if (arg1 == 0x3C)
    {
        GM_SeSetMode(&work->control.mov, 0xBC, 1);
        s08b_bunsin2_800C8FF8(work);
    }

    if (work->body.is_end != 0)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
    }

    if (arg1 < 0x18)
    {
        work->control.turn = *target->field_1C;
    }
}
void s08b_bunsin2_800CC90C(Work *work, int arg1)
{
    TARGET *target;

    target = work->target;

    if (arg1 == 0)
    {
        work->field_19A4 = 0x16;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33C4)[4], 0, 4);
    }

    if (arg1 == 0x18)
    {
        GM_SeSetMode(&work->control.mov, 0x33, 1);
    }

    if (arg1 == 0x1E)
    {
        work->field_19A4 = 0x26;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33C4)[20], 0, 4);
    }

    if (arg1 == 0x3C)
    {
        work->field_19A4 = 0x27;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33C4)[21], 0, 4);
    }

    if (arg1 >= 0x3D && work->body.is_end != 0)
    {
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_19A8 = 1;
    }

    if (arg1 < 0x18)
    {
        work->control.turn = *target->field_1C;
    }
}
void s08b_bunsin2_800CCA4C(Work *work, int arg)
{
    if (arg == 0)
    {
        *(volatile int *)&work->field_19A4 = 0x1A;
        GM_ConfigObjectAction(&work->body, ((short *)&s08b_dword_800C33D4)[0], 0, 4);
    }

    if (arg == 0x3C)
    {
        GM_SeSetMode(&work->control.mov, 0x33, 1);
    }

    if (s08b_bunsin2_800C9120(work) == 0 && work->body.is_end != 0)
    {
        work->field_19A8 = 1;
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}
void s08b_bunsin2_800CCAF0(Work *work, int arg1)
{
    int     action;
    TARGET *target;
    CONTROL *control;

    work->target->class |= 0x1F;
    work->field_19FC = 1;
    work->field_19F8 = 2;
    work->field_19C0 &= ~2;
    target = work->target;
    control = &work->control;

    if (arg1 == 0)
    {
        GM_SeSetMode(&control->mov, 0xBD, 1);
        s08b_bunsin2_800CD544(work, 4);
        target->damage = 0;
        target->damaged = 0;
        target->vital = 0x1E;

        if (GV_Time & 1)
        {
            work->field_19A4 = 0x17;
            GM_ConfigObjectAction(&work->body,
                                  ((short *)&s08b_dword_800C33C4)[5], 0, 0);
        }
        else
        {
            work->field_19A4 = 0x18;
            GM_ConfigObjectAction(&work->body,
                                  ((short *)&s08b_dword_800C33C4)[6], 0, 0);
        }
    }

    action = work->field_19A4;
    if (target->damaged & TARGET_POWER)
    {
        target->force = DG_ZeroVector;
        target->vital = 0x1E;
        target->damage = 0;
        target->damaged = 0;

        if (target->a_mode == 1)
        {
            GM_SeSetMode(&work->control.mov, 0xBD, 1);
        }
        else
        {
            GM_SeSetMode(&work->control.mov, 0xB4, 1);
        }

        s08b_bunsin2_800CD544(work, 4);
        if (action == 0x17)
        {
            work->field_19A4 = 0x18;
            GM_ConfigObjectAction(&work->body,
                                  ((short *)&s08b_dword_800C33C4)[6], 0, 0);
        }
        else if (action == 0x18)
        {
            work->field_19A4 = 0x19;
            GM_ConfigObjectAction(&work->body,
                                  ((short *)&s08b_dword_800C33C4)[7], 0, 0);
        }
        else
        {
            work->field_19A4 = 0x17;
            GM_ConfigObjectAction(&work->body,
                                  ((short *)&s08b_dword_800C33C4)[5], 0, 0);
        }
    }

    if (work->body.is_end != 0)
    {
        work->field_19A8 = 1;
        s08b_bunsin2_800CD914(work, 3);
        work->field_1994 = s08b_bunsin2_800C9B38;
        work->field_199C = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        GM_SeSetMode(&work->control.mov, 0x50, 1);
    }

    control->rot.vy = work->field_1A28;
    control->turn.vy = work->field_1A28;
}

void s08b_bunsin2_800CCD18(Work *work)
{
    sna_act_helper2_helper2_80033054(work->control.name, &work->adjust[6]);
}

void s08b_bunsin2_800CCD40(Work *work)
{
    work->field_19F4 = 0;
    work->field_19F4 = jimctrl_helper_80037F68(work->control.name) & 0xFF;
}

void s08b_bunsin2_800CCD74(Work *work)
{
    if (work->field_19F8 == 0)
    {
        DG_InvisibleObjs(work->weapon.objs);
    }
    else
    {
        DG_VisibleObjs(work->weapon.objs);
    }
}

void s08b_bunsin2_800CCDBC(Work *work)
{
    if (work->field_19F0 > 0)
    {
        if (work->field_19F0 & 2)
        {
            work->body.objs->flag |= 0x80;
        }
        else
        {
            work->body.objs->flag &= ~0x80;
        }
        work->target->class = TARGET_AVAIL;
        work->field_19F0 = work->field_19F0 - 1;
    }
    else
    {
        work->field_19F0 = 0;
    }
}
void s08b_bunsin2_800CCE34(Work *work)
{
    CONTROL *control;

    if (work->field_19C0 & 2)
    {
        if (GM_GameStatus & 8)
        {
            if (work->field_19BC != NULL)
            {
                GM_SeSetMode(&work->control.mov, 0x4E, 1);
                GV_DestroyActorQuick(work->field_19BC);
                work->field_19BC = NULL;
                work->field_910->flag = 1;
                work->field_1A80->type &= ~0x100;
            }
        }
        else if (work->field_19BC == NULL)
        {
            control = &work->control;
            GM_SeSetMode(&control->mov, 0x4E, 1);
            work->field_19BC = NewKogaku2(control, &work->body, 0);
            work->field_910->flag = 0;
            work->field_1A80->type |= 0x100;
        }
        work->field_19F4 = -1;
    }
    else if (work->field_19BC != NULL)
    {
        GM_SeSetMode(&work->control.mov, 0x4E, 1);
        GV_DestroyActorQuick(work->field_19BC);
        work->field_19BC = NULL;
        work->field_910->flag = 1;
        work->field_1A80->type &= ~0x100;
    }
}
void s08b_bunsin2_800CCF8C(Work *work)
{
    if (work->field_1A00 == 1)
    {
        if (s08b_bunsin2_800C9978(&work->body))
        {
            GM_SeSetMode(&work->control.mov, 0xB2, 1);
        }
    }
    else if (work->field_1A00 != 2 && work->field_19E4 < 0x5A)
    {
        work->field_1A00 = 1;
    }
}
void s08b_bunsin2_800CD000(Work *work)
{
    CONTROL *control;
    OBJECT  *body;
    void (*callback)(Work *, int);
    int frame;

    work->target->class = 1;
    work->field_19A8 = 0;
    work->field_19FC = 0;
    work->field_1A00 = 0;
    work->field_1A10 = 0;
    if (work->field_8C0 == 1)
    {
        work->field_19F8 = 0;
    }
    else
    {
        work->field_19F8 = 1;
    }
    control = &work->control;
    callback = (void (*)(Work *, int))work->field_1994;
    control->seg_flag = 2;
    body = &work->body;
    frame = work->field_199C++;
    if (callback == NULL)
    {
        callback = (void (*)(Work *, int))s08b_bunsin2_800C9B38;
        work->field_1994 = (NinjaFunc)callback;
    }
    callback(work, frame);
    callback = (void (*)(Work *, int))work->field_1998;
    if (callback != NULL)
    {
        frame = work->field_19A0++;
        callback(work, frame);
    }
    work->target->damaged = 0;
    if (work->field_1A14)
    {
        work->target->class &= ~2;
        work->field_19FC = 0;
    }
    s08b_bunsin2_800CCD18(work);
    s08b_bunsin2_800CCD40(work);
    s08b_bunsin2_800CCD74(work);
    s08b_bunsin2_800CCDBC(work);
    s08b_bunsin2_800CCE34(work);
    s08b_bunsin2_800CCF8C(work);
    if (GM_GameStatus & 8)
    {
        work->field_19FC = 0;
    }
    if (work->field_19C0 & 4)
    {
        if ((work->field_7D8 == 0 && work->field_1A18 == 0 && work->field_1A1C == 0) || work->field_7D8 == GV_Time % 3)
        {
            DG_VisibleObjs(work->body.objs);
        }
        else
        {
            DG_InvisibleObjs(work->body.objs);
        }
    }
    control->height = body->height;
    if (control->mov.vy >= 3801)
    {
        work->field_1A10 = 2;
    }
    switch (work->field_1A10)
    {
    case 1:
        control->r_sphere = -1;
        break;
    case 2:
        control->r_sphere = -2;
        break;
    default:
        control->r_sphere = GV_NearExp2(control->r_sphere, 450);
        break;
    }
    if (work->field_914 < 0 && control->grounded)
    {
        work->field_914 = 0;
    }
    work->field_914 -= 16;
    control->step.vy = work->field_914;
    work->target->captured = 0;
}

void s08b_bunsin2_800CD000(Work *work);

int s08b_bunsin2_800CD298(int a, int b, int c)
{
    if (b < a) b = a;
    if (c < b) c = b;
    return c;
}

int s08b_bunsin2_800CD2C0(int a, int b, int c)
{
    if (a < b) b = a;
    if (b < c) c = b;
    return c;
}

void s08b_bunsin2_800CD2E8(Work *work)
{
    SVECTOR  vecs[4];
    SVECTOR  rot;
    int      dz, dx;
    int      extent;
    SVECTOR *corners;

    vecs[0].vx = (u_short)work->body.objs->objs[0].world.t[0];
    vecs[0].vy = (u_short)work->body.objs->objs[0].world.t[1];
    vecs[0].vz = (u_short)work->body.objs->objs[0].world.t[2];
    vecs[1].vx = (u_short)work->body.objs->objs[6].world.t[0];
    vecs[1].vy = (u_short)work->body.objs->objs[6].world.t[1];
    vecs[1].vz = (u_short)work->body.objs->objs[6].world.t[2];
    vecs[2].vx = (u_short)work->body.objs->objs[12].world.t[0];
    vecs[2].vy = (u_short)work->body.objs->objs[12].world.t[1];
    vecs[2].vz = (u_short)work->body.objs->objs[12].world.t[2];
    vecs[3].vx = (u_short)work->body.objs->objs[15].world.t[0];
    vecs[3].vy = (u_short)work->body.objs->objs[15].world.t[1];
    vecs[3].vz = (u_short)work->body.objs->objs[15].world.t[2];

    vecs[3].vy = 0;
    vecs[2].vy = 0;
    vecs[1].vy = 0;
    vecs[0].vy = 0;

    rot = DG_ZeroVector;
    rot.vy = -work->control.rot.vy;

    DG_SetPos2(&vecs[0], &rot);
    DG_RotVector(&vecs[1], &vecs[1], 3);

    extent = s08b_bunsin2_800CD298(vecs[1].vz, vecs[2].vz, vecs[3].vz);
    dz = (extent - s08b_bunsin2_800CD2C0(vecs[1].vz, vecs[2].vz, vecs[3].vz)) / 2;
    extent = s08b_bunsin2_800CD298(vecs[1].vx, vecs[2].vx, vecs[3].vx);
    dx = (extent - s08b_bunsin2_800CD2C0(vecs[1].vx, vecs[2].vx, vecs[3].vx)) / 2;
    corners = &work->field_1A60[0];

    if (dz >= 0x1F5)
    {
        dx += 0x64;

        work->field_1A60[2].vx = -dx;
        work->field_1A60[0].vx = -dx;
        work->field_1A60[3].vx = dx;
        corners[1].vx = dx;
        work->field_1A60[1].vz = 10 - dz;
        corners[0].vz = 10 - dz;
        work->field_1A60[3].vz = dz + 0x32;
        corners[2].vz = dz + 0x32;
    }
    else
    {
        dx += 0xC8;
        dz += 0xC8;

        work->field_1A60[2].vx = -dx;
        work->field_1A60[0].vx = -dx;
        work->field_1A60[3].vx = dx;
        corners[1].vx = dx;
        work->field_1A60[1].vz = -dz;
        corners[0].vz = -dz;
        work->field_1A60[3].vz = dz;
        corners[2].vz = dz;
    }
}

void s08b_bunsin2_800CD544(Work *work, int index)
{
    MATRIX world;

    DG_SetPos(&work->body.objs->objs[index].world);
    DG_MovePos(&s08b_dword_800C33F8);
    DG_RotatePos(&s08b_dword_800C3400);
    ReadRotMatrix(&world);
    NewSpark(&world, 0);
}
void s08b_bunsin2_800CD5AC(Work *work, int index)
{
    MATRIX world;

    DG_SetPos(&work->body.objs->objs[index].world);
    DG_MovePos(&s08b_dword_800C3408);
    DG_RotatePos(&s08b_dword_800C3410);
    ReadRotMatrix(&world);
    NewBlood(&world, 0);
}
void s08b_bunsin2_800CD614(Work *work)
{
    MATRIX *object;
    MATRIX  world;

    object = &work->body.objs->objs[4].world;
    DG_SetPos(object);
    DG_MovePos(&s08b_dword_800C3430);
    ReadRotMatrix(&world);
    GM_SeSet((SVECTOR *)&work->control, 0x49);
    AN_SocomFlash(object, &world, 0);
    s08b_bunsin2_800CD95C(work, s08b_bunsin2_800CD614);
}
void s08b_bunsin2_800CD690(Work *work)
{
    int sound1 = 0xB9;
    int sound2 = 0xBA;
    int frame = work->m_ctrl.info1.frame;

    switch (work->field_19A4)
    {
    case 3:
        if (frame == 0x1B)
        {
            GM_SeSetMode(&work->control.mov, 0xBA, 1);
        }
        else if (frame == 0xD)
        {
            GM_SeSetMode(&work->control.mov, 0xB9, 1);
        }
        break;
    case 1:
    case 2:
        if (frame == 9)
        {
            GM_SeSetMode(&work->control.mov, sound2, 1);
        }
        else if (frame == 0x12)
        {
            GM_SeSetMode(&work->control.mov, sound1, 1);
        }
        break;
    case 4:
        if (frame == 0x16 || frame == 0x4A || frame == 0x78)
        {
            GM_SeSetMode(&work->control.mov, sound2, 1);
        }
        else if (frame == 0x2C || frame == 0x5A || frame == 0x8E)
        {
            GM_SeSetMode(&work->control.mov, sound1, 1);
        }
        break;
    }
}
void s08b_bunsin2_800CD770(Work *work)
{
    SVECTOR rotation;
    DG_PRIM *prim;

    s08b_bunsin2_800CD2E8(work);

    rotation = DG_ZeroVector;
    rotation.vy = work->control.rot.vy;
    RotMatrixYXZ(&rotation, &work->field_1A80->world);

    prim = work->field_1A80;
    prim->world.t[0] = work->body.objs->world.t[0];
    prim->world.t[1] = work->control.levels[0];
    prim->world.t[2] = work->body.objs->world.t[2];
}
void s08b_bunsin2_800CD808(Work *work)
{
    if (!(s08b_dword_800C3438 & 1))
    {
        s08c_800C4194(&work->body.objs->objs[6].world);
    }

    if (s08b_dword_800C3438 >= 8)
    {
        s08b_dword_800C3438 = 0;
        s08b_bunsin2_800CD95C(work, s08b_bunsin2_800CD808);
    }

    s08b_dword_800C3438++;
}

void s08b_bunsin2_800CD87C(Work *work)
{
    if (s08b_dword_800C343C == 8)
    {
        s08b_dword_800C343C = 0;
        s08b_bunsin2_800CD95C(work, s08b_bunsin2_800CD87C);
        work->field_8C0 = 1;
    }

    s08b_dword_800C343C++;
}

void s08b_bunsin2_800CD8D8(Work *work)
{
    DG_VisibleObjs(work->weapon.objs);
    s08b_bunsin2_800CD95C(work, s08b_bunsin2_800CD87C);
}

int s08b_bunsin2_800CD914(Work *work, int index)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_1A40[i] == NULL)
        {
            work->field_1A40[i] = s08b_dword_800C3418[index];
            return 1;
        }
    }

    return 0;
}

int s08b_bunsin2_800CD95C(Work *work, void *func)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (work->field_1A40[i] == func)
        {
            work->field_1A40[i] = NULL;
            return 1;
        }
    }

    return 0;
}

void s08b_bunsin2_800CD990(Work *work)
{
    int i;
    NinjaFunc f;

    for (i = 0; i < 8; i++)
    {
        f = work->field_1A40[i];
        if (f != NULL)
        {
            f(work);
        }
    }
}

void s08b_bunsin2_800CD9F0(Work *work)
{
    TARGET        *target = work->target;
    unsigned short flag   = target->damaged;

    work->field_1A34 = 0;
    if (flag & TARGET_POWER)
    {
        work->field_1A34 = target->a_mode;
        return;
    }
    if (flag & TARGET_CAPTURE)
    {
        if (target->a_mode == 0x24)
        {
            work->field_1A34 = 6;
        }
    }
}

void s08b_bunsin2_800CDA40(Work *work)
{
    SVECTOR delta;
    MAP    *map;

    GV_SubVec3(&GM_PlayerPosition, &work->control.mov, &delta);
    delta.vy = 0;
    work->field_1A28 = GV_VecDir2(&delta);
    work->field_1A2C = GV_VecLen3(&delta);
    work->field_19AC = 0;

    if ((GV_Time & 3) == 0)
    {
        map = work->control.map;
        if (HZD_OnlineHazardCheck(map->hzd, &GM_PlayerPosition, &work->control.mov, 15, 2) != 0)
        {
            work->field_19AC = 0;
            return;
        }

        if (GM_OnlineTargetCheckAny(&work->control.mov, &GM_PlayerPosition, map->index, &delta) != 0)
        {
            work->field_19AC = 0;
            return;
        }

        work->field_19AC = 1;
    }
}

void s08b_bunsin2_800CDB10(Work *work)
{
    s08b_bunsin2_800CDA40(work);
    s08b_bunsin2_800CD9F0(work);
    s08b_bunsin2_800D4ED0(work);
    s08b_bunsin2_800CD000(work);
    s08b_bunsin2_800CD990(work);
}

void s08b_bunsin2_800CDB54(int vox_code)
{
    if (GM_StreamStatus() == -1 &&
        GM_GameOverTimer == 0 &&
        GM_SnakeCurrentHealth > 0)
    {
        GM_VoxStream(vox_code, 0);
    }
}
void s08b_bunsin2_800CDBAC(Work *work)
{
    if (s08b_dword_800C3440 % 12 == 1)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
            {
                GM_VoxStream(work->field_1A98[1], 0);
            }
            s08b_dword_800C3440 = s08b_dword_800C3440 + 1;
        }
    }
    else if (s08b_dword_800C3440 % 12 == 5)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
            {
                GM_VoxStream(work->field_1A98[2], 0);
            }
            s08b_dword_800C3440 = s08b_dword_800C3440 + 1;
        }
    }
    if (s08b_dword_800C3450 == 2)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
            {
                GM_VoxStream(work->field_1A98[15], 0);
            }
            s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
        }
    }
    else if (s08b_dword_800C3450 == 4)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
            {
                GM_VoxStream(work->field_1A98[16], 0);
            }
            s08b_dword_800C3450 = s08b_dword_800C3450 + 1;
        }
    }
    else if (s08b_dword_800C3450 == 6)
    {
        if (GM_StreamStatus() == -1)
        {
            if (GM_GameOverTimer == 0 && GM_SnakeCurrentHealth > 0)
            {
                GM_VoxStream(work->field_1A98[14], 0);
            }
            s08b_dword_800C3450 = 0;
        }
    }
    s08b_dword_800C3588 = s08b_dword_800C3588 + 1;
}
void s08b_bunsin2_800CDDD8(Work *work)
{
    NinjaClone *c = &work->clones[work->field_1964];
    int i = work->field_1966 + 1;
    MAP *map;

    if (i >= c->field_0)
    {
        i = 0;
    }
    work->field_1966 = i;
    work->field_1968 = c->field_4[i];
    map = work->control.map;
    work->field_1970 = HZD_GetAddress(map->hzd, &work->field_1968, -1);
}
void s08b_bunsin2_800CDE74(Work *work)
{
    NinjaClone *clone;
    int         clone_index;
    int         point_index;

    clone_index = GV_Time % work->field_1960;
    work->field_1964 = clone_index;
    clone = &work->clones[clone_index];
    point_index = GV_Time % clone->field_0;
    work->field_1966 = point_index;
    work->field_1968 = clone->field_4[point_index];
    work->field_1970 = HZD_GetAddress(work->control.map->hzd, &work->field_1968, -1);
}

void s08b_bunsin2_800CDF68(Work *work)
{
    work->field_1968 = GM_PlayerPosition;
    work->field_1970 = GM_PlayerAddress;
}

void s08b_bunsin2_800CDFA0(Work *work)
{
    work->field_198C = work->field_1968;
    work->field_1988 = work->field_1970;
    work->field_1968 = work->field_1980;
    work->field_1970 = work->field_197C;
}

void s08b_bunsin2_800CDFF8(Work *work)
{
    work->field_1968 = work->field_198C;
    work->field_1970 = work->field_1988;
}

void s08b_bunsin2_800CE024(Work *work)
{
    work->field_1968 = s08b_dword_800C358C;
    work->field_1970 = s08b_dword_800C3594 | (s08b_dword_800C3594 << 8);
}

void s08b_bunsin2_800CE064(Work *work)
{
    work->field_1968 = s08b_dword_800C3458;
    work->field_1970 = s08b_dword_800C3454 | (s08b_dword_800C3454 << 8);
}

void s08b_bunsin2_800CE0A4(work)
Work *work;
{
    int index;

    index = GV_Time % 6;

    if (GV_DiffVec3(&s08b_dword_800C3460[index], &GM_PlayerPosition) < 3000)
    {
        index++;
        if (index >= 6)
        {
            index = 0;
        }
    }

    work->field_1968 = s08b_dword_800C3460[index];
    work->field_1970 = HZD_GetAddress(work->control.map->hzd, &work->field_1968, -1);
}
void s08b_bunsin2_800CE180(Work *work)
{
    int index;

    index = GV_Time % 4;
    index += work->field_7D8;

    if (index >= 4)
    {
        index -= 4;
    }

    work->field_1968 = s08b_dword_800C3490[index];
    work->field_1970 = HZD_GetAddress(work->control.map->hzd, &work->field_1968, -1);
}

void s08b_bunsin2_800CE21C(Work *work)
{
    int index;

    index = GV_Time % 4;

    if (GV_DiffVec3(&s08b_dword_800C34B0[index], &GM_PlayerPosition) < 3000)
    {
        index++;
        if (index >= 6)
        {
            index = 0;
        }
    }

    work->field_1968 = s08b_dword_800C34B0[index];
    work->field_1970 = HZD_GetAddress(work->control.map->hzd, &work->field_1968, -1);
}

void s08b_bunsin2_800CE2E8(Work *work)
{
    int distance1;
    int distance2;
    int index;

    distance1 = GV_DiffVec3(&s08b_dword_800C34B0[2], &GM_PlayerPosition);
    distance2 = GV_DiffVec3(&s08b_dword_800C34B0[3], &GM_PlayerPosition);

    index = 2;
    if (distance1 < distance2)
    {
        index = 3;
    }

    work->field_1968 = s08b_dword_800C34B0[index];
    work->field_1970 = HZD_GetAddress(work->control.map->hzd, &work->field_1968, -1);
}

void s08b_bunsin2_800CE398(Work *work)
{
    CONTROL *control;
    int yaw;
    int direction;
    int i;

    control = &work->control;
    yaw = GM_PlayerControl->rot.vy / 512;
    direction = GV_Time % 4;
    if (direction >= 6)
    {
        direction = (yaw + 7) / 2;
    }
    else if (direction >= 3)
    {
        direction = (yaw + 5) / 2;
    }
    else if (direction > 0)
    {
        direction = (yaw + 3) / 2;
    }
    if (direction >= 4)
    {
        direction -= 4;
    }
    work->field_1968.vy = GM_PlayerPosition.vy;
    for (i = 0; i < 4; i++)
    {
        if (direction & 1)
        {
            work->field_1968.vx = GM_PlayerPosition.vx - (short)(direction / 2 * 2000 - 1000);
            work->field_1968.vz = GM_PlayerPosition.vz;
        }
        else
        {
            work->field_1968.vx = GM_PlayerPosition.vx;
            work->field_1968.vz = GM_PlayerPosition.vz - (short)(direction / 2 * 2000 - 1000);
        }
        if (HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &work->field_1968, 15, 2) == 0)
        {
            break;
        }
        direction++;
        if (direction >= 4)
        {
            direction = 0;
        }
        if (i == 3)
        {
            work->field_1968 = control->mov;
            break;
        }
    }
    work->field_1970 = HZD_GetAddress(work->control.map->hzd, &work->field_1968, -1);
}

void s08b_bunsin2_800CE398(Work *work);

int s08b_bunsin2_800CE584(Work *work)
{
    SVECTOR  hit;
    SVECTOR  from;
    SVECTOR  to;
    CONTROL *control;
    int      direction;
    int      i;

    control = &work->control;
    direction = GV_Time % 4;
    work->field_1968.vy = 0;
    for (i = 0; i < 4; i++)
    {
        if (direction & 1)
        {
            work->field_1968.vx = control->mov.vx - (short)(direction / 2 * 6000 - 3000);
            work->field_1968.vz = control->mov.vz;
        }
        else
        {
            work->field_1968.vx = control->mov.vx;
            work->field_1968.vz = control->mov.vz - (short)(direction / 2 * 6000 - 3000);
        }
        from.vx = control->mov.vx;
        from.vy = 1000;
        from.vz = control->mov.vz;
        to.vx = work->field_1968.vx;
        to.vy = 1000;
        to.vz = work->field_1968.vz;
        if (HZD_OnlineHazardCheck(control->map->hzd, &from, &to, 15, 2) == 0)
        {
            if (direction & 1)
            {
                work->field_1968.vx = control->mov.vx - (short)(direction / 2 * 5600 - 2800);
            }
            else
            {
                work->field_1968.vz = control->mov.vz - (short)(direction / 2 * 5600 - 2800);
            }
            break;
        }
        if (GM_OnlineTargetCheckAny(&to, &from, control->map->index, &hit) != 0)
        {
            if (direction & 1)
            {
                work->field_1968.vx = control->mov.vx - (short)(direction / 2 * 5600 - 2800);
            }
            else
            {
                work->field_1968.vz = control->mov.vz - (short)(direction / 2 * 5600 - 2800);
            }
            break;
        }
        direction++;
        if (i == 3)
        {
            work->field_1968 = control->mov;
            break;
        }
        if (direction >= 4)
        {
            direction = 0;
        }
    }
    work->field_1970 = HZD_GetAddress(work->control.map->hzd, &work->field_1968, -1);
    return direction;
}

void s08b_bunsin2_800CE800(Work *work, int direction)
{
    int quadrant;
    int yaw;

    quadrant = work->control.rot.vy / 1024;
    yaw = quadrant * 1024;
    work->control.turn.vy = yaw;
    direction += 4;
    direction -= quadrant;
    if (direction >= 4)
    {
        direction -= 4;
    }

    switch (direction)
    {
    case 0:
        work->field_1B28 = yaw;
        work->field_19B0 = 1;
        break;
    case 1:
        work->field_19B0 = 2;
        break;
    case 2:
        work->field_19B0 = 4;
        break;
    case 3:
        work->field_19B0 = 3;
        break;
    }
}
int s08b_bunsin2_800CE8A0(Work *work)
{
    int n = ++work->field_19E0;
    int idx;

    if ((n + 1) % 6 == 0)
    {
        idx = (n + 1) / 6 - 1;
    }
    else
    {
        idx = (GV_Time + GM_PlayerPosition.vy) % 5;
    }

    work->field_1968 = ((SVECTOR *)&s08b_dword_800C34D0)[idx];
    work->field_1970 = HZD_GetAddress(work->control.map->hzd, &work->field_1968, -1);

    if (n % 6 == 0)
    {
        return 1;
    }
    return 0;
}

void s08b_bunsin2_800CE9BC(Work *work)
{
    int idx = work->field_19E0;
    MAP *map;

    work->field_19E0 = idx + 1;
    work->field_1968 = s08b_dword_800C34F8[idx];
    map = work->control.map;
    work->field_1970 = HZD_GetAddress(map->hzd, &work->field_1968, -1);
}
void s08b_bunsin2_800CE9BC(Work *work);

int s08b_bunsin2_800CEA34(Work *work, int address)
{
    HZD_HDL *hzd;
    HZD_ZON *zone;
    int      current_zone;
    int      target_zone;
    int      next_zone;
    int      route;

    hzd = work->control.map->hzd;
    current_zone = HZD_GetAddress(hzd, &work->field_1968, -1) & 0xFF;
    target_zone = address & 0xFF;
    next_zone = HZD_FarZoneNavigate(hzd, current_zone, target_zone, &route);

    if (route < HZD_GetRoute(hzd, current_zone, target_zone))
    {
        return -1;
    }

    zone = &hzd->def->zones[next_zone];
    work->field_1968.vx = zone->x;
    work->field_1968.vy = zone->y;
    work->field_1968.vz = zone->z;
    work->field_1970 = (next_zone << 8) | next_zone;
    work->field_198C = work->field_1968;
    work->field_1988 = work->field_1970;

    return route;
}
void s08b_bunsin2_800CEB40(Work *work)
{
    HZD_ZON *zone;
    int      index;
    int      map;

    index = HZD_GetAddress(work->control.map->hzd, &work->control.mov, -1) & 0xFF;
    map = (unsigned char)GM_PlayerAddress;

    switch (index)
    {
    case 4:
        index = (map == 11 || map == 12) ? 40 : 20;
        break;
    case 68:
        index = (map == 60) ? 63 : 4;
        break;
    case 63:
        index = (map == 15) ? 68 : 20;
        break;
    case 20:
        index = (map == 16) ? 40 : 4;
        break;
    case 40:
        index = (map == 25 || map == 29 || map == 37) ? 68 : 20;
        break;
    default:
        index = 4;
        break;
    }

    zone = &work->control.map->hzd->def->zones[index];
    work->field_1968.vx = zone->x;
    work->field_1968.vy = zone->y;
    work->field_1968.vz = zone->z;
    work->field_1970 = (index << 8) | index;
    work->field_198C = work->field_1968;
    work->field_1988 = work->field_1970;
}

int s08b_bunsin2_800CECB4(Work *work)
{
    SVECTOR  delta;
    HZD_HDL *hzd;
    HZD_ZON *zone;
    int      address;
    int      target;
    int      reachable;
    int      index;

    hzd = work->control.map->hzd;
    target = work->field_1970;
    address = HZD_GetAddress(hzd, &work->control.mov, work->field_1978);
    work->field_1978 = address;
    reachable = HZD_ReachTo(hzd, address, work->field_197C);

    if (target != work->field_1974 || reachable <= 0)
    {
        work->field_1974 = target;
        if (HZD_ReachTo(hzd, address, target) < 2)
        {
            work->field_1980 = work->field_1968;
            work->field_197C = target;
            GV_SubVec3(&work->field_1980, &work->control.mov, &delta);
            work->field_19B4 = GV_VecDir2(&delta);
            return -1;
        }

        index = HZD_Navigate(hzd, address, target, &work->control.mov);
        zone = &hzd->def->zones[index];
        work->field_1980.vx = zone->x;
        work->field_1980.vy = zone->y;
        work->field_1980.vz = zone->z;
        index &= 0xFF;
        work->field_197C = index | (index << 8);
    }

    GV_SubVec3(&work->field_1980, &work->control.mov, &delta);
    return GV_VecDir2(&delta);
}
int s08b_bunsin2_800CECB4(Work *work);

int s08b_bunsin2_800CEE18(Work *work)
{
    int ret;
    if ((work->field_19D0 & 0x1F) == 0)
    {
        work->field_1978 = -1;
        work->field_1974 = -1;
        s08b_bunsin2_800CECB4(work);
    }
    ret = s08b_bunsin2_800CECB4(work);
    work->field_19B4 = ret;
    return (unsigned int)ret >> 31;
}

int s08b_bunsin2_800CEE68(Work *work)
{
    int ret;
    if ((work->field_19D0 & 0x1F) == 0)
    {
        work->field_1978 = -1;
        work->field_1974 = -1;
        s08b_bunsin2_800CECB4(work);
    }
    ret = s08b_bunsin2_800CECB4(work);
    work->field_19B4 = ret;
    return (unsigned int)ret >> 31;
}

int s08b_bunsin2_800CEEB8(Work *work, int arg1)
{
    SVECTOR vec;
    int     dx, dz;

    dx = work->field_1968.vx - work->control.mov.vx;
    vec.vx = dx;
    dz = work->field_1968.vz - work->control.mov.vz;
    vec.vz = dz;

    if (dx > -arg1 && dx < arg1 && dz > -arg1 && dz < arg1)
    {
        return 1;
    }
    work->field_19B4 = GV_VecDir2(&vec);
    return 0;
}

int s08b_bunsin2_800CEF34(int a, int b)
{
    short *p;
    int    i;

    if (a > b)
    {
        SWAP(a, b);
    }
    p = s08b_dword_800C3510;
    for (i = 0; i < 2; i++, p += 2)
    {
        if (a == p[0] && b == p[1])
        {
            return 1;
        }
    }
    return 0;
}

int s08b_bunsin2_800CEF94(NinjaClone *p, int n, int initial)
{
    int sum = 0;
    int i;
    for (i = 0; i < n; i++)
    {
        sum += p->field_0;
        p++;
    }
    return sum + initial;
}

void s08b_bunsin2_800CEFC0(NinjaClone *clones, int val, short *out_count, short *out_rem)
{
    int cur = val;
    int count = -1;

    while (cur >= 0)
    {
        val = cur;
        count++;
        cur = val - clones->field_0;
        clones++;
    }
    *out_count = count;
    *out_rem = val;
}

typedef struct _NinjaRouteChoice
{
    unsigned char point;
    signed char next[3];
} NinjaRouteChoice;
extern NinjaRouteChoice s08b_dword_800C3518[20];

void s08b_bunsin2_800CEFF4(Work *work)
{
    int value;
    int i;
    int count;
    int choice;
    value = s08b_bunsin2_800CEF94(work->clones, work->field_1964, work->field_1966);
    for (i = 0; i < 20; i++)
    {
        if (s08b_dword_800C3518[i].point == value)
        {
            count = 0;
            while (s08b_dword_800C3518[i].next[count++] >= 0 && count < 3)
            {
            }
            count--;
            choice = (GV_Time + GV_RandU(8)) % count;
            s08b_bunsin2_800CEFC0(work->clones, s08b_dword_800C3518[i].next[choice], &work->field_1964, &work->field_1966);
            work->field_1968 = work->clones[work->field_1964].field_4[work->field_1966];
            break;
        }
    }
}

int s08b_bunsin2_800CF150(Work *work)
{
    CONTROL *control;

    control = &work->control;

    if (work->field_1A2C < 0x3E8 && GV_DiffDirAbs(control->rot.vy, work->field_1A28) < 0x400)
    {
        if (HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &control->mov, HZD_CHK_ALL, 2))
        {
            return 0;
        }

        if (GV_Time & 1)
        {
            return 0xD;
        }

        return 0x10;
    }

    if (work->field_1A2C < 0x7D0 && GV_DiffDirAbs(control->rot.vy, work->field_1A28) < 0x200)
    {
        if (HZD_OnlineHazardCheck(control->map->hzd, &GM_PlayerPosition, &control->mov, HZD_CHK_ALL, 2))
        {
            return 0x12;
        }

        return 0xC;
    }

    return 0;
}

int s08b_bunsin2_800CF254(Work *work)
{
    int state;

    state = work->field_1A34;
    if (state != 0)
    {
        switch (state)
        {
        case 2:
            s08b_bunsin2_800CE21C(work);
            work->field_19C8 = 7;
            work->field_19CC = 5;
            work->field_1A38 = state;
            break;
        case 1:
            work->field_19C8 = 7;
            work->field_19CC = 0x17;
            work->field_1A38 = state;
            break;
        case 3:
        case 4:
            work->field_19C8 = 7;
            work->field_19CC = 0x17;
            work->field_1A38 = 3;
            break;
        }
        return 1;
    }

    if (work->field_19CC != 3 && work->field_19CC != 4 && (GM_GameStatus & 1))
    {
        work->field_19C8 = 9;
        work->field_19CC = 0x1D;
        return 1;
    }

    return 0;
}
