#include "common.h"
#include "game/game.h"
#include "enemy/enemy.h"
#include "mts/mts.h" // for fprintf
#include "libgcl/libgcl.h" // for GCL_NextStr, GCL_StrToInt
#include "game/vibrate.h" // for NewPadVibration
#include "linkvar.h"
#include "takabe/cineutil.h"

SVECTOR s03d_dword_800C3B88 = {30000, 30000, 30000};

int s03d_dword_800C3B90 = 0x00001F40;
int s03d_dword_800C3B94 = 0x000003E8;
unsigned char s03d_dword_800C3B98[4] = {1, 1, 0, 0};
unsigned char s03d_dword_800C3B9C[4] = {255, 1, 0, 0};
int s03d_dword_800C3BA0 = 0x00000BB8;
int s03d_dword_800C3BA4 = 0x00000FA0;
int s03d_dword_800C3BA8 = 0x00001B58;
int s03d_dword_800C3BAC = 0x00001F40;
int s03d_dword_800C3BB0 = 0x00001F40;
int s03d_dword_800C3BB4 = 0x00001F40;
int s03d_dword_800C3BB8 = 0x00001F40;
int s03d_dword_800C3BBC = 0x00001F40;
int s03d_dword_800C3BC0 = 0x00000000;

extern int s03d_dword_800DC2E0;
extern int s03d_dword_800DC2E8;
extern int s03d_dword_800DC2EC;
extern int s03d_dword_800DC2F0;
extern int s03d_dword_800DC2F4;
extern int s03d_dword_800DC2F8;
extern int s03d_dword_800DC310;
extern int s03d_dword_800DC31C;
extern int s03d_dword_800DC454;
extern int s03d_dword_800DC370;
extern int s03d_dword_800DC378;
extern const char s03d_dword_800DBB48[];
extern const char s03d_dword_800DBB54[];
extern const char s03d_dword_800DBB64[];
extern const char s03d_dword_800DBB74[];
extern const char s03d_dword_800DBB88[];
extern const char s03d_dword_800DBB98[];
extern const char s03d_dword_800DBBA0[];
extern const char s03d_dword_800DBBAC[];
extern const char s03d_dword_800DBBC0[];

extern unsigned char s03d_dword_800C3B98[4];
extern unsigned char s03d_dword_800C3B9C[4];
extern int s03d_dword_800DC2F4;
extern int s03d_dword_800DC2FC;
extern int s03d_dword_800DC300;
extern SVECTOR s03d_dword_800DC308;
extern int s03d_dword_800DC424;
extern int s03d_dword_800C3BA0;
extern const char s03d_dword_800DBC50[];
extern CONTROL *GM_WhereList[96];
extern unsigned short GM_WeaponTypes[];
extern unsigned short GM_ItemTypes[];

typedef struct _ZakoActor
{
    char            pad_0[0xAE8];
    short           field_AE8;      /* 0xAE8 */
    char            pad_AEA[0xB28 - 0xAEA];
    int             field_B28;      /* 0xB28 */
    char            pad_B2C[0xB64 - 0xB2C];
    int             field_B64;      /* 0xB64 */
    char            pad_B68[0xB90 - 0xB68];
    int             field_B90;      /* 0xB90 */
} ZakoActor;

typedef struct _ZakoComEntry
{
    int             field_0;        /* 0x00 */
    int             field_4;        /* 0x04 */
    int             field_8;        /* 0x08 */
    ZakoActor      *field_C;        /* 0x0C - zako actor work */
} ZakoComEntry;                     /* 0x10 */

typedef struct _ZakoComMgr
{
    int             field_0;        /* 0x00 */
    int             field_4;        /* 0x04 */
    int             count;          /* 0x08 */
    int             field_C;        /* 0x0C */
    int             field_10;       /* 0x10 */
    int             field_14;       /* 0x14 */
    int             field_18;       /* 0x18 */
    int             field_1C;       /* 0x1C */
    int             field_20;       /* 0x20 */
    int             field_24;       /* 0x24 */
    int             field_28;       /* 0x28 */
    SVECTOR         field_2C;       /* 0x2C */
    short           field_34;       /* 0x34 */
    short           field_36;       /* 0x36 */
    short           field_38[4];    /* 0x38 */
    int             field_40[8];    /* 0x40 */
    int             field_60;       /* 0x60 */
    MAP            *field_64;       /* 0x64 */
    short           field_68;       /* 0x68 */
    short           field_6A;       /* 0x6A */
    short           field_6C;       /* 0x6C */
    short           field_6E;       /* 0x6E */
    char            pad_70[0x8C - 0x70];
    ZakoComEntry    entries[8];     /* 0x8C - 0x10C */
    int             field_10C;      /* 0x10C */
    int             field_110;      /* 0x110 */
    int             field_114;      /* 0x114 */
    int             field_118;      /* 0x118 */
    int             field_11C;      /* 0x11C */
    int             field_120;      /* 0x120 */
    int             field_124[8];   /* 0x124 */
} ZakoComMgr;

#define ZAKOCOM_MGR ((ZakoComMgr *)&s03d_dword_800DC310)

extern const char s03d_dword_800DBBF0[];
extern int printf(const char *format, ...);
extern int s03d_dword_800C3BC0;
void s03d_800D42DC(void);
int s03d_800D46F8(int cmd);

int ZakoCom_800D3FF4(ZakoActor *actor)
{
    ZakoComMgr *mgr = ZAKOCOM_MGR;
    int i;

    for (i = 0; i < 8; i++)
    {
        if (mgr->entries[i].field_C == 0)
        {
            mgr->entries[i].field_C = actor;
            mgr->entries[i].field_4 = 2;
            return i;
        }
    }
    return -1;
}
int ZakoCom_800D4038(void)
{
    int v = s03d_dword_800DC2E0;

    s03d_dword_800DC2E0 = v + 1;
    return v;
}

void ZakoCom_800D4050(int idx)
{
    ZakoComMgr *mgr = ZAKOCOM_MGR;

    mgr->entries[idx].field_C = 0;
    mgr->entries[idx].field_4 = 1;
}

void ZakoCom_800D4070(int value)
{
    s03d_dword_800DC2EC = value;
}

void ZakoCom_800D407C(int value)
{
    s03d_dword_800DC2E8 = value;
}
void ZakoCom_800D4088(void)
{
    ZakoComMgr *mgr = ZAKOCOM_MGR;

    mgr->field_24 = s03d_dword_800DC2FC;
    mgr->field_2C = s03d_dword_800DC308;
    mgr->field_28 = s03d_dword_800DC300;
}
void ZakoCom_800D40D4(void)
{
    int addr = HZD_GetAddress(GM_WhereList[0]->map->hzd, &GM_NoisePosition, -1);
    ZakoComMgr *mgr = ZAKOCOM_MGR;

    mgr->field_24 = addr;
    mgr->field_2C = GM_NoisePosition;
    mgr->field_28 = GM_PlayerMap;
}
int s03d_800D414C(int map_id, int val)
{
    int i;
    A4_STRUCT *unk = (A4_STRUCT *)&s03d_dword_800DC378;

    if (unk->map_id == map_id)
    {
        for (i = 0; i < unk->n_entry; i++)
        {
            if (unk->field_04[i].field_00 == val)
            {
                return unk->field_04[i].field_02;
            }
        }
        goto end;
    }
    return 0;
end:
    return -1;
}
void ZakoCom_800D41C0(void)
{
    if (s03d_dword_800DC2F4 > 0)
    {
        NewPadVibration(s03d_dword_800C3B98, 1);
        NewPadVibration(s03d_dword_800C3B9C, 2);
        s03d_dword_800DC2F4--;
    }
    else
    {
        s03d_dword_800DC2F4 = 0;
    }
}
int ZakoCom_800D4224(int arg0, short *out)
{
    int count = 0;
    int i = 0;

    do
    {
        count++;
        out[i + 2] = GCL_StrToInt(GCL_NextStr());
        out[i + 3] = GCL_StrToInt(GCL_NextStr());
        i += 2;
    } while (GCL_NextStr() != 0);

    return count;
}
int ZakoCom_800D4284(int arg0, short *out)
{
    short *p = out;
    int count = 0;
    char *str;

    while ((str = GCL_NextStr()) != 0)
    {
        *p = GCL_StrToInt(str);
        p++;
        count++;
    }

    return count;
}
void s03d_800D42DC(void)
{
    int         i;
    int         dist2;
    int         dist1;
    int         reset_pos;
    HZD_ZON    *zone;
    SVECTOR     svec;

    i = dist1 = reset_pos = 0;

    for (; i < ZAKOCOM_MGR->field_34; i++)
    {
        zone = &ZAKOCOM_MGR->field_64->hzd->def->zones[ZAKOCOM_MGR->field_38[i]];

        svec.vx = zone->x;
        svec.vy = GM_PlayerPosition.vy;
        svec.vz = zone->z;

        dist2 = GV_DiffVec3(&svec, &GM_PlayerPosition);
        if (dist1 < dist2)
        {
            dist1 = dist2;
            reset_pos = i;
        }
    }

    ZAKOCOM_MGR->field_36 = reset_pos;
}
int ZakoCom_800D43CC(int arg)
{
    return s03d_dword_800DC31C % arg;
}

const char s03d_dword_800DBB48[12] = "dareda!!\n";
const char s03d_dword_800DBB54[16] = "nanno otoda!!\n";
const char s03d_dword_800DBB64[16] = "tadano hakoka\n";
const char s03d_dword_800DBB74[20] = "kono asiatoha??\n";
const char s03d_dword_800DBB88[16] = "kinoseika !!\n";
const char s03d_dword_800DBB98[8] = "itazo \n";
const char s03d_dword_800DBBA0[12] = "kottida!!\n";
const char s03d_dword_800DBBAC[20] = "haitini modoruzo!!\n";
const char s03d_dword_800DBBC0[16] = "kottida !!\n";

void ZakoCom_800D440C(int *out)
{
    int r = ZakoCom_800D43CC(2);

    if (r == 0)
    {
        fprintf(1, s03d_dword_800DBB48);
        out[0] = 0x80;
    }
    else if (r == 1)
    {
        fprintf(1, s03d_dword_800DBB48);
        out[0] = 0x80;
    }
}
void ZakoCom_800D4460(int *out)
{
    int r = ZakoCom_800D43CC(2);

    if (r == 0)
    {
        fprintf(1, s03d_dword_800DBB54);
        out[0] = 0x87;
    }
    else if (r == 1)
    {
        fprintf(1, s03d_dword_800DBB54);
        out[0] = 0x87;
    }
}
void ZakoCom_800D44B4(int *out)
{
    int r = ZakoCom_800D43CC(2);

    if (r == 0)
    {
        fprintf(1, s03d_dword_800DBB64);
        out[0] = 0x8B;
    }
    else if (r == 1)
    {
        fprintf(1, s03d_dword_800DBB64);
        out[0] = 0x8B;
    }
}
void ZakoCom_800D4508(int *out)
{
    int r = ZakoCom_800D43CC(2);

    if (r == 0)
    {
        fprintf(1, s03d_dword_800DBB74);
        out[0] = 0x8A;
    }
    else if (r == 1)
    {
        fprintf(1, s03d_dword_800DBB74);
        out[0] = 0x8A;
    }
}
void ZakoCom_800D455C(int *out)
{
    int r = ZakoCom_800D43CC(2);

    if (r == 0)
    {
        fprintf(1, s03d_dword_800DBB88);
        out[0] = 0x86;
    }
    else if (r == 1)
    {
        fprintf(1, s03d_dword_800DBB88);
        out[0] = 0x86;
    }
}
void ZakoCom_800D45B0(int *out)
{
    switch (ZakoCom_800D43CC(3))
    {
    case 0:
        fprintf(1, s03d_dword_800DBB98);
        out[0] = 0x82;
        break;
    case 1:
        fprintf(1, s03d_dword_800DBBA0);
        out[0] = 0x81;
        break;
    case 2:
        fprintf(1, s03d_dword_800DBBA0);
        out[0] = 0x81;
        break;
    }
}
void ZakoCom_800D4640(int *out)
{
    int r = ZakoCom_800D43CC(2);

    if (r == 0)
    {
        fprintf(1, s03d_dword_800DBBAC);
        out[0] = 0x85;
    }
    else if (r == 1)
    {
        fprintf(1, s03d_dword_800DBBAC);
        out[0] = 0x85;
    }
}
void ZakoCom_800D4694(int *out)
{
    switch (ZakoCom_800D43CC(2))
    {
    case 0:
        fprintf(1, s03d_dword_800DBBC0);
        out[0] = 0x81;
        break;
    case 1:
        out[0] = 0;
        break;
    }
}
int s03d_800D46F8(int cmd)
{
    switch (cmd)
    {
    case 0xF0:
        ZakoCom_800D440C(&cmd);
        break;
    case 0xF1:
        ZakoCom_800D4460(&cmd);
        break;
    case 0xF2:
        ZakoCom_800D44B4(&cmd);
        break;
    case 0xF3:
        ZakoCom_800D4508(&cmd);
        break;
    case 0xF4:
        ZakoCom_800D455C(&cmd);
        break;
    case 0xF5:
        ZakoCom_800D4640(&cmd);
        break;
    case 0xF6:
        ZakoCom_800D45B0(&cmd);
        break;
    case 0xF7:
        ZakoCom_800D4694(&cmd);
        break;
    }
    return cmd;
}
const char s03d_dword_800DBBF0[32] = "%d reset_enemy_num[%d ]\n";
void s03d_800D47BC(ZakoComMgr *mgr)
{
    int i;
    int prev;
    int t3;
    int t4;
    int dists[8];
    int cur, min;
    int a, b;
    ZakoActor *work;

    for (i = 0; i < mgr->count; i++)
    {
        work = mgr->entries[ZAKOCOM_MGR->field_40[i]].field_C;
        dists[i] = work->field_B90;
    }

    for (t3 = mgr->count - 1; t3 > -1; t3 = t4)
    {
        t4 = -1;
        for (i = 1; t3 >= i; i++)
        {
            /* do/while(0) is required to reproduce the match */
            do
            {
                min = dists[i - 1];
                prev = i - 1;
            } while (0);

            cur = dists[i];

            if (cur < min)
            {
                dists[i - 1] = cur;
                dists[i] = min;

                b = ZAKOCOM_MGR->field_40[i - 1];
                a = ZAKOCOM_MGR->field_40[i];
                t4 = prev;

                ZAKOCOM_MGR->field_40[i - 1] = a;
                ZAKOCOM_MGR->field_40[i] = b;
            }
        }
    }

    for (i = 0; i < mgr->count; i++)
    {
        work = mgr->entries[ZAKOCOM_MGR->field_40[i]].field_C;
        work->field_B64 = (&s03d_dword_800C3BA0)[ZAKOCOM_MGR->field_40[i]];
    }
}
void ZakoCom_800D490C(ZakoComMgr *mgr)
{
    int i;
    int min;
    int best;

    s03d_dword_800C3BC0--;
    if (s03d_dword_800C3BC0 < 0)
    {
        s03d_dword_800C3BC0 = 0;
    }
    if (s03d_dword_800C3BC0 > 0)
    {
        return;
    }
    min = 100000;
    best = 0;
    for (i = 0; i < mgr->count; i++)
    {
        if (mgr->entries[i].field_4 == 2)
        {
            ZakoActor *w = mgr->entries[i].field_C;

            if (w->field_AE8 != 0 && w->field_B90 < min)
            {
                best = w->field_AE8;
                min = w->field_B90;
            }
            w->field_AE8 = 0;
        }
    }
    if (best != 0)
    {
        s03d_dword_800C3BC0 = 0x1E;
        GM_SeSet2(0, 0x30, s03d_800D46F8(best));
    }
}
void ZakoCom_800D49F0(ZakoComEntry *e, int idx)
{
    int state = e->field_8;

    switch (state)
    {
    case 0:
        if (e->field_4 == 1)
        {
            e->field_8 = 1;
            e->field_0 = 1;
            printf(s03d_dword_800DBBF0, idx, ++ZAKOCOM_MGR->field_60);
        }
        break;
    case 1:
        e->field_0--;
        if (e->field_0 <= 0)
        {
            e->field_8 = 2;
            e->field_0 = 0;
        }
        break;
    case 2:
    {
        ZakoComMgr *mgr = ZAKOCOM_MGR;

        switch (mgr->field_1C)
        {
        case 0:
            if (mgr->field_10C & 1)
            {
                s03d_800D42DC();
                e->field_4 = state;
                e->field_8 = 0;
            }
            break;
        case 1:
            if (mgr->field_60 < 16)
            {
                s03d_800D42DC();
                e->field_4 = state;
                e->field_8 = 0;
            }
            break;
        }
        break;
    }
    }
}
int ZakoCom_800D4B08(int a, int b)
{
    if (a < b)
    {
        a = b;
    }
    return a;
}
void ZakoCom_800D4B20(int targetval, ZakoComMgr *mgr)
{
    int v = mgr->field_18;

    if (v - targetval >= 5)
    {
        mgr->field_18 = v - 4;
    }
    else
    {
        mgr->field_18 = targetval;
    }
    if (mgr->field_18 < s03d_dword_800DC2EC)
    {
        mgr->field_18 = s03d_dword_800DC2EC;
    }
    ZakoCom_800D4070(0);
}
void ZakoCom_800D4B84(ZakoComMgr *mgr)
{
    int alert;

    switch (mgr->field_1C)
    {
    case 0:
        if (mgr->field_18 >= 255)
        {
            mgr->field_18 = 255;
            GM_AlertModeSet(3);
            mgr->field_1C = 1;
            GM_SeSet2(0, 0x3F, 0x2A);
            s03d_dword_800DC370 = 0;
        }
        break;

    case 1:
        if (mgr->field_18 <= 0)
        {
            GM_AlertModeSet(2);
            mgr->field_1C = 2;
            mgr->field_14 = 0;
        }
        alert = mgr->field_18;
        if (alert >= 0x101)
        {
            alert = 0x100;
        }
        GM_SetAlertMax(alert);
        break;

    case 2:
        mgr->field_14--;
        if (mgr->field_14 <= 0)
        {
            GM_AlertModeSet(0);
            mgr->field_1C = 0;
            mgr->field_14 = 0;
        }
        if (mgr->field_18 >= 255)
        {
            mgr->field_18 = 255;
            GM_AlertModeSet(3);
            mgr->field_1C = 1;
            s03d_dword_800DC370 = 0;
        }
        alert = mgr->field_14;
        if (alert >= 0x101)
        {
            alert = 0x100;
        }
        GM_SetAlertMax(alert);
        break;
    }

    s03d_dword_800DC2E8 = mgr->field_1C;
}
void s03d_800D4CE0(GV_ACT *actor)
{
    int i;
    int alert;
    ZakoActor *watcher;

    alert = 0;
    for (i = 0; i < ZAKOCOM_MGR->count; i++)
    {
        if (ZAKOCOM_MGR->entries[i].field_4 == 2)
        {
            watcher = ZAKOCOM_MGR->entries[i].field_C;
            alert = ZakoCom_800D4B08(alert, watcher->field_B28);
        }
        else if (ZAKOCOM_MGR->entries[i].field_4 == 1)
        {
            ZakoCom_800D49F0(&ZAKOCOM_MGR->entries[i], i);
        }
    }
    ZakoCom_800D490C(ZAKOCOM_MGR);
    ZakoCom_800D4B20(alert, ZAKOCOM_MGR);
    ZakoCom_800D4B84(ZAKOCOM_MGR);
    s03d_800D47BC(ZAKOCOM_MGR);
    ZAKOCOM_MGR->field_10C = 0;
}
void ZakoCom_800D4DD4(void)
{
    int addr = GM_PlayerAddress;

    if ((addr & 0xFF) == ((addr >> 8) & 0xFF) && (addr & 0xFF) != 0xFF)
    {
        s03d_dword_800DC2FC = addr;
        s03d_dword_800DC308 = GM_PlayerPosition;
        s03d_dword_800DC300 = GM_PlayerMap;
    }
}
int ZakoCom_800D4E48(char *str)
{
    int count = 0;

    if (str != 0)
    {
        do
        {
            int proc = GCL_StrToInt(str);

            str = GCL_NextStr();
            GCL_ExecProc(proc, NULL);
            count++;
        } while (str != 0);
    }

    return count;
}
void s03d_800D4EAC(void)
{
    int status;

    status = s03d_dword_800DC370;
    if (GM_GameOverTimer != 0 || GM_SnakeCurrentHealth <= 0 || (unsigned int)s03d_dword_800DC2F8 >= 16)
    {
        return;
    }

    switch (s03d_dword_800DC2F8)
    {
    case 0:
    {
        ZakoComMgr *mgr0;

        mgr0 = ZAKOCOM_MGR;
        if (mgr0->field_10 == 0 && GM_StreamStatus() == -1)
        {
            GM_VoxStream(mgr0->field_114, 0x40000000);
        }
        if (status != 0)
        {
            s03d_dword_800DC2F8 = 1;
            ZAKOCOM_MGR->field_10 = 0;
        }
        goto increment_counter;
    }

    case 1:
        if (status < 3)
        {
            return;
        }
        if (GM_ItemTypes[GM_CurrentItemId + 1] & 2)
        {
            GM_CurrentItemId = -1;
        }
        if (GM_WeaponTypes[GM_CurrentWeaponId + 1] & 0x200)
        {
            GM_CurrentWeaponId = -1;
        }
        OpenCinemaScreen(0, 60000);
        s03d_dword_800DC2F8 = 2;
        ZAKOCOM_MGR->field_10 = 0;
        GM_GameStatus |= 0x100A2000;
        break;

    case 2:
    {
        ZakoComMgr *mgr2;
        ZakoComMgr *next;

        mgr2 = ZAKOCOM_MGR;
        if (mgr2->field_10 == 0)
        {
            if (GM_StreamStatus() == 1)
            {
                GM_StreamPlayStart();
            }
            if (mgr2->field_124[5] >= 0)
            {
                GCL_ExecProc(mgr2->field_124[5], NULL);
            }
        }
        next = ZAKOCOM_MGR;
        if (next->field_10 >= 11)
        {
            s03d_dword_800DC2F8 = 3;
            next->field_10 = 0;
        }
        next->field_10++;
        return;
    }

    case 3:
    {
        ZakoComMgr *mgr3;

        mgr3 = ZAKOCOM_MGR;
        if (mgr3->field_10 >= 31)
        {
            if (mgr3->field_124[0] >= 0)
            {
                GCL_ExecProc(mgr3->field_124[0], NULL);
            }
            s03d_dword_800DC2F8 = 4;
            mgr3->field_10 = 0;
        }
        goto increment_counter;
    }

    case 4:
    {
        ZakoComMgr *mgr4;

        mgr4 = ZAKOCOM_MGR;
        if (mgr4->field_10 >= 61 && GM_StreamStatus() == -1)
        {
            GM_VoxStream(mgr4->field_118, 0);
            if (mgr4->field_124[1] >= 0)
            {
                GCL_ExecProc(mgr4->field_124[1], NULL);
            }
            s03d_dword_800DC2F8 = 5;
            mgr4->field_10 = 0;
            if (GM_SocomFlag < 0)
            {
                GM_PlayerControl->mov.vx = *(unsigned short *)&s03d_dword_800C3B90;
                GM_PlayerControl->mov.vz = ((unsigned short *)&s03d_dword_800C3B90)[2];
            }
        }
        goto increment_counter;
    }

    case 5:
    {
        ZakoComMgr *mgr5;

        mgr5 = ZAKOCOM_MGR;
        if (mgr5->field_10 == 60)
        {
            if (mgr5->field_124[2] >= 0)
            {
                GCL_ExecProc(mgr5->field_124[2], NULL);
            }
            s03d_dword_800DC2F8 = 6;
            mgr5->field_10 = 0;
        }
        goto increment_counter;
    }

    case 6:
    {
        ZakoComMgr *final;

        if (ZAKOCOM_MGR->field_10 == 30 && ZAKOCOM_MGR->field_124[3] >= 0)
        {
            GCL_ExecProc(ZAKOCOM_MGR->field_124[3], NULL);
        }
        if (ZAKOCOM_MGR->field_10 == 180 && ZAKOCOM_MGR->field_124[4] >= 0)
        {
            GCL_ExecProc(ZAKOCOM_MGR->field_124[4], NULL);
        }
        final = ZAKOCOM_MGR;
        if (final->field_10 >= 183)
        {
            CloseCinemaScreen();
            GM_GameStatus &= 0xEFF5DFFF;
            s03d_dword_800DC2F8 = 8;
            final->field_10 = 0;
        }
        final->field_10++;
        return;
    }

    case 8:
        if ((unsigned int)(status - 13) < 2)
        {
            s03d_dword_800DC2F8 = 9;
            ZAKOCOM_MGR->field_10 = 0;
        }
increment_counter:
        ZAKOCOM_MGR->field_10++;
        break;

    case 9:
        if (status >= 15)
        {
            s03d_dword_800DC2F8 = 10;
            ZAKOCOM_MGR->field_10 = 0;
        }
        break;

    case 10:
    {
        ZakoComMgr *mgr9;
        int         count9;

        mgr9 = ZAKOCOM_MGR;
        count9 = mgr9->field_10;
        mgr9->field_10 = count9 + 2;
        if (count9 + 1 >= 31)
        {
            s03d_dword_800DC2F8 = 11;
            mgr9->field_10 = 0;
        }
        break;
    }

    case 11:
    {
        ZakoComMgr *mgr10;
        int         count10;

        mgr10 = ZAKOCOM_MGR;
        count10 = mgr10->field_10;
        mgr10->field_10 = count10 + 2;
        if (count10 + 1 >= 221)
        {
            s03d_dword_800DC2F8 = 12;
        }
        break;
    }

    case 12:
        if (status >= 17)
        {
            s03d_dword_800DC2F8 = 13;
            ZAKOCOM_MGR->field_10 = 0;
        }
        break;

    case 13:
    {
        ZakoComMgr *mgr12;
        int         index;

        if (s03d_dword_800DC2E8 == 0)
        {
            mgr12 = ZAKOCOM_MGR;
            s03d_dword_800DC2F8 = 14;
            mgr12->field_10 = 0;
            for (index = 0; index < 8; index++)
            {
                if (mgr12->entries[index].field_C != 0)
                {
                    s03d_dword_800DC2F8 = 13;
                }
            }
        }
        break;
    }

    case 14:
    {
        ZakoComMgr *mgr13;

        mgr13 = ZAKOCOM_MGR;
        if (mgr13->field_10 >= 31)
        {
            s03d_dword_800DC2F8 = 15;
        }
        mgr13->field_10++;
        break;
    }

    case 7:
    case 15:
        return;
    }
}

const char s03d_dword_800DBC50[32] = "Err Err Err Sound Buff Over !!\n";
const char s03d_dword_800DBC70[] = {'z', 'o', 'n', 'e'};
const char s03d_dword_800DBC74[] = {'=', '%', 'd', ' '};
const char s03d_dword_800DBC78[] = {0x0, 0x0, 0x0, 0x0};
const char s03d_dword_800DBC7C[] = {'z', 'a', 'k', 'o'};
const char s03d_dword_800DBC80[] = {'c', 'o', 'm', '.'};
const char s03d_dword_800DBC84[] = "c";

static void s03d_800D53EC(GV_ACT *actor)
{
    s03d_800D4EAC();
    ZakoCom_800D4DD4();
    s03d_800D4CE0(actor);
    ZAKOCOM_MGR->field_C++;
    ZakoCom_800D41C0();
    if (s03d_dword_800DC2F8 == 15)
    {
        GV_DestroyActor(actor);
    }
}

static void s03d_800D5458(GV_ACT *actor)
{
    if (ZAKOCOM_MGR->field_120 >= 0)
    {
        GCL_ExecProc(ZAKOCOM_MGR->field_120, NULL);
    }
}
int ZakoCom_800D5484(int arg0, int *out)
{
    int *p = out;
    int count = 0;
    char *str;

    while ((str = GCL_NextStr()) != 0)
    {
        *p = GCL_StrToInt(str);
        p++;
        count++;
    }

    return count;
}
int ZakoCom_800D54DC(void)
{
    char *opt = GCL_GetOption('s');

    if (opt == 0)
    {
        return 0;
    }
    if (ZakoCom_800D5484((int)opt, &s03d_dword_800DC424) < 4)
    {
        return 0;
    }
    fprintf(0, s03d_dword_800DBC50);
    return -1;
}
int s03d_800D5538(void)
{
    int   i;
    int   c;
    char *opt;

    c = -1;
    for (i = 7; i >= 0; i--)
    {
        ZAKOCOM_MGR->field_124[i] = c;
    }

    i = 0;
    opt = GCL_GetOption('a');
    while (opt)
    {
        if (i >= 8)
        {
            return -1;
        }

        ZAKOCOM_MGR->field_124[i] = GCL_StrToInt(opt);
        opt = GCL_NextStr();
        i++;
    }

    return i;
}

void s03d_800D55C8(GV_ACT *actor, int name, int where)
{
    char       *opt;
    int         i;

    s03d_dword_800DC2E0 = 0;
    s03d_dword_800DC2F8 = 0;
    ZAKOCOM_MGR->field_20 = 0;
    ZAKOCOM_MGR->field_18 = 0;
    s03d_dword_800DC2F4 = 0;
    ZAKOCOM_MGR->field_60 = 0;
    ZAKOCOM_MGR->field_10 = 0;

    ZakoCom_800D54DC();
    GM_ResetHomingTargets();

    for (i = 0; i < 8; i++)
    {
        ZAKOCOM_MGR->entries[i].field_0 = 0;
        ZAKOCOM_MGR->entries[i].field_4 = 0;
        ZAKOCOM_MGR->entries[i].field_8 = 0;
        ZAKOCOM_MGR->entries[i].field_C = 0;
    }

    for (i = 7; i >= 0; i--)
    {
        ZAKOCOM_MGR->field_40[i] = i;
    }

    {
        ZakoComMgr *mgr;
        int        *clear;

        mgr = ZAKOCOM_MGR;
        clear = &mgr->field_C;
        clear[0] = 0;
        clear += 4;
        clear[0] = 0;
        clear = &s03d_dword_800DC2E8;
        clear[0] = 0;
        clear[1] = 0;
        mgr->field_64 = GM_GetMap(where);
    }

    opt = GCL_GetOption('e');
    if (opt != 0)
    {
        ZAKOCOM_MGR->field_120 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        ZAKOCOM_MGR->field_120 = -1;
    }
    s03d_800D5538();

    opt = GCL_GetOption('b');
    if (opt != 0)
    {
        s03d_dword_800DC454 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        s03d_dword_800DC454 = -1;
    }

    opt = GCL_GetOption('v');
    if (opt != 0)
    {
        ZAKOCOM_MGR->field_34 = ZakoCom_800D4284((int)opt, ZAKOCOM_MGR->field_38);
    }
    else
    {
        ZAKOCOM_MGR->field_34 = 1;
        ZAKOCOM_MGR->field_38[0] = 0;
    }

    for (i = 0; i < ZAKOCOM_MGR->field_34; i++)
    {
        fprintf(1, s03d_dword_800DBC70, ZAKOCOM_MGR->field_38[i]);
    }

    ZAKOCOM_MGR->field_36 = 0;
    s03d_dword_800DC2F0 = 0;
    opt = GCL_GetOption('j');
    if (opt != 0)
    {
        ZAKOCOM_MGR->field_6A = ZakoCom_800D4224((int)opt, &ZAKOCOM_MGR->field_68);
    }
    else
    {
        ZAKOCOM_MGR->field_6A = 1;
        ZAKOCOM_MGR->field_6C = 0;
        ZAKOCOM_MGR->field_6E = 0;
    }
    ZAKOCOM_MGR->field_68 = where;
    ZAKOCOM_MGR->count = 0;
    opt = GCL_GetOption('n');
    if (opt != 0)
    {
        ZAKOCOM_MGR->count = ZakoCom_800D4E48(opt);
    }

    ZAKOCOM_MGR->field_0 = 0;
    ZAKOCOM_MGR->field_4 = 0;
    ZAKOCOM_MGR->field_110 = 0;
}

extern const char s03d_dword_800DBC7C[];

void *s03d_800D580C(int name, int where)
{
    GV_ACT *work;

    work = GV_NewActor(GV_ACTOR_PREV, 0x24);
    if (work != 0)
    {
        GV_SetNamedActor(work, s03d_800D53EC, s03d_800D5458, s03d_dword_800DBC7C);
        s03d_800D55C8(work, name, where);
    }
    return (void *)work;
}
