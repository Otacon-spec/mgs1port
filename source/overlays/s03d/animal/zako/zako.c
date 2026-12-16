#include "zako_internal.h"

void Zako_800CCAB0(DG_OBJS *objs, DG_DEF *def)
{
    DG_OBJ *obj;
    int i;

    DG_FreeObjsPacket(objs, 0);
    DG_FreeObjsPacket(objs, 1);

    objs->def = def;
    obj = objs->objs;
    for (i = 0; i < 16; i++)
    {
        obj->model = &def->model[i];
        obj->n_packs = def->model[i].n_faces;
        obj++;
    }
}

void s03d_800CCB2C(Work *work)
{
    if (*(int *)((char *)work + 0xB00) != 0)
    {
        if ( GM_GameStatus & (GAME_FLAG_BIT_07 | STATE_BEHIND_CAMERA) || GM_Camera.first_person )
        {
            if (work->lod != 1)
            {
                work->lod = 1;
                Zako_800CCAB0(work->body.objs, work->models[1]);
            }
        }
        else
        {
            if (work->lod != 0)
            {
                work->lod = 0;
                Zako_800CCAB0(work->body.objs, work->models[0]);
            }
        }

        DG_VisibleObjs(work->body.objs);
        DG_VisibleObjs(work->weapon.objs);
        **(int **)((char *)work + 0xA9C) = 1;
        **(int **)((char *)work + 0xAA4) = 1;
    }
    else
    {
        DG_InvisibleObjs(work->body.objs);
        DG_InvisibleObjs(work->weapon.objs);
        **(int **)((char *)work + 0xA9C) = 0;
        **(int **)((char *)work + 0xAA4) = 0;
    }
}

void s03d_800CCC54(Work *work)
{
    CONTROL *control;

    control = &work->control;

    GM_ActControl(control);
    GM_ActObject2(&work->body);

    DG_GetLightMatrix2(&control->mov, work->light);

    s03d_800D153C(work);
    GM_MoveTarget(work->field_8FC, &control->mov);

    if (s03d_dword_800DC2F8 == 13 && ZAKOCOM_MGR->entries[work->param.fAF8].field_4 == 1)
    {
        GV_DestroyActor(work);
    }

    s03d_800CCB2C(work);
}

void Zako_800CCCF4(Work *work)
{
    TARGET *t = work->field_8FC;
    int     b14 = work->param.life;
    int     b16 = work->param.max_life;

    GM_SetTarget(t, 0x9E, 2, (SVECTOR *)&s03d_dword_800C39B0);
    GM_SetPowerTarget(t, 1, -1, b14, b16, (SVECTOR *)&s03d_dword_800C39B8);
    GM_SetCaptureTarget(t, -1, b16, NULL, NULL);
    GM_TargetBody(t, &work->body.objs->objs[1].world);
    GM_SetTarget(&work->field_900, 4, 1, (SVECTOR *)&s03d_dword_800C39C0);
    GM_SetPowerTarget(&work->field_900, 7, 5, 0, 3, (SVECTOR *)&s03d_dword_800C39C8);
}
void Zako_800CCDE0(Work *work)
{
    short *p = (short *)&work->field_8C8;

    GV_ZeroMemory(p, 0x20);
    work->field_8C8 = 0;
    p[0x0D] = 0x1C2;
    p[0x0E] = 1;
    work->field_8E8 = 0;
    work->field_8EC = 0;
    work->field_8F0 = 0;
    work->field_8F4 = 0;
}

int s03d_800CCE3C(Work *work, int name, int where)
{
    int      i;
    CONTROL *control;
    OBJECT  *body;
    OBJECT  *weapon;
    SVECTOR  shadow;
    int      model;
    int      motion;

    control = &work->control;
    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }

    GM_ConfigControlString(control, GCL_GetOption('p'), GCL_GetOption('d'));
    GM_ConfigControlAttribute(control, RADAR_SIGHT | RADAR_VISIBLE);
    GM_ConfigControlInterp(control, 4);

    body = &work->body;
    weapon = &work->weapon;
    model = GV_StrCode(s03d_dword_800DB3C4);
    motion = GV_StrCode(s03d_dword_800DB3D0);

    GM_InitObject(body, model, 0x32D, motion);
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, GV_StrCode(s03d_dword_800DB3D0), work->m_segs1,
                           work->m_segs2, control, work->rots);
    GM_ConfigObjectLight(body, work->light);

    work->models[1] = body->objs->def;
    work->models[0] = GV_GetCache(GV_CacheID(0xC37, 'k'));
    work->lod = 1;
    work->hom = GM_AllocHomingTarget(&body->objs->objs[6].world, control);

    GM_InitObject(weapon, GV_StrCode(s03d_dword_800DB3D8), 0x6D, 0);
    GM_ConfigObjectLight(weapon, work->light);
    GM_ConfigObjectRoot(weapon, body, 4);

    for (i = 0; i < 0; i++)
    {
        work->field_AA8[i] = 0;
    }

    shadow.vx = 0;
    shadow.vy = 6;
    shadow.vz = 12;
    shadow.pad = 15;
    work->shadow = NewShadow2(control, body, shadow, &work->enable_shadow);
    work->glight = NewGunLight(&body->objs->objs[4].world, &work->enable_glight);

    Zako_800D0EF0(work, 0);
    Zako_800CCDE0(work);
    return 0;
}

void s03d_800CD054(Work *work)
{
    ZakoCom_800D4050(work->param.fAF8);
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body);
    GM_FreeObject(&work->weapon);
    GM_FreeTarget(work->field_8FC);
    GV_DestroyActor(work->glight);
    GV_DestroyActor(work->shadow);
    GM_FreeHomingTarget(work->hom);
}

int s03d_800CD0C8(Work *work)
{
    PARAM   *param;
    HZD_PAT *patrol;
    HZD_PTP *points;
    int      i;

    param = &work->param;

    patrol = work->control.map->hzd->def->routes;
    patrol += param->roots[param->c_root];

    work->n_nodes = patrol->n_points;

    if (work->n_nodes <= 0)
    {
        return -1;
    }

    points = patrol->points;
    for (i = 0; i < work->n_nodes; i++)
    {
        work->nodes[i].vx = points->x;
        work->nodes[i].vy = points->y;
        work->nodes[i].vz = points->z;
        work->nodes[i].pad = points->command;
        points++;
    }
    return 0;
}

int Zako_800CD16C(char *opt, char *out)
{
    int count = 0;
    char *str;

    while ((str = GCL_NextStr()) != NULL)
    {
        *out++ = GCL_StrToInt(str);
        count++;
    }
    return count;
}

void s03d_800CD1C4(Work *work, int name, int where)
{
    char *opt;
    int   i;
    int   addr;
    int   value;
    char *mode;

    s03d_800CCE3C(work, name, where);
    work->param.fAF8 = ZakoCom_800D3FF4((ZakoActor *)work);
    if (work->param.fAF8 < 0)
    {
        fprintf(0, s03d_dword_800DB3E0);
    }

    work->field_B04 = ZakoCom_800D4038();
    work->param.roots[0] = 0;
    work->param.c_root = 0;

    opt = GCL_GetOption('r');
    if (opt)
    {
        if (Zako_800CD16C(opt, work->param.roots) >= 4)
        {
            fprintf(0, s03d_dword_800DB3F8);
        }
    }

    switch (work->param.fAF8)
    {
    case 0:
        work->field_B64 = 3000;
        break;
    case 1:
        work->field_B64 = 4000;
        break;
    case 2:
        work->field_B64 = 7000;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        work->field_B64 = 8000;
        break;
    default:
        break;
    }

    work->param.life = 192;
    opt = GCL_GetOption('l');
    if (opt)
    {
        work->param.life = GCL_StrToInt(opt);
    }

    value = 255;
    work->param.max_life = value;
    opt = GCL_GetOption('f');
    if (opt)
    {
        work->param.max_life = GCL_StrToInt(opt);
    }

    work->param.faint = 40;
    opt = GCL_GetOption('z');
    if (opt)
    {
        work->param.faint = GCL_StrToInt(opt);
    }

    work->param.fAF9 = 'A';
    opt = GCL_GetOption('b');
    if (opt)
    {
        work->param.fAF9 = GCL_StrToInt(opt);
    }

    work->param.defends[work->param.c_root] = value;
    opt = GCL_GetOption('n');
    if (opt)
    {
        if (Zako_800CD16C(opt, work->param.defends) >= 4)
        {
            fprintf(0, s03d_dword_800DB420);
        }
    }

    work->param.fAFA = 'A';
    opt = GCL_GetOption('a');
    if (opt)
    {
        work->param.fAFA = GCL_StrToInt(opt);
    }
    if (work->param.fAFA == 'S')
    {
        Zako_800D0EF0(work, 1);
    }

    fprintf(0, s03d_dword_800DB448, work->param.life, work->param.max_life, work->param.fAF9,
            work->param.fAFA);
    if (s03d_800CD0C8(work) < 0)
    {
        fprintf(1, s03d_dword_800DB46C);
    }

    work->field_8FC = GM_AllocTarget();
    if (work->field_8FC != NULL)
    {
        Zako_800CCCF4(work);
    }

    work->field_AC8 = 0;
    work->field_ACA = 0;
    work->field_ACC = 0;
    work->field_ACE = 0;
    work->field_AD0 = 0;
    work->field_AD4 = 0;
    work->field_B48 = work->nodes[0];
    work->field_B5C = HZD_GetAddress(work->control.map->hzd, &work->field_B48, -1);
    work->field_B22 = 0x200;
    work->field_B24 = 4000;
    work->field_B28 = 0;
    work->field_B20 = 0;
    work->field_AE8 = 0;
    work->field_AE4 = 0;
    work->field_B60 = GM_CurrentMap;
    work->field_B34 = *(SVECTOR *)&s03d_dword_800C39A8;
    *(void **)((char *)work + 0xAF0) = NULL;
    work->control.mov = work->nodes[0];
    work->field_AF6 = 0;
    work->field_AF8 = 0;
    work->field_B00 = 1;
    work->field_BA0 = 0;

    i = 7;
    mode = (char *)work + i;
    for (; i >= 0; i--)
    {
        mode[0xB2C] = 0;
        mode--;
    }

    work->field_B2C[7] = 0x17;
    work->field_B2C[4] = -1;
    GM_ConfigControlRadarparam(&work->control, 0, 0x200, 4000, 0);

    work->field_B40 = work->nodes[0];
    work->field_B54 = GM_CurrentMap;
    addr = HZD_GetAddress(work->control.map->hzd, &work->control.mov, -1);
    work->field_B50 = addr;
    work->field_B74 = addr;
    work->field_B58 = addr;
    work->field_B80 = work->field_B40;
}

const char s03d_dword_800DB4AC[] = "zako.c";

static void *NewZako_800CD5A0(int name, int where, int argc, char **argv)
{
    Work *work;

    work = GV_NewActor(4, 0xBA4);
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, s03d_800CCC54, s03d_800CD054, s03d_dword_800DB4AC);
        s03d_800CD1C4(work, name, where);
    }
    return work;
}

#ifdef MGS_PC_PORT
/* The stage chara table names NewZako_800CD5A0 by address only; the PC build
   needs a linkable symbol (pc_port/tools/gen_chara_fixups.py). */
void *mgs_pc_NewZako(int name, int where, int argc, char **argv)
{
    return NewZako_800CD5A0(name, where, argc, argv);
}
#endif
