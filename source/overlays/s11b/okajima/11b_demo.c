#include "linkvar.h"
#include "bullet/blast.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "mts/mts.h"
#include "takabe/fadeio.h"
VECTOR body_scale = {4096, 4096, 4096};
#include "okajima/blurpure.h"
#include "okajima/red_alrt.h"

typedef struct _Work
{
    GV_ACT   actor;
    int      name;
    int      map;
    DG_PRIM *prim;
    SVECTOR  vertices[2560];
    int      f242C[16];
    OBJECT   objects[16];
    MATRIX   light[2];
    int      f34BC[16];
    SVECTOR  f3504[16];
    SVECTOR  f3594[16];
    int      f3624[16];
    int      f366C[16];
    int      f36B4[640];
    SVECTOR  f3B34;
    SVECTOR  f3B3C;
    SVECTOR  f3B44;
    SVECTOR  f3B4C;
    SVECTOR  f3B54;
    SVECTOR  f3B5C;
    char     pad3B64[8];
    int      f3B6C;
    int      f3B70;
    int      f3B74;
    int      f3B78;
    char     pad3B80[8];
    int      f3B88;
    int      proc_id;
    int      f3B90;
    int      f3B98;
} Work;

#define EXEC_LEVEL  GV_ACTOR_PREV

#define BODY_DATA   GV_StrCode("stn_fr")
#define BODY_FLAG   ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_GBOUND | DG_FLAG_ONEPIECE )



extern GM_CameraSystemWork        GM_Camera;
extern UnkCameraStruct2 gUnkCameraStruct2_800B7868;

void  NewAnime_8005E774(SVECTOR *pos);
void *NewBlastLine(int arg0, int arg1, int arg2, SVECTOR *arg3, SVECTOR *arg4);

void s11b_demo_800CAAEC(Work *work, POLY_FT4 *packs, int n_packs, DG_TEX *tex)
{
    int *f36B4;

    f36B4 = work->f36B4;
    while (--n_packs >= 0)
    {
        *f36B4++ = 0;

        setPolyFT4(packs);
        setSemiTrans(packs, 1);
        setRGB0(packs, 0, 0, 0);
        DG_SetPacketTexture4(packs, tex);
        packs->tpage |= (1 << 5);
        packs++;
    }
}

void s11b_demo_800CAB84(Work *work)
{
    POLY_FT4 *packs;
    int       i;
    int       shade;

    packs = work->prim->packs[GV_Clock];
    for (i = 0; i < 640; i++)
    {
        if (work->f36B4[i] <= 0)
        {
            work->f36B4[i] = 0;
            shade = 0;
        }
        else
        {
            shade = (work->f36B4[i] * 255) / 40;
            work->f36B4[i]--;
        }

        setRGB0(packs, shade, shade, shade);
        packs++;
    }
}

int s11b_demo_800CAC10(Work *work)
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    tex = DG_GetTexture(GV_StrCode("plasma"));
    if (!tex)
    {
        return -1;
    }

    work->prim = prim = GM_MakePrim(DG_PRIM_POLY_FT4, 640, work->vertices, NULL);
    if (!prim)
    {
        return -1;
    }

    prim->raise = 200;

    s11b_demo_800CAAEC(work, prim->packs[0], 640, tex);
    s11b_demo_800CAAEC(work, prim->packs[1], 640, tex);
    return 0;
}

void s11b_demo_800CACDC(SVECTOR *a, SVECTOR *b, SVECTOR *out)
{
    SVECTOR diff;
    int     dy;

    GV_SubVec3(b, a, &diff);
    out->vy = ratan2(diff.vx, diff.vz) & 0xFFF;

    dy = diff.vy;
    diff.vy = 0;

    out->vx = ratan2(GV_VecLen3(&diff), dy) & 0xFFF;
    out->vz = 0;
}

void s11b_demo_800CAD58(SVECTOR *vec, SVECTOR *pos, int len)
{
    vec->vx = (vec->vx * (len - 1) + pos->vx) / len;
    vec->vy = (vec->vy * (len - 1) + pos->vy) / len;
    vec->vz = (vec->vz * (len - 1) + pos->vz) / len;
}

void s11b_demo_800CAE40(Work *work)
{    
    DG_LookAt(DG_Chanl(0), &work->f3B54, &work->f3B5C, 320);
    GM_Camera.interp_mode = 0;
    GM_Camera.zoom = 320;
    gUnkCameraStruct2_800B7868.position = work->f3B54;
    gUnkCameraStruct2_800B7868.target = work->f3B5C;
}

void s11b_demo_800CAED8(void)
{
    SVECTOR col0;
    SVECTOR col1;

    setVector(&col0, 32, 32, 32);
    setVector(&col1, 8, 8, 8);

    NewRedAlert2(0, 1, &col0, &col1, 1, 15);
}

void s11b_demo_800CAF34(SVECTOR *pos, int se_id)
{
    GM_SeSetMode(pos, se_id, GM_SEMODE_BOMB);
}

void s11b_demo_800CAF54(Work *work, SVECTOR *src, int idx)
{
    SVECTOR *dst;
    SVECTOR *prev;
    int      cnt;
    int      n;
    int      i;

    cnt = work->f242C[idx];
    n = idx * 40 + cnt;
    work->f36B4[n] = 40;
    i = n * 4;
    dst = &work->vertices[i];
    if (cnt == 0)
    {
        i = (idx + 1) * 160 - 4;
    }
    else
    {
        i -= 4;
    }
    prev = &work->vertices[i];
    if (++work->f242C[idx] >= 40)
    {
        work->f242C[idx] = 0;
    }
    *dst++ = *src;
    *dst++ = *prev++;
    dst[0] = *src;
    dst[0].vy -= 100;
    dst[1] = prev[1];
}


void s11b_demo_800CB080(Work *work)
{
    SVECTOR sp18;
    SVECTOR sp20;
    SVECTOR sp28;
    SVECTOR sp30;
    SVECTOR sp38;
    SVECTOR *pos;
    SVECTOR *speed;
    OBJECT *body;
    int *state;
    int *spin;
    int *turn;
    int i;
    int delta;
    int delta2;

    GM_CurrentMap = work->map;
    switch (work->f3B6C)
    {
    case 0:
        GM_SeSet2(0, 63, 42);
        work->f3B70 = 40;
        work->f3B44.vx = 4045;
        work->f3B44.vy = 1117;
        work->f3B44.vz = 26881;
        work->f3B4C.vx = -6287;
        work->f3B4C.vy = 8057;
        work->f3B4C.vz = 15429;
        work->f3B6C = 1;
        work->f3B54 = gUnkCameraStruct2_800B7868.position;
        work->f3B5C = gUnkCameraStruct2_800B7868.target;
        s11b_demo_800CAF34(&work->f3B4C, 190);
        /* fallthrough */
    case 1:
        if (work->f3B70 > 20)
        {
            GM_PadVibration = GV_RandU(2);
            GM_PadVibration2 = (work->f3B70 - 20) * 12;
        }
        if (GV_RandU(128) == 0)
        {
            s11b_demo_800CAF34(&work->f3B4C, 189);
        }
        s11b_demo_800CAD58(&work->f3B54, &work->f3B44, 8);
        s11b_demo_800CAD58(&work->f3B5C, &work->f3B4C, 8);
        if (work->f3B70 < 0)
        {
            s11b_demo_800CAF34(&work->f3B4C, 190);
            work->f3B6C = 2;
            work->f3B70 = 90;
            work->f3B4C.vx = -10418;
            work->f3B4C.vy = 13712;
            work->f3B4C.vz = 15869;
            work->f3B44.vx = -11662;
            work->f3B44.vy = 15703;
            work->f3B44.vz = 29801;
        }
        break;
    case 2:
        if (GV_RandU(128) == 0)
        {
            s11b_demo_800CAF34(&work->f3B4C, 189);
        }
        s11b_demo_800CAD58(&work->f3B54, &work->f3B44, 16);
        s11b_demo_800CAD58(&work->f3B5C, &work->f3B4C, 16);
        work->f3B44.vx -= 30;
        work->f3B4C.vx += 50;
        work->f3B44.vy -= 35;
        work->f3B4C.vy -= 40;
        work->f3B44.vz -= 100;
        work->f3B4C.vz -= 100;
        if (work->f3B70 < 0)
        {
            s11b_demo_800CAF34(&work->f3B4C, 190);
            work->f3B6C = 3;
            work->f3B70 = 41;
            work->f3B4C = GM_PlayerPosition;
            work->f3B44.vx = 9200;
            work->f3B44.vy = 4000;
            work->f3B44.vz = 29000;
            setVector(&sp28, 255, 255, 255);
            NewFadeInOut(2, 40);
        }
        break;
    case 3:
        s11b_demo_800CAD58(&work->f3B54, &work->f3B44, 16);
        s11b_demo_800CAD58(&work->f3B5C, &work->f3B4C, 8);
        if (work->f3B70 < 0)
        {
            GV_DestroyActor(work);
        }
        break;
    }

    pos = work->f3504;
    speed = work->f3594;
    body = work->objects;
    state = work->f34BC;
    spin = work->f3624;
    turn = work->f366C;
    sp20 = DG_ZeroVector;
    for (i = 0; i < 16;)
    {
        switch (*state)
        {
        case 0:
            DG_InvisibleObjs(body->objs);
            if (GV_RandU(32) == 0 || work->f3B6C >= 3)
            {
                *state = 1;
                s11b_demo_800CAF34(pos, 180);
                work->f242C[i] = 0;
                switch (work->f3B98)
                {
                case 0:
                    s11b_demo_800CAF34(&work->f3B4C, 188);
                    work->f3B98++;
                    break;
                case 1:
                    s11b_demo_800CAF34(&work->f3B4C, 193);
                    work->f3B98++;
                    break;
                case 2:
                    s11b_demo_800CAF34(&work->f3B4C, 194);
                    work->f3B98 = 0;
                    break;
                }
            }
            break;
        case 1:
            DG_VisibleObjs(body->objs);
            sp20.vz = *spin + *turn;
            delta = i / 2 + 10;
            *spin += delta;
            delta2 = i + 25;
            *turn += delta2;
            pos->vx += speed->vx;
            pos->vy += speed->vy;
            pos->vz += speed->vz;
            sp38 = *pos;
            sp38.vx += speed->vx;
            sp38.vy += speed->vy;
            sp38.vz += speed->vz;
            sp18.vx = i * 10 + 60;
            sp18.vy = 0;
            sp18.vz = 0;
            DG_SetPos2(pos, &sp20);
            DG_PutVector(&sp18, pos, 1);
            NewAnime_8005E774(pos);
            sp20.vz = *spin + *turn;
            DG_SetPos2(&sp38, &sp20);
            DG_PutVector(&sp18, &sp38, 1);
            sp38.vy -= 50;
            s11b_demo_800CACDC(&sp38, pos, &sp30);
            DG_SetPos2(&sp38, &sp30);
            GM_ActObject2(body);
            if (GV_RandU(2) != 0)
            {
                body->objs->light->t[0] = 255;
                body->objs->light->t[1] = 255;
                body->objs->light->t[2] = 255;
            }
            else
            {
                body->objs->light->t[0] = 128;
                body->objs->light->t[1] = 128;
                body->objs->light->t[2] = 128;
            }
            ScaleMatrix(&body->objs->world, &body_scale);
            s11b_demo_800CAF54(work, pos, i);
            if (pos->vz < 6800 && pos->vx < 3000 && pos->vx > -5000)
            {
                *state = 2;
                s11b_demo_800CAED8();
                DG_InvisibleObjs(body->objs);
                sp18.vx = (i * 1348) % 2048 + 4000;
                sp18.vy = (i * 1933) % 2048 + 4000;
                sp18.vz = 0;
                sp20.vy = (i * 1633) % 4096;
                DG_SetPos2(&DG_ZeroVector, &sp20);
                DG_PutVector(&sp18, &sp18, 1);
                DG_SetPos2(pos, &sp30);
                DG_PutVector(&sp18, &sp18, 1);
                sp18.vy -= 3000;
                NewBlastLine(4, 16, 3000, pos, &sp18);
                work->f3B90 = GV_RandU(16) + 20;
                s11b_demo_800CAF34(pos, 192);
                s11b_demo_800CAF34(pos, 41);
            }
            else if (pos->vz < 6800)
            {
                *state = 2;
                s11b_demo_800CAED8();
                DG_InvisibleObjs(body->objs);
                sp18.vx = (i * 1433) % 1024 - 512;
                sp18.vy = (i * 1133) % 1024 - 512;
                sp18.vz = 0;
                sp20.vy = (i * 1933) % 4096;
                DG_SetPos2(pos, &sp20);
                DG_PutVector(&sp18, &sp18, 1);
                AN_Blast_Single(&sp18);
            }
            break;
        case 2:
            DG_InvisibleObjs(body->objs);
            if (GV_RandU(64) == 0) GM_SeSet2(0, 255, 187);
            if (GV_RandU(128) == 0) GM_SeSet2(0, 255, 39);
            if (GV_RandU(256) == 0) GM_SeSet2(0, 255, 40);
            break;
        }
        i++;
        pos++;
        body++;
        speed++;
        state++;
        spin++;
        turn++;
    }
    s11b_demo_800CAB84(work);
    if (work->f3B90 > 0)
    {
        work->f3B90--;
        GM_PadVibration = GV_RandU(2);
        GM_PadVibration2 = work->f3B90 * 255 / 42;
    }
    s11b_demo_800CAE40(work);
    work->f3B88++;
    work->f3B70--;
}

static void Die(Work *work)
{
    int i;

    GM_FreePrim(work->prim);

    for (i = 0; i < 16; i++)
    {
        GM_FreeObject(&work->objects[i]);
    }

    GM_GameStatus &= ~STATE_PADRELEASE;

    GCL_ForceExecProc(work->proc_id, NULL);
}

static int GetResources(Work *work, int name, int map)
{
    SVECTOR  sp10;
    SVECTOR  sp18[4];
    OBJECT  *body;
    int      i, j;
    SVECTOR *sp40;
    SVECTOR *sp44;
    int     *sp48;
    int     *sp4C;
    int     *sp50;
    int     *sp54;
    SVECTOR *var_s0;
    char    *opt;

    var_s0 = work->vertices;

    sp40 = work->f3504;
    sp44 = work->f3594;

    body = work->objects;

    sp48 = work->f34BC;
    sp4C = work->f3624;
    sp50 = work->f366C;
    sp54 = work->f36B4;

    GM_CurrentMap = map;

    work->name = name;
    work->map = map;

    work->f3B34.vx = -18000;
    work->f3B34.vz = 26000;

    work->f3B3C.vx = -3000;
    work->f3B3C.vy = 4000;
    work->f3B3C.vz = 5000;

    for (i = 0; i < 16;)
    {
        GM_InitObject(body, BODY_DATA, BODY_FLAG, 0);
        GM_ConfigObjectJoint(body);
        GM_ConfigObjectLight(body, work->light);

        sp48[0] = 0;
        sp4C[0] = (i * 633) % 4096;
        sp50[0] = (i * 733) % 4096;
        sp54[0] = 0;

        work->f3B34.vx += i * 50;
        work->f3B34.vy = 17000 + (i * 1433) % 4096;
        *sp40 = work->f3B34;
        sp10 = work->f3B3C;
        sp10.vx += (i * 1223) % 4096;
        sp10.vx -= 2048;
        sp10.vy += i * 512;
        sp10.vz += (i * 1493) % 4096;
        sp10.vz -= 2048;

        sp44->vx = (sp10.vx - sp40->vx) / (i + 50);
        sp44->vy = (sp10.vy - sp40->vy) / (i + 50);
        sp44->vz = (sp10.vz - sp40->vz) / (i + 50);

        sp18[0] = work->f3B34;
        sp18[1] = work->f3B34;

        sp18[2] = work->f3B34;
        sp18[2].vy -= 100;

        sp18[3] = work->f3B34;
        sp18[3].vy -= 100;

        for (j = 0; j < 40; j++)
        {
            *var_s0++ = sp18[0];
            *var_s0++ = sp18[1];
            *var_s0++ = sp18[2];
            *var_s0++ = sp18[3];
        }

        i++;
        sp40++;
        sp44++;
        body++;
        sp48++;
        sp4C++;
        sp54++;

        // BUG: missing increment
        // sp50++;
    }

    work->f3B3C.vz = -30000;

    opt = GCL_GetOption('p');
    if (opt)
    {
        work->proc_id = GCL_StrToInt(opt);
    }

    work->f3B88 = 0;
    work->f3B6C = 0;
    work->f3B70 = 0;
    work->f3B74 = 0;
    work->f3B78 = 0;
    work->f3B90 = 0;

    GM_GameStatus |= STATE_PADRELEASE;


    GM_GameStatus |= ( STATE_RADAR_OFF | STATE_MENU_OFF | STATE_LIFEBAR_OFF );

    if (s11b_demo_800CAC10(work) < 0)
    {
        return -1;
    }


    if (GM_CurrentItemId == IT_Scope  ||
        GM_CurrentItemId == IT_Camera ||
        GM_CurrentItemId == IT_NVG    ||
        GM_CurrentItemId == IT_ThermG)
    {
        GM_CurrentItemId = IT_None;
    }

    if (GM_CurrentWeaponId == WP_Rifle ||
        GM_CurrentWeaponId == WP_Stinger)
    {
        GM_CurrentWeaponId = WP_None;
    }

    work->f3B98 = 0;


    return 0;
}

void *NewStage11BDemo(int name, int where)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work)
    {
        GV_SetNamedActor(work, s11b_demo_800CB080, Die, "11b_demo.c");

        if (GetResources(work, name, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}
