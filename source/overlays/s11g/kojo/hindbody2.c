#include "common.h"
#include "linkvar.h"
#include "game/game.h"
#include "hind.h"
#include "kojo/demo.h"
#include "libgcl/libgcl.h"
#include "okajima/blurpure.h"
#include "bullet/blast.h"
#include "takabe/cinema.h"

extern UnkCameraStruct2   gUnkCameraStruct2_800B7868;
extern int                amissile_alive_8009F490;
extern int                mts_get_tick_count(void);
extern void              *NewBlastoff(SVECTOR *pos, int se_id, int index, int *speed);
extern GM_CameraSystemWork GM_Camera;
extern void               NewSpark2_800CA714(MATRIX *matrix);
extern void              *NewFadeInOut(int color, int speed);
void  AN_Blast_Rand(SVECTOR *pos);
int   s11g_hind_800D5CD8(SVECTOR *from, SVECTOR *to, SVECTOR *out);
void  Function_800D63A4(SVECTOR *vec, SVECTOR *pos, int len);
void  s11g_hind_800D5FB4(HindWork *work, int arg);
void  s11g_hind_800D60F0(HindWork *work);

void s11g_hind_800D5E44(HindWork *work, int a1);
void s11g_hind_800D5E54(int arg0, SVECTOR *arg1, int se_id);
void s11g_hind_800D619C(HindWork *work, int index);
void s11g_hind_800D61F8(HindWork *work);
void s11g_hind_800D6260(int *vec, int *pos, int *old, int len);
void s11g_hind_800D62BC(VECTOR *vec, VECTOR *pos, int len);
void s11g_hind_800D648C(SVECTOR *a, SVECTOR *b, int len);
void s11g_hind_800D60D8(int arg0, SVECTOR *arg1, int se_id);
void s11g_hind_800D66F0(HindWork *work);
void s11g_hind_800D7644(HindWork *work);

void s11g_hind_800D6848(HindWork *work)
{
    SVECTOR       sp10;
    SVECTOR       sp18;
    VECTOR        sp20;
    SVECTOR       sp30;
    SVECTOR       sp38;
    SVECTOR       sp40;
    SVECTOR       sp48;
    SVECTOR       sp50;
    SVECTOR       sp60;
    SVECTOR       sp68;
    int           temp;

    work->target1->damaged |= TARGET_POWER;
    work->target2->damaged |= TARGET_POWER;
    work->target3->damaged |= TARGET_POWER;

    temp = GV_DiffVec3(&work->move_missile_target_pos, &work->move_missile_pos);

    switch (work->field_5C8)
    {
    case 0:
            work->field_5E4 = 150;
            work->field_5C8 = 1;
            /* fallthrough */

    case 1:
            sp10.vx = 0;
            sp10.vy = 0;
            sp10.vz = 0x1000;

            sp18.vx = 0;
            sp18.vy = work->control.rot.vy;
            sp18.vz = 0;

            DG_SetPos2(&DG_ZeroVector, &sp18);
            DG_PutVector(&sp10, &sp10, 1);

            work->field_60C.vx += sp10.vx;
            work->field_60C.vy = 0x7530;
            work->field_60C.vz += sp10.vz;

            sp20.vx = 0x1FBD0;
            sp20.vy = 0x7530;
            sp20.vz = 0x4E20;

            s11g_hind_800D62BC(&work->field_60C, &sp20, 0x40);

            work->field_62C = work->field_60C;

            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x80);

            if (work->field_5E4 < 0)
            {
                work->field_5E4 = 150;
                work->field_5C8 = 2;
                work->field_60C.vx = 0x1FBD0;
                work->field_60C.vy = 0x59D8;
                work->field_60C.vz = 0x4E20;
            }
            goto s11g_hind_800D7628;

    case 2:
            if (work->field_5E4 < 0)
            {
                work->field_5C8 = 17;
                work->field_5E4 = 90;
                work->field_60C.vy = 0x59D8;
                work->field_60C.vx = 0x1FBD0;
                work->field_60C.vy = 0x59D8;
                work->field_60C.vz = 0x4E20;
            }

            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x80);

            work->field_62C = work->field_5FC;
            goto s11g_hind_800D7628;

    case 17:
            if (work->field_5E4 >= 2)
            {
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x40);
                goto s11g_hind_800D7628;
            }

            if (work->field_5E4 > 0)
            {
                work->last_item = GM_CurrentItemId;
                work->last_weapon = GM_CurrentWeaponId;

                if (GM_CurrentItemId == 1 || GM_CurrentItemId == 12 ||
                    GM_CurrentItemId == 5 || GM_CurrentItemId == 6)
                {
                    GM_CurrentItemId = -1;
                }

                if (GM_CurrentWeaponId == 9 || GM_CurrentWeaponId == 4)
                {
                    GM_CurrentWeaponId = -1;
                }
                goto s11g_hind_800D7628;
            }

            if (GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0)
            {
                s11g_hind_800D619C(work, 0x12);

                work->field_8E4 = NewBlurPure();

                GM_GameStatus |= 0x4A0000;
                work->field_8E0 = NewCinemaScreen(0x77359400, 1);

                work->nMissileDemoMode2 = 11;
                work->field_5C8 = 18;
                work->field_5E4 = 90;

                work->field_60C.vx = 0x2710;
                work->field_60C.vy = 0x59D8;
                work->field_60C.vz = -0x1F40;

                work->field_5FC = work->field_60C;
                work->field_4BC = work->field_5FC;
            }
            else
            {
                work->nMissileDemoMode2 = 0;
            }
            goto s11g_hind_800D7628;

    case 18:
            work->field_60C.vx = 0x2710;
            work->field_60C.vy = 0x59D8;
            work->field_60C.vz = -0xFA0;

            work->field_5FC = work->field_60C;
            work->field_4BC = work->field_5FC;

            work->field_62C.vx = gUnkCameraStruct2_800B7868.position.vx;
            work->field_62C.vy = gUnkCameraStruct2_800B7868.position.vy;
            work->field_62C.vz = gUnkCameraStruct2_800B7868.position.vz;

            work->nMissileDemoMode2 = 11;

            work->move_missile_pos_v = work->field_4BC;
            work->move_missile_pos_v.vx += 0x7D0;
            work->move_missile_pos_v.vy -= 0xFA0;
            work->move_missile_pos_v.vz += 0xFA0;

            work->move_missile_rot = work->control.rot;

            if (work->field_5E4 > 0)
            {
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x100);
            }
            else
            {
                work->field_60C.vx += 0xBB8;
                work->field_60C.vy += 0xBB8;
                work->field_60C.vz -= 0x2710;

                GM_SeSet2(0, 0x3F, 0x2A);
                GM_SeSet2(0, 0x3F, 0xBF);
                GM_SeSet2(0, 0x3F, 0xBC);

                work->field_5C8 = 21;
                work->field_5E4 = 70;
            }
            goto s11g_hind_800D7628;

    case 21:
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x20);

            work->field_62C.vx = gUnkCameraStruct2_800B7868.position.vx;
            work->field_62C.vy = gUnkCameraStruct2_800B7868.position.vy;
            work->field_62C.vz = gUnkCameraStruct2_800B7868.position.vz;

            work->nMissileDemoMode2 = 11;

            if (work->field_5E4 > 0)
            {
                sp30.vx = 0;
                sp30.vy = 0;
                sp30.vz = 0x3E8;
                sp38 = work->move_missile_rot;

                DG_SetPos2(&DG_ZeroVector, &sp38);
                DG_PutVector(&sp30, &sp30, 1);

                work->move_missile_pos_v.vx += sp30.vx;
                work->move_missile_pos_v.vy += sp30.vy;
                work->move_missile_pos_v.vz += sp30.vz;

                AN_Blast_Mini(&work->move_missile_pos);

                sp10 = work->move_missile_pos;
                sp10.vx += GV_RandS(0x100);
                sp10.vy += GV_RandS(0x100);
                sp10.vz += GV_RandS(0x100);

                AN_Blast_Mini(&sp10);
                s11g_hind_800D5FB4(work, 0);
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x100);
            }
            else
            {
                GM_GameStatus &= 0xFFB5FFFF;

                if (work->field_8E0 != 0)
                {
                    NewCinemaScreenClose((GV_ACT *)work->field_8E0);
                    work->field_8E0 = 0;
                }
                if (work->field_8E4 != NULL)
                {
                    GV_DestroyActor(work->field_8E4);
                    work->field_8E4 = NULL;
                }

                if (work->last_weapon == 9 || work->last_weapon == 4)
                {
                    GM_CurrentWeaponId = work->last_weapon;
                }
                if (work->last_item == 1 || work->last_item == 12 ||
                    work->last_item == 5 || work->last_item == 6)
                {
                    GM_CurrentItemId = work->last_item;
                }

                work->field_60C.vx = 0x1FBD0;
                work->field_60C.vy = 0x61A8;
                work->field_60C.vz = 0x3A98;

                work->nMissileDemoMode2 = 0;

                work->field_5FC = work->field_60C;
                work->field_4BC = work->field_5FC;

                work->field_5C8 = 5;
                work->field_5E4 = 30;

                work->move_missile_pos_v = work->field_4BC;
                work->move_missile_target_pos.vx = 0xFA0;
                work->move_missile_target_pos.vy = 0x7D0;
                work->move_missile_target_pos.vz = 0x1964;

                work->move_missile_pos_v.vx += 0x7D0;
                work->move_missile_pos_v.vy -= 0xFA0;
                work->move_missile_pos_v.vz += 0xFA0;

                s11g_hind_800D60F0(work);
            }

            goto s11g_hind_800D7628;

    case 5:
            if (work->field_5E4 > 0)
            {
                work->nMissileDemoMode = 1;
                work->move_missile_pos_v = work->field_4BC;
                s11g_hind_800D60F0(work);
            }
            else
            {
                GM_SeSet2(0, 0x3F, 0xBC);
                GM_SeSet2(0, 0x3F, 0xBD);

                work->field_5C8 = 6;
                work->field_5E4 = 120;
                work->field_5E8 = 22;
                work->field_5EC = 22;
            }
            goto s11g_hind_800D7628;

    case 6:
            if (work->field_5E4 > 0)
            {
                if (work->field_5E4 == 0x75)
                {
                    NewBlastoff((SVECTOR *)&work->move_missile_pos_delay, 0x46, 0, &work->field_670);
                    NewBlastoff((SVECTOR *)&work->move_missile_pos_delay, 0x46, 1, &work->field_670);
                    NewBlastoff((SVECTOR *)&work->move_missile_pos_delay, 0x46, 2, &work->field_670);
                    NewBlastoff((SVECTOR *)&work->move_missile_pos_delay, 0x46, 3, &work->field_670);
                }

                if (work->field_5EC > 0)
                {
                    work->field_5EC--;
                }
                else
                {
                    GM_SeSet2(0, 0x3F, 0x4F);
                    work->field_5E8--;
                    if (work->field_5E8 <= 0)
                    {
                        work->field_5E8 = 1;
                    }
                    work->field_5EC = work->field_5E8;
                }

                s11g_hind_800D60F0(work);

                sp40.vx = 0;
                sp40.vy = 0;
                sp40.vz = 0x3E8;

                sp48 = work->move_missile_rot;

                DG_SetPos2(&DG_ZeroVector, &sp48);
                DG_PutVector(&sp40, &sp40, 1);

                work->move_missile_pos_delay = work->move_missile_pos_blast;
                work->move_missile_pos_blast = work->move_missile_pos;

                work->move_missile_pos_v.vx += sp40.vx;
                work->move_missile_pos_v.vy += sp40.vy;
                work->move_missile_pos_v.vz += sp40.vz;
            }
            else
            {
                GM_SeSet2(0, 0x3F, 0x4F);
                work->field_5C8 = 7;
                work->field_5E4 = 10000;
            }
            goto s11g_hind_800D7628;

    case 7:
            if (temp >= 0x9C5)
            {
                GM_SeSet2(0, 0x3F, 0x4F);
                s11g_hind_800D60F0(work);

                sp50.vx = 0;
                sp50.vy = 0;
                sp50.vz = 0x3E8;
                sp60 = work->move_missile_rot;

                DG_SetPos2(&DG_ZeroVector, &sp60);
                DG_PutVector((SVECTOR *)&sp50, (SVECTOR *)&sp50, 1);

                work->move_missile_pos_delay = work->move_missile_pos_blast;
                work->move_missile_pos_blast = work->move_missile_pos;

                work->move_missile_pos_v.vx += sp50.vx;
                work->move_missile_pos_v.vy += sp50.vy;
                work->move_missile_pos_v.vz += sp50.vz;
            }
            else
            {
                GM_SetNoise(0xFF, 0x20, &DG_ZeroVector);

                GM_PadVibration = GV_RandU(2);
                work->field_948 = 0xFF;
                GM_PadVibration2 = 0xFF;
                GM_SeSet2(0, 0xFF, 0xC0);

                work->field_5C8 = 8;
                work->field_5E4 = 50;

                work->move_missile_pos_help2 = work->move_missile_target_pos;
                work->nMissileDemoMode = 2;
                AN_Blast_high(&work->move_missile_pos_help2);

                if (work->field_8EC != -1)
                {
                    GCL_ExecProc(work->field_8EC, 0);
                }
            }
            goto s11g_hind_800D7628;

    case 8:
            if (work->field_5E4 > 0)
            {
                s11g_hind_800D60F0(work);

                work->move_missile_pos_help2.vx -= 0xC8;

                sp68 = work->move_missile_pos_help2;
                sp68.vx += GV_RandS(0x1000);
                sp68.vz += GV_RandS(0x1000);

                if (GV_RandU(2) == 0)
                {
                    GM_SeSet2(0, 0xFF, 0x29);
                }
                if (GV_RandU(8) == 0)
                {
                    GM_SeSet2(0, 0xFF, 0x27);
                }
                if (GV_RandU(0x10) == 0)
                {
                    GM_SeSet2(0, 0xFF, 0x28);

                    GM_SetNoise(0xFF, 0x20, &DG_ZeroVector);
                }

                AN_Blast_Rand(&sp68);
                GM_MoveTarget(&work->field_57C, &work->move_missile_pos_help2);
                GM_PowerTarget(&work->field_57C);

                work->field_948 -= 8;
                if (work->field_948 < 0)
                {
                    work->field_948 = GV_RandU(0x80) + 0x80;
                }

                GM_PadVibration = GV_RandU(2);
                GM_PadVibration2 = work->field_948;
            }
            else
            {
                work->target1->damaged &= ~TARGET_POWER;
                work->target2->damaged &= ~TARGET_POWER;
                work->target3->damaged &= ~TARGET_POWER;
                work->field_658 = 0;
                work->field_5C4 = 0;
                work->field_5C8 = 0;
            }
            goto s11g_hind_800D7628;
    }
s11g_hind_800D7628:
    ;
}

void s11g_hind_800D7644(HindWork *work);

/* Missile demo state machine. */
void s11g_hind_800D7644(HindWork *work)
{
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;
    SVECTOR sp28;
    SVECTOR sp30;
    SVECTOR sp38;
    MATRIX  sp40;
    VECTOR  sp60;
    SVECTOR sp70;
    SVECTOR sp78;
    SVECTOR sp80;
    SVECTOR sp88;
    SVECTOR sp90;
    SVECTOR sp98;
    SVECTOR spA0;
    int     temp;
    int     wobble;
    int     scale;
    int     duration;
    int     scatter;
    int     duration2;

    work->target1->damaged |= TARGET_POWER;
    work->target2->damaged |= TARGET_POWER;
    work->target3->damaged |= TARGET_POWER;

    temp = GV_DiffVec3(&work->move_missile_target_pos, &work->move_missile_pos);

    if (!(GV_Time & 3))
    {
        s11g_hind_800D66F0(work);
    }

    switch (work->field_5C8)
    {
    case 0:
        if (!GM_GameOverTimer)
        {
            GM_SetSong(0xFF0000FE);
        }

        work->field_60C.vy = 0x59D8;
        s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x20);

        if (work->field_5FC.vy < 0x2710)
        {
            work->field_5C8 = 0;
        }
        else
        {
            work->field_5E4 = 0x96;
            work->field_5C8 = 1;
            s11g_hind_800D5E54(0, &work->control.mov, 0x84);
        }
        /* fallthrough */

    case 1:
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = 0x1000;

        sp28.vx = 0;
        sp28.vy = work->control.rot.vy;
        sp28.vz = 0;

        DG_SetPos2(&DG_ZeroVector, &sp28);
        DG_PutVector(&sp10, &sp10, 1);

        work->field_60C.vx += sp10.vx;
        work->field_60C.vy = 0x7530;
        work->field_60C.vz += sp10.vz;

        sp60.vx = 0x186A0;
        sp60.vy = 0x7530;
        sp60.vz = 0x61A8;

        s11g_hind_800D62BC(&work->field_60C, &sp60, 0x40);

        work->field_62C = work->field_60C;

        s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x80);

        if (work->field_5E4 < 0)
        {
            work->field_5E4 = 0x96;
            work->field_5C8 = 2;
            work->field_60C.vy = 0x59D8;
            work->field_60C.vx = 0x186A0;
            work->field_60C.vz = 0x4E20;
        }
        break;

    case 2:
        if (work->field_5E4 < 0)
        {
            work->field_5C8 = 0x11;
            work->field_5E4 = 0x5A;
            work->field_60C.vy = 0x59D8;
            work->field_60C.vx = 0x186A0;
            work->field_60C.vz = 0x4E20;
        }

        s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x80);

        work->field_62C = work->field_5FC;
        break;

    case 17:
        if (work->field_5E4 >= 2)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x40);
        }
        else if (work->field_5E4 > 0)
        {
            work->last_item = GM_CurrentItemId;
            work->last_weapon = GM_CurrentWeaponId;

            if (GM_CurrentItemId == 1 || GM_CurrentItemId == 12 ||
                GM_CurrentItemId == 5 || GM_CurrentItemId == 6)
            {
                GM_CurrentItemId = -1;
            }

            if (GM_CurrentWeaponId == 9 || GM_CurrentWeaponId == 4)
            {
                GM_CurrentWeaponId = -1;
            }
        }
        else if (GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0)
        {
            s11g_hind_800D619C(work, 0x12);

            work->field_8E4 = NewBlurPure();

            GM_GameStatus |= 0x4A0000;
            work->field_8E0 = NewCinemaScreen(0x77359400, 1);

            work->nMissileDemoMode2 = 0xC;
            work->field_5C8 = 0x12;
            work->field_5E4 = 0x5A;

            work->field_60C.vx = 0x2710;
            work->field_60C.vy = 0x59D8;
            work->field_60C.vz = -0x2710;

            work->field_5FC = work->field_60C;
            work->field_4BC = work->field_5FC;
        }
        else
        {
            work->nMissileDemoMode2 = 0;
        }
        break;

    case 18:
        work->field_60C.vx = 0x2710;
        work->field_60C.vy = 0x59D8;
        work->field_60C.vz = -0x36B0;

        work->field_5FC = work->field_60C;
        work->field_4BC = work->field_5FC;

        if (!(GV_Time & 0xF) && GV_RandU(4) == 0)
        {
            sp18.vx = GV_RandS(0x400);
            sp18.vy = GV_RandU(0x1000);
            sp18.vz = 0;

            sp20.vx = work->control.mov.vx + GV_RandS(0x1000);
            sp20.vy = work->control.mov.vy - GV_RandU(0x800);
            sp20.vz = work->control.mov.vz + GV_RandS(0x1000);

            DG_SetPos2(&sp20, &sp18);
            ReadRotMatrix(&sp40);
            NewSpark2_800CA714(&sp40);
        }

        work->nMissileDemoMode2 = 0xC;

        work->move_missile_pos_v = work->field_4BC;
        work->move_missile_pos_v.vx += 0x7D0;
        work->move_missile_pos_v.vy -= 0xFA0;
        work->move_missile_pos_v.vz -= 0xFA0;

        work->move_missile_rot = work->control.rot;

        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x100);
        }
        else
        {
            work->field_60C.vx += 0xBB8;
            work->field_60C.vy += 0xBB8;
            work->field_60C.vz += 0x2710;

            GM_SeSet2(0, 0x3F, 0x2A);
            GM_SeSet2(0, 0x3F, 0xBF);
            GM_SeSet2(0, 0x3F, 0xBC);

            work->field_5C8 = 0x15;
            work->field_5E4 = 0x28;
        }
        break;

    case 21:
        s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x20);

        if (!(GV_Time & 0xF) && GV_RandU(4) == 0)
        {
            sp18.vx = GV_RandS(0x400);
            sp18.vy = GV_RandU(0x1000);
            sp18.vz = 0;

            sp20.vx = work->control.mov.vx + GV_RandS(0x1000);
            sp20.vy = work->control.mov.vy - GV_RandU(0x800);
            sp20.vz = work->control.mov.vz + GV_RandS(0x1000);

            DG_SetPos2(&sp20, &sp18);
            ReadRotMatrix(&sp40);
            NewSpark2_800CA714(&sp40);
        }

        work->field_62C.vx = gUnkCameraStruct2_800B7868.position.vx;
        work->field_62C.vy = gUnkCameraStruct2_800B7868.position.vy;
        work->field_62C.vz = gUnkCameraStruct2_800B7868.position.vz;

        work->nMissileDemoMode2 = 0xC;

        if (work->field_5E4 > 0)
        {
            sp70.vx = 0;
            sp70.vy = 0;
            sp70.vz = 0x3E8;

            sp78 = work->move_missile_rot;

            DG_SetPos2(&DG_ZeroVector, &sp78);
            DG_PutVector(&sp70, &sp70, 1);

            work->move_missile_pos_v.vx += sp70.vx;
            work->move_missile_pos_v.vy += sp70.vy;
            work->move_missile_pos_v.vz += sp70.vz;

            AN_Blast_Mini(&work->move_missile_pos);

            sp10 = work->move_missile_pos;
            sp10.vx += GV_RandS(0x100);
            sp10.vy += GV_RandS(0x100);
            sp10.vz += GV_RandS(0x100);

            AN_Blast_Mini(&sp10);
            s11g_hind_800D5FB4(work, 0);
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x100);
        }
        else
        {
            GM_GameStatus &= 0xFFB5FFFF;

            if (work->field_8E0 != 0)
            {
                NewCinemaScreenClose((GV_ACT *)work->field_8E0);
                work->field_8E0 = 0;
            }
            if (work->field_8E4 != NULL)
            {
                GV_DestroyActor(work->field_8E4);
                work->field_8E4 = NULL;
            }

            if (work->last_weapon == 9 || work->last_weapon == 4)
            {
                GM_CurrentWeaponId = work->last_weapon;
            }
            if (work->last_item == 1 || work->last_item == 12 ||
                work->last_item == 5 || work->last_item == 6)
            {
                GM_CurrentItemId = work->last_item;
            }

            work->field_60C.vx = 0x186A0;
            work->field_60C.vy = 0x61A8;
            work->field_60C.vz = 0x1B58;

            work->nMissileDemoMode2 = 0;

            work->field_5FC = work->field_60C;
            work->field_4BC = work->field_5FC;

            work->field_5C8 = 5;
            work->field_5E4 = 0x1E;

            work->move_missile_pos_v = work->field_4BC;

            work->move_missile_target_pos.vx = 0x1388;
            work->move_missile_target_pos.vy = 0x1F4;
            work->move_missile_target_pos.vz = -0xBB8;

            work->move_missile_pos_v.vx += 0x7D0;
            work->move_missile_pos_v.vy -= 0xFA0;
            work->move_missile_pos_v.vz -= 0xFA0;

            s11g_hind_800D60F0(work);
        }
        break;

    case 5:
        if (!(GV_Time & 0xF) && GV_RandU(4) == 0)
        {
            sp18.vx = GV_RandS(0x400);
            sp18.vy = GV_RandU(0x1000);
            sp18.vz = 0;

            sp20.vx = work->control.mov.vx + GV_RandS(0x1000);
            sp20.vy = work->control.mov.vy - GV_RandU(0x800);
            sp20.vz = work->control.mov.vz + GV_RandS(0x1000);

            DG_SetPos2(&sp20, &sp18);
            ReadRotMatrix(&sp40);
            NewSpark2_800CA714(&sp40);
        }

        if (work->field_5E4 > 0)
        {
            work->nMissileDemoMode = 1;
            work->move_missile_pos_v = work->field_4BC;
            s11g_hind_800D60F0(work);
        }
        else
        {
            GM_SeSet2(0, 0x3F, 0xBC);
            GM_SeSet2(0, 0x3F, 0xBD);

            work->field_5C8 = 6;
            work->field_5E4 = 0x5A;
            work->field_5E8 = 0x17;
            work->field_5EC = 0x17;
        }
        break;

    case 6:
        if (work->field_5E4 > 0)
        {
            if (work->field_5E4 == 0x57)
            {
                NewBlastoff(&work->move_missile_pos_delay, 0x14, 0, &work->field_670);
                NewBlastoff(&work->move_missile_pos_delay, 0x14, 1, &work->field_670);
                NewBlastoff(&work->move_missile_pos_delay, 0x14, 2, &work->field_670);
                NewBlastoff(&work->move_missile_pos_delay, 0x14, 3, &work->field_670);
            }

            if (work->field_5EC > 0)
            {
                work->field_5EC--;
            }
            else
            {
                GM_SeSet2(0, 0x3F, 0x4F);
                if (--work->field_5E8 <= 0)
                {
                    work->field_5E8 = 1;
                }
                work->field_5EC = work->field_5E8;
            }

            s11g_hind_800D60F0(work);

            sp80.vx = 0;
            sp80.vy = 0;
            sp80.vz = 0x3E8;

            sp88 = work->move_missile_rot;

            DG_SetPos2(&DG_ZeroVector, &sp88);
            DG_PutVector(&sp80, &sp80, 1);

            work->move_missile_pos_delay = work->move_missile_pos_blast;
            work->move_missile_pos_blast = work->move_missile_pos;

            work->move_missile_pos_v.vx += sp80.vx;
            work->move_missile_pos_v.vy += sp80.vy;
            work->move_missile_pos_v.vz += sp80.vz;
        }
        else
        {
            GM_SeSet2(0, 0x3F, 0x4F);
            work->field_5C8 = 7;
            work->field_5E4 = 0x2710;
        }
        break;

    case 7:
        if (temp >= 0xBB9)
        {
            GM_SeSet2(0, 0x3F, 0x4F);
            s11g_hind_800D60F0(work);

            sp90.vx = 0;
            sp90.vy = 0;
            sp90.vz = 0x3E8;

            sp98 = work->move_missile_rot;

            DG_SetPos2(&DG_ZeroVector, &sp98);
            DG_PutVector(&sp90, &sp90, 1);

            work->move_missile_pos_delay = work->move_missile_pos_blast;
            work->move_missile_pos_blast = work->move_missile_pos;

            work->move_missile_pos_v.vx += sp90.vx;
            work->move_missile_pos_v.vy += sp90.vy;
            work->move_missile_pos_v.vz += sp90.vz;
        }
        else
        {
            GM_SetNoise(0xFF, 0x20, &DG_ZeroVector);

            if (!GM_GameOverTimer)
            {
                GM_SetSong(0x01000001);
            }

            GM_SeSet2(0, 0xFF, 0xC0);

            work->nMissileDemoMode = 4;
            work->field_5C8 = 8;
            work->field_5E4 = 0x64;

            work->move_missile_pos_help2 = work->move_missile_target_pos;
            AN_Blast_high(&work->move_missile_pos_help2);
        }
        break;

    case 8:
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D60F0(work);

            work->move_missile_pos_help2.vx -= 0xC8;

            spA0 = work->move_missile_pos_help2;
            duration = work->field_5E4;
            duration -= 0x64;
            spA0.vz += duration * (scale = ((GV_Time % 2) * 2 - 1) * 150);

            if (GM_DifficultyFlag < 4)
            {
                if (GM_DifficultyFlag >= 2)
                {
                    if (GM_PlayerPosition.vx >= 0 || GM_PlayerPosition.vz >= -0x5DC)
                    {
                        GM_MoveTarget(&work->field_57C, &spA0);
                        GM_PowerTarget(&work->field_57C);
                    }
                }
            }

            spA0.vx += GV_RandS(0x1000);
            spA0.vz += GV_RandS(0x1000);
            AN_Blast_Rand(&spA0);

            spA0 = work->move_missile_pos_help2;
            duration2 = work->field_5E4;
            duration2 -= 0x64;
            spA0.vz += duration2 * (scale = ((GV_Time % 2) * 2 - 1) * 60);

            spA0.vx += GV_RandS(0x1000);
            spA0.vz += GV_RandS(0x1000);
            AN_Blast_Rand(&spA0);

            if (GV_RandU(2) == 0)
            {
                GM_SeSet2(0, 0xFF, 0x29);
            }
            if (GV_RandU(8) == 0)
            {
                GM_SeSet2(0, 0xFF, 0x27);
            }
            if (GV_RandU(0x10) == 0)
            {
                GM_SeSet2(0, 0xFF, 0x28);
            }

            if (GM_SnakeCurrentHealth == 0 || GM_GameOverTimer != 0)
            {
                work->nMissileDemoMode2 = 0;
                return;
            }

            if (work->field_5E4 == 5)
            {
                spA0.vx = 0x258;
                spA0.vy = 0x1F4;
                spA0.vz = -0x14B4;
                AN_Blast_high(&spA0);
            }
            if (work->field_5E4 == 4)
            {
                spA0.vx = 0x104;
                spA0.vy = 0x1F4;
                spA0.vz = -0x9C4;
                AN_Blast_high(&spA0);
            }
            if (work->field_5E4 == 2)
            {
                spA0.vx = -0x23A;
                spA0.vy = 0x1F4;
                spA0.vz = -0xF3C;
                AN_Blast_high(&spA0);
            }

            work->field_948 -= 8;
            if (work->field_948 < 0)
            {
                work->field_948 = GV_RandU(0x80) + 0x80;
            }

            GM_PadVibration = GV_RandU(2);
            GM_PadVibration2 = work->field_948;

            if (GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0 &&
                work->field_5E4 == 0x50)
            {
                work->move_missile_pos_help2 = work->move_missile_target_pos;

                work->field_8E0 = NewCinemaScreen(0x77359400, 1);

                GM_GameStatus |= 0x10000000;
                GM_GameStatus |= 0x4A0040;
                work->nMissileDemoMode2 = 0x3E7;

                if (work->field_94C != 1)
                {
                    work->field_8E4 = NewBlurPure();
                }

                work->last_item = GM_CurrentItemId;
                work->last_weapon = GM_CurrentWeaponId;

                if (GM_CurrentItemId == 1 || GM_CurrentItemId == 12 ||
                    GM_CurrentItemId == 5 || GM_CurrentItemId == 6)
                {
                    GM_CurrentItemId = -1;
                }

                if (GM_CurrentWeaponId == 9 || GM_CurrentWeaponId == 4)
                {
                    GM_CurrentWeaponId = -1;
                }

                work->field_60C.vx = 0x61A8;
                work->field_60C.vy = 0x2710;
                work->field_60C.vz = -0x7D0;

                work->field_5FC = work->field_60C;
                work->field_4BC = work->field_5FC;

                work->field_908.vx = 0;
                work->field_908.vy = 0;
                work->field_908.vz = 0;

                work->field_910 = work->field_908;

                work->field_918.vx = work->field_60C.vx;
                work->field_918.vy = work->field_60C.vy;
                work->field_918.vz = work->field_60C.vz;
                work->field_918.vx -= 0x3E8;
                work->field_918.vy += 0xBB8;
                work->field_918.vz -= 0x1F4;

                work->field_920 = work->field_918;

                DG_LookAt(DG_Chanl(0), &work->field_918, &work->field_908, 0x140);

                GM_Camera.interp_mode = 0;
                gUnkCameraStruct2_800B7868.position = work->field_918;
                gUnkCameraStruct2_800B7868.target = work->field_908;

                s11g_hind_800D619C(work, 9);
            }
            else if (work->field_5E4 < 0x50)
            {
                work->field_60C.vx = 0x2710;
                work->field_60C.vy = 0x2710;
                work->field_60C.vz = -0x7D0;

                work->field_5FC = work->field_60C;
                work->field_4BC = work->field_5FC;

                DG_LookAt(DG_Chanl(0), &work->field_918, &work->field_908, 0x140);

                GM_Camera.interp_mode = 0;
                gUnkCameraStruct2_800B7868.position = work->field_918;
                gUnkCameraStruct2_800B7868.target = work->field_908;

                if (!(GV_Time & 3))
                {
                    sp18.vx = GV_RandS(0x400);
                    sp18.vy = GV_RandU(0x1000);
                    sp18.vz = 0;

                    sp20.vx = work->field_60C.vx + GV_RandU(0x1000) + 0x3E8;
                    sp20.vy = work->field_60C.vy;
                    sp20.vz = work->field_60C.vz + GV_RandS(0x800);

                    DG_SetPos2(&sp20, &sp18);
                    ReadRotMatrix(&sp40);
                    NewSpark2_800CA714(&sp40);
                }
            }
            else
            {
                GM_SetNoise(0xFF, 0x20, &DG_ZeroVector);
            }
        }
        else
        {
            if (GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0)
            {
                work->field_5C8 = 9;
                work->field_5E4 = 0x96;
                work->field_5E8 = 5;

                work->field_60C.vx = 0x7530;
                work->field_60C.vy = 0x32C8;
                work->field_60C.vz = -0x2710;

                work->field_908 = GM_PlayerPosition;

                work->field_918.vx = -0x2AF8;
                work->field_918.vy = 0x1388;
                work->field_918.vz = 0x189C;

                work->field_910.vx = work->field_4BC.vx;
                work->field_910.vy = work->field_4BC.vy;
                work->field_910.vz = work->field_4BC.vz;

                work->field_920 = work->field_918;

                s11g_hind_800D5CD8(&work->field_918, &work->field_908, &sp30);

                sp38.vx = 0;
                sp38.vy = 0x1000;
                sp38.vz = 0;

                DG_SetPos2(&work->field_918, &sp30);
                DG_PutVector(&sp38, &sp38, 1);

                DG_LookAt(DG_Chanl(0), &work->field_918, &sp38, 0x140);

                GM_Camera.interp_mode = 0;
                gUnkCameraStruct2_800B7868.position = work->field_918;
                gUnkCameraStruct2_800B7868.target = work->field_908;

                if (work->field_8EC != -1)
                {
                    GCL_ExecProc(work->field_8EC, 0);
                }

                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x20);
            }
            else
            {
                work->nMissileDemoMode2 = 0;
                return;
            }
        }
        break;

    case 9:
        if (GM_SnakeCurrentHealth == 0 || GM_GameOverTimer != 0)
        {
            work->nMissileDemoMode2 = 0;
            return;
        }

        if (!(GV_Time & 7))
        {
            sp18.vx = GV_RandS(0x400);
            sp18.vy = GV_RandU(0x1000);
            sp18.vz = 0;

            scatter = GV_RandU(0x1000);
            scatter += 0x3E8;
            sp20.vx = work->field_60C.vx - scatter;
            sp20.vy = work->field_60C.vy - GV_RandU(0x800);
            sp20.vz = work->field_60C.vz + GV_RandS(0x800);

            DG_SetPos2(&sp20, &sp18);
            ReadRotMatrix(&sp40);
            NewSpark2_800CA714(&sp40);
        }

        if (work->field_5E4 > 0)
        {
            work->field_910.vx = work->field_4BC.vx;
            work->field_910.vy = work->field_4BC.vy + 0x3E8;
            work->field_910.vz = work->field_4BC.vz;

            work->field_60C.vx = 0x7530;
            work->field_60C.vy = 0x32C8;
            work->field_60C.vz = -0x2710;

            Function_800D63A4(&work->field_908, &work->field_910, 0x80);

            s11g_hind_800D5CD8(&work->field_918, &work->field_908, &sp30);

            sp38.vx = 0;
            sp38.vy = 0x17D0;
            sp38.vz = 0;

            DG_SetPos2(&work->field_918, &sp30);
            DG_PutVector(&sp38, &sp38, 1);

            DG_LookAt(DG_Chanl(0), &work->field_918, &sp38,
                      (0x96 - work->field_5E4) * 4 + 0x140);

            GM_Camera.interp_mode = 0;
            gUnkCameraStruct2_800B7868.position = work->field_918;
            gUnkCameraStruct2_800B7868.target = work->field_908;

            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x20);

            if (work->field_5E4 == 0x1E)
            {
                work->field_900 = 1;
            }
            if (work->field_5E4 == 0x32)
            {
                GM_SeSet2(0, 0x7F, 0x82);
            }
        }
        else
        {
            work->field_910.vx = work->field_4BC.vx;
            work->field_910.vy = work->field_4BC.vy;
            work->field_910.vz = work->field_4BC.vz;

            work->field_60C.vx = 0x7530;
            work->field_60C.vy = 0x32C8;
            work->field_60C.vz = -0x2710;

            Function_800D63A4(&work->field_908, &work->field_910, 0x80);

            s11g_hind_800D5CD8(&work->field_918, &work->field_908, &sp30);

            sp38.vx = 0;
            sp38.vy = 0x1000;
            sp38.vz = 0;

            DG_SetPos2(&work->field_918, &sp30);
            DG_PutVector(&sp38, &sp38, 1);

            DG_LookAt(DG_Chanl(0), &work->field_918, &sp38,
                      (0x96 - work->field_5E4) * 6 + 0x140);

            GM_Camera.interp_mode = 0;
            gUnkCameraStruct2_800B7868.position = work->field_918;
            gUnkCameraStruct2_800B7868.target = work->field_908;

            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 0x20);

            work->field_5C8 = 10;
            work->field_5E4 = 0x1E;
            work->field_8E8 = NewFadeInOut(0, 0x1E);
        }
        break;

    case 10:
        if (GM_SnakeCurrentHealth == 0 || GM_GameOverTimer != 0)
        {
            work->nMissileDemoMode2 = 0;
            return;
        }

        if (work->field_5E4 > 0)
        {
            work->field_910.vx = work->field_4BC.vx;
            work->field_910.vy = work->field_4BC.vy;
            work->field_910.vz = work->field_4BC.vz;

            Function_800D63A4(&work->field_908, &work->field_910, 0x80);

            s11g_hind_800D5CD8(&work->field_918, &work->field_908, &sp30);

            sp38.vx = 0;
            sp38.vy = 0x1000;
            sp38.vz = 0;

            DG_SetPos2(&work->field_918, &sp30);
            DG_PutVector(&sp38, &sp38, 1);

            DG_LookAt(DG_Chanl(0), &work->field_918, &sp38, 0x4C4);

            GM_Camera.interp_mode = 0;
            gUnkCameraStruct2_800B7868.position = work->field_918;
            gUnkCameraStruct2_800B7868.target = work->field_908;
        }
        else
        {
            GM_GameStatus &= 0xEFFFFFFF;

            NewCinemaScreenClose((GV_ACT *)work->field_8E0);
            work->field_8E0 = 0;

            work->target1->damaged &= ~TARGET_POWER;
            work->target2->damaged &= ~TARGET_POWER;
            work->target3->damaged &= ~TARGET_POWER;

            work->field_658 = 3;
            work->field_5C4 = 0;
            work->field_5C8 = 0;

            if (!GM_GameOverTimer)
            {
                GM_SetSong(0xFF0000FE);
            }
        }
        break;
    }

    work->field_60C.vx += rsin(GV_Time * 0x16A) / 4;
    work->field_60C.vy += rsin(GV_Time * 0xE8) / 16;
    work->field_60C.vz += rsin(GV_Time * 0x124) / 4;
}


void s11g_hind_800D9344(HindWork *work)
{
    VECTOR  sp10;
    SVECTOR sp20;

    switch (work->field_5C8)
    {
    case 0:
        if ((work->field_430 * 7) / 8 < work->field_434)
        {
            s11g_hind_800D5E44(work, (GV_RandU(4096) % 2) + 130);
        }
        else
        {
            switch (work->field_8C4++ % 3)
            {
            case 0:
                s11g_hind_800D619C(work, 25);
                break;
            case 1:
                s11g_hind_800D619C(work, 26);
                break;
            case 2:
                s11g_hind_800D619C(work, 27);
                break;
            }
        }

        work->field_5C8 = 4;
        work->field_5E4 = GV_RandU(8) + 32;
        work->field_8D0 = 1;

        sp20.vx = (GV_RandU(4096) + 10000) * (GV_RandU(2) * 2 - 1);
        sp20.vy = (-1000 - GV_RandU(4096));
        sp20.vz = (GV_RandU(4096) + 10000) * (GV_RandU(2) * 2 - 1);

        work->field_60C.vx += sp20.vx;
        work->field_60C.vy += sp20.vy;
        work->field_60C.vz += sp20.vz;
        work->field_5F4 += GV_RandS(256);
        /* fallthrough */
    case 4:
        if (work->field_5E4 > 0)
        {
            sp10.vx = work->field_60C.vx - work->field_5FC.vx;
            sp10.vz = work->field_60C.vz - work->field_5FC.vz;
            SquareRoot0(sp10.vx * sp10.vx + sp10.vz * sp10.vz);
            s11g_hind_800D62BC(&work->field_60C, &work->field_5FC, 32);
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 32);
        }
        else
        {
            work->field_5C8 = 5;
            work->field_5E4 = GV_RandU(8) + 32;
            work->field_60C = work->field_4BC;
        }
        break;
    case 5:
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 16);
        }
        else
        {
            work->field_64C = 0;

            if (work->field_5C4 == 2)
            {
                work->field_5C8 = 6;
                work->field_5E4 = 0;
            }
            else if (work->field_5CC == 1 && work->field_5D0 == 5)
            {
                work->field_5C4 = work->field_5CC;
                work->field_5C8 = work->field_5D0;
                work->field_5E4 = 5;
            }
            else
            {
                work->field_5C8 = 0;
                work->field_5C4 = work->field_5CC;
            }
        }
        break;
    }
}

void s11g_hind_800D96B0(HindWork *work)
{
    int value;

    switch (work->field_5C8)
    {
    case 0:
        work->field_5C8 = 4;
        work->field_5E4 = GV_RandU(16) + 30;

        if (work->field_60C.vz < 4000 || work->control.mov.vz < 4000)
        {
            work->field_60C.vy = 10000;
        }
        else
        {
            work->field_60C.vy = (work->field_60C.vy + 13000) / 2;
        }
    case 4:
        work->field_5D4 = 1;
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 16);
            return;
        }

        work->field_5C8 = 5;
        work->field_5E4 = GV_RandU(16) + 20;
        work->field_5E8 = GV_RandU(2);
        work->field_60C.vx = (rcos(work->field_5F4) * 25000) / 4096 + 9000;
        work->field_60C.vz = (rsin(work->field_5F4) * 25000) / 4096 + 9000;

        if (work->field_60C.vz < 4000 || work->control.mov.vz < 4000)
        {
            work->field_60C.vy = (work->field_60C.vy + 5000) / 2;
        }
        else
        {
            work->field_60C.vy = (work->field_60C.vy + 13000) / 2;
        }
        s11g_hind_800D61F8(work);
        return;

    case 5:
        if (work->field_5E4 < 10)
        {
            work->field_5D4 = 1;
        }

        work->field_62C.vx = GM_PlayerPosition.vx +
                             work->field_664.vx + work->field_65C.vx * work->field_5E4;
        work->field_62C.vy = GM_PlayerPosition.vy +
                             work->field_664.vy + work->field_65C.vy * work->field_5E4;
        work->field_62C.vz = GM_PlayerPosition.vz +
                             work->field_664.vz + work->field_65C.vz * work->field_5E4;

        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 40);
            return;
        }

        if (work->field_5E8 > 0)
        {
            work->field_5E8--;
            work->field_5C8 = 5;
            value = GV_RandU(16);
            work->field_5E4 = value + 40;
            value = GV_RandU(2);
            if (value != 0)
            {
                value = GV_RandU(64) + 256;
                work->field_5F4 += value;
            }
            else
            {
                value = GV_RandU(64) + 256;
                work->field_5F4 -= value;
            }
            work->field_60C.vx = rcos(work->field_5F4) * 25000 / 4096;
            work->field_60C.vz = rsin(work->field_5F4) * 25000 / 4096;
            if (work->field_60C.vz < 4000 || work->control.mov.vz < 4000)
            {
                work->field_60C.vy = (work->field_60C.vy + 8000) / 2;
            }
            else
            {
                work->field_60C.vy = (work->field_60C.vy + 15000) / 2;
            }
            s11g_hind_800D61F8(work);
            return;
        }

        work->field_5C8 = 6;
        value = GV_RandU(16);
        work->field_5E4 = value + 16;
        return;

    case 6:
        if (work->field_5E4 > 0)
        {
            goto move_32;
        }

        work->field_8CC = 1;
        work->field_5C8 = 7;
        value = GV_RandU(32);
        work->field_5E4 = value + 70;
        work->field_5F4 += 2048;
        work->field_60C.vx = (rcos(work->field_5F4) * 25000) / 4096 + 9000;
        work->field_60C.vy = 13000;
        work->field_60C.vz = (rsin(work->field_5F4) * 25000) / 4096 + 9000;
        return;

    case 7:
        work->field_5D4 = 1;
        if (work->field_5E4 > 0)
        {
        move_32:
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 32);
            return;
        }
        else
        {
            work->field_5C4 = 1;
            work->field_5C8 = 0;
        }
        break;
    }
}

void s11g_hind_800D9B80(HindWork *work)
{
    int value;
    int heading;

    switch (work->field_5C8)
    {
    case 0:
        work->field_5C8 = 4;
        work->field_5E4 = 20;
        work->field_60C = work->field_4BC;
        work->field_60C.vy = 10000;
        work->field_5F8 = GV_RandU(2);
        /* fallthrough */

    case 4:
        work->field_5D4 = 1;
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 8);
            return;
        }

        work->field_5F4 &= 0xFFF;
        if ((unsigned int)(work->field_5F4 - 0x101) < 0x5FF)
        {
            work->field_5C8 = 4;
            work->field_5E4 = 2;

            switch (GM_DifficultyFlag)
            {
            case DIFFICULTY_VERY_EASY:
            case DIFFICULTY_EASY:
            case DIFFICULTY_NORMAL:
            default:
                value = 8;
                break;
            case DIFFICULTY_HARD:
                value = 16;
                break;
            case DIFFICULTY_EXTREME:
                value = 16;
                break;
            }

            {
                int res;
                int heading;

                heading = work->field_5F4;
                if (heading >= 0x400)
                {
                    res = heading + value;
                }
                else
                {
                    res = heading - value;
                }
                work->field_5F4 = res;
            }

            work->field_60C.vy = 13000;
            goto Ltrig;
        }
        else
        {
            work->field_5C8 = 5;

            switch (GM_DifficultyFlag)
            {
            case DIFFICULTY_VERY_EASY:
            case DIFFICULTY_EASY:
            case DIFFICULTY_NORMAL:
            default:
                work->field_5E4 = GV_RandU(32) + 70;
                work->field_5E8 = (GV_RandU(4) * 4) + 4;
                break;
            case DIFFICULTY_HARD:
                work->field_5E4 = GV_RandU(16) + 20;
                work->field_5E8 = GV_RandU(2) + 3;
                break;
            case DIFFICULTY_EXTREME:
                work->field_5E4 = GV_RandU(16) + 20;
                work->field_5E8 = GV_RandU(2) + 2;
                break;
            }

            work->field_60C.vy = 13000;
        }

    Ltrig:
        work->field_60C.vx = rcos(work->field_5F4) * 8;
        work->field_60C.vz = rsin(work->field_5F4) * 8;
        return;

    case 5:
    {
        int value;

        if (work->field_5E4 > 0)
        {
            switch (GM_DifficultyFlag)
            {
            case DIFFICULTY_VERY_EASY:
            case DIFFICULTY_EASY:
            case DIFFICULTY_NORMAL:
            default:
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 40);
                break;
            case DIFFICULTY_HARD:
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 32);
                break;
            case DIFFICULTY_EXTREME:
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 32);
                break;
            }
            return;
        }

        if (work->field_5E8 > 0)
        {
            work->field_5E8--;
            work->field_5C8 = 5;

            switch (GM_DifficultyFlag)
            {
            case DIFFICULTY_VERY_EASY:
            case DIFFICULTY_EASY:
            case DIFFICULTY_NORMAL:
            default:
                work->field_5E4 = GV_RandU(32) + 30;
                break;
            case DIFFICULTY_HARD:
                work->field_5E4 = GV_RandU(16) + 20;
                break;
            case DIFFICULTY_EXTREME:
                work->field_5E4 = GV_RandU(16) + 20;
                break;
            }

            value = work->field_5F4;
            if ((unsigned int)(value - 0x101) < 0x5FF)
            {
                if (value >= 0x401)
                {
                    work->field_5F8 = 1;
                }
                else
                {
                    work->field_5F8 = 0;
                }

                work->field_5E8 = (GV_RandU(4) * 2) + 4;
            }
            else if ((unsigned int)(value - 0xA01) < 0x402 &&
                     !(GV_Time & 0x3F) && (GV_RandU(2) == 0))
            {
                work->field_5E8 = (GV_RandU(4) * 2) + 4;
                work->field_5F8 = 1 - work->field_5F8;
            }

            if (work->field_5F8 != 0)
            {
                work->field_5F4 += 0x100;
            }
            else
            {
                work->field_5F4 -= 0x100;
            }

            work->field_60C.vx = (rcos(work->field_5F4) * 30000) / 4096;
            work->field_60C.vz = (rsin(work->field_5F4) * 30000) / 4096;
            work->field_60C.vy = (work->field_60C.vy - 15000) / 2;
            return;
        }

        work->field_5F4 &= 0xFFF;
        work->field_5E8 = GV_RandU(2);
        work->field_5E4 = GV_RandU(16) + 60;
        value = work->field_5F8;

        if (value != 0)
        {
            work->field_5F4 += 0x100;
        }
        else
        {
            work->field_5F4 -= 0x100;
        }

        work->field_5C8 = 6;
        return;
    }

    case 6:
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 16);
            return;
        }

        work->field_8D4 = 1;
        work->field_5C8 = 7;
        work->field_5E4 = GV_RandU(16) + 60;

        heading = work->field_5F4;
        if (work->field_5F8 != 0)
        {
            heading += GV_RandU(0x100);
        }
        else
        {
            heading -= GV_RandU(0x100);
        }

        if ((unsigned int)(work->field_5F4 - 0x1F5) >= 0x44B)
        {
            work->field_5F4 = heading;
        }

        work->field_60C.vx = (rcos(work->field_5F4) * 20000) / 4096;
        work->field_60C.vy = 10000;
        work->field_60C.vz = (rsin(work->field_5F4) * 20000) / 4096;
        return;

    case 7:
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 4);
            return;
        }

        work->field_5C8 = 8;

        switch (GM_DifficultyFlag)
        {
        case DIFFICULTY_VERY_EASY:
        case DIFFICULTY_EASY:
        case DIFFICULTY_NORMAL:
        default:
            work->field_5E4 = GV_RandU(8) + 32;
            work->field_5E8 = GV_RandU(2) + 2;
            break;
        case DIFFICULTY_HARD:
            work->field_5E4 = GV_RandU(8) + 32;
            work->field_5E8 = GV_RandU(2) + 1;
            break;
        case DIFFICULTY_EXTREME:
            work->field_5E4 = GV_RandU(4) + 32;
            work->field_5E8 = GV_RandU(2) + 1;
            break;
        }

        work->field_60C.vx = (rcos(work->field_5F4) * 25000) / 4096;
        work->field_60C.vz = (rsin(work->field_5F4) * 25000) / 4096;
        work->field_60C.vy = (work->field_60C.vy + 10000) / 2;

        switch (work->field_8C0++ % 4)
        {
        case 1:
            s11g_hind_800D619C(work, 0x17);
            break;
        case 0:
        case 2:
            s11g_hind_800D5E54(0, (SVECTOR *)&work->field_964, 0x84);
            break;
        case 3:
            s11g_hind_800D619C(work, 0x18);
            break;
        }
        return;

    case 8:
        work->field_5D4 = 1;
        if (work->field_5E4 > 0)
        {
            switch (GM_DifficultyFlag)
            {
            case DIFFICULTY_HARD:
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 64);
                break;
            case DIFFICULTY_EXTREME:
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 64);
                break;
            default:
                s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 64);
                break;
            }
            return;
        }

        if (work->field_5E8 > 0)
        {
            int value;

            work->field_5E8--;
            work->field_5C8 = 8;
            work->field_5E4 = GV_RandU(8) + 32;
            work->field_5F8 = GV_RandU(2);

            if (work->field_5F8 != 0)
            {
                value = GV_RandS(0x80) - 0x200;
                work->field_5F4 -= value;
            }
            else
            {
                value = GV_RandS(0x80) - 0x200;
                work->field_5F4 += value;
            }

            work->field_60C.vx = (rcos(work->field_5F4) * 25000) / 4096 + 5000;
            work->field_60C.vz = (rsin(work->field_5F4) * 25000) / 4096 + 5000;

            if (work->field_60C.vz < 4000)
            {
                work->field_60C.vy = (work->field_60C.vy + 13000) / 2;
            }
            else
            {
                work->field_60C.vy = (work->field_60C.vy + 10000) / 2;
            }
            return;
        }

        if ((work->field_434 < work->field_430 / 5) && (GV_RandU(4) < 3))
        {
            work->field_5C8 = 5;
            work->field_5E4 = GV_RandU(32) + 30;
            work->field_5E8 = (GV_RandU(4) * 4) + 4;

            work->field_5F4 &= 0xFFF;
            work->field_5F4 = (work->field_5F4 / 0x200) * 0x200 + 0x100;

            work->field_60C.vx = (rcos(work->field_5F4) * 30000) / 4096;
            work->field_60C.vz = (rsin(work->field_5F4) * 30000) / 4096;
            work->field_60C.vy = (work->field_60C.vy + 10000) / 2;
            return;
        }

        work->field_5C4 = 2;
        work->field_5C8 = 0;
        break;
    }
}

void s11g_hind_800DA534(HindWork *work)
{
    int f5F4;

    s11g_hind_800D61F8(work);
    work->field_5C8 = 5;
    work->field_5E4 = 100;
    *(volatile int *)&work->field_5F8 = GV_RandU(2);
    *(volatile int *)&work->field_5F4 = (*(volatile int *)&work->field_5F4 + 2048) & 0xFFF;
    f5F4 = *(volatile int *)&work->field_5F4;
    if ((u_int)(f5F4 - 0x101) < 0x5FF)
    {
        work->field_5F4 = (f5F4 < 0x400) ? 0x100 : 0x700;
    }
    work->field_60C.vx = rcos(work->field_5F4) * 43;
    work->field_60C.vy = (work->field_60C.vy + 10000) / 2;
    work->field_60C.vz = rsin(work->field_5F4) * 43;
}

void s11g_hind_800DA614(HindWork *work)
{
    int amount;

    s11g_hind_800D61F8(work);

    work->field_5C8 = 6;
    work->field_5E4 = GV_RandU(8) + 16;

    switch (GM_DifficultyFlag)
    {
    default:
    case DIFFICULTY_EASY:
    case DIFFICULTY_NORMAL:
        if ((work->field_5E8 < 10) && ((work->field_5E8 & 3) == 0))
        {
            if (GV_RandU(2) == 0)
            {
                work->field_5F8 = 1 - work->field_5F8;
            }
        }

        amount = 64;
        break;
    case DIFFICULTY_HARD:
        if ((work->field_5E8 == 5) || (work->field_5E8 == 10))
        {
            if (GV_RandU(2) == 0)
            {
                work->field_5F8 = 1 - work->field_5F8;
            }
        }

        amount = 70;
        break;
    case DIFFICULTY_EXTREME:
        if ((work->field_5E8 == 5) || (work->field_5E8 == 10))
        {
            if (GV_RandU(2) == 0)
            {
                work->field_5F8 = 1 - work->field_5F8;
            }
        }

        amount = 72;
        break;
    }

    if (work->field_5F8 != 0)
    {
        work->field_5F4 += amount;
    }
    else
    {
        work->field_5F4 -= amount;
    }

    work->field_60C.vx = rcos(work->field_5F4) * ((work->field_5E8 / 2) + 29);
    work->field_60C.vy = 32000;
    work->field_60C.vz = rsin(work->field_5F4) * ((work->field_5E8 / 2) + 29);
}

void s11g_hind_800DA7C4(HindWork *work)
{
    switch (work->field_5C8)
    {
    case 0:
        work->field_5C8 = 4;
        work->field_5E4 = 0;
        work->field_60C = work->field_4BC;
        work->field_60C.vy = 13000;
        /* fallthrough */
    case 4:
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 32);
        }
        else
        {
            work->field_5C8 = 7;
            work->field_5E4 = 0;
        }
        break;
    case 5:
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 128);
            work->field_5D4 = 1;
        }
        else if (((work->field_430 * 2) / 3) < work->field_434)
        {
            if (GV_DiffDirS(work->field_5F4, work->control.turn.vy) > 0)
            {
                work->field_5F8 = 1;
            }
            else
            {
                work->field_5F8 = 0;
            }

            work->field_5E8 = 24;
            s11g_hind_800DA614(work);
        }
        else
        {
            work->field_5C8 = 8;
            work->field_5E4 = GV_RandU(16) + 32;
            work->field_60C.vx = (rcos(work->field_5F4) * 30000) / 4096;
            work->field_60C.vy = 25000;
            work->field_60C.vz = (rsin(work->field_5F4) * 30000) / 4096;
            work->field_5F4 += (GV_RandS(126) + 700) * (GV_RandU(2) * 2 - 1);
            work->field_5F4 &= 0xFFF;
        }
        break;
    case 6:
        if (work->field_5E8 > 9)
        {
            work->field_62C = work->field_60C;
        }

        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 64);
        }
        else if (work->field_5E8 > 0)
        {
            s11g_hind_800DA614(work);
            work->field_5E8--;
        }
        else
        {
            work->field_5C8 = 7;
            work->field_5E4 = 10;
        }
        break;
    case 7:
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 32);
        }
        else
        {
            work->field_8CC = 1;
            s11g_hind_800DA534(work);
        }
        break;
    case 8:
        if (work->field_5E4 > 0)
        {
            s11g_hind_800D62BC(&work->field_5FC, &work->field_60C, 128);
        }
        else
        {
            work->field_5C4 = 2;
            work->field_5C8 = 0;
        }
        break;
    }
}

void s11g_hind_800DAAC8(HindWork *work)
{
    SVECTOR rot;
    SVECTOR svec;
    SVECTOR sp20;
    SVECTOR pos;
    SVECTOR svec2;
    SVECTOR svec3;
    int     s1, s2;
    int     dist;
    int     roundedDistance;
    int     delta;
    int     dx, dz;
    int     dv, dvy;
    int     len;

    work->field_5D4 = 0;
    work->field_5F4 = (work->field_5F4 + 0x1000) & 0xFFF;
    work->field_62C.vx = GM_PlayerPosition.vx;
    work->field_62C.vy = GM_PlayerPosition.vy;
    work->field_62C.vz = GM_PlayerPosition.vz;
    work->field_5E0++;
    work->field_5E4--;
    work->field_5EC--;

    if (work->field_8FC > 0)
    {
        work->field_8FC--;
    }

    if (work->field_434 < work->field_430 / 3 && !(GV_Time & 3))
    {
        s11g_hind_800D66F0(work);
    }

    if (work->field_5C4 != 4 && work->field_658 == 0 && work->control.mov.vy >= 0x2329)
    {
        if (work->field_8FC == 0 ||
            (work->field_434 < (work->field_430 * 2) / 3 && work->field_8FC > 0))
        {
            if (work->field_8FC != 0)
            {
                s11g_hind_800D5E54(0, (SVECTOR *)&work->field_964, 0x81);
            }
            work->field_8FC = -1;
            work->field_658 = 1;
            work->field_5C4 = 0;
            work->field_5C8 = 0;
        }
    }

    switch (work->field_658)
    {
    case 0:
        if (work->field_5C4 != 4 && work->field_64C != 0)
        {
            work->field_5CC = work->field_5C4;
            work->field_5C4 = 4;
            work->field_5D0 = work->field_5C8;
            work->field_5C8 = 0;
        }
        switch (work->field_5C4)
        {
        case 0:
            s11g_hind_800DA7C4(work);
            break;
        case 1:
            s11g_hind_800D9B80(work);
            break;
        case 2:
            s11g_hind_800D96B0(work);
            break;
        case 4:
            s11g_hind_800D9344(work);
            break;
        }
        break;
    case 1:
        if (work->field_5C4 == 0)
        {
            s11g_hind_800D6848(work);
        }
        break;
    case 2:
        if (work->field_5C4 == 0)
        {
            s11g_hind_800D7644(work);
        }
        break;
    case 3:
        work->field_A74 = 1;
        GV_DestroyActor(&work->actor);
        break;
    }

    s1 = work->field_5E0;
    s2 = s1 - 1;
    work->field_5FC.vx += rsin(s1 * 23) - rsin(s2 * 23);
    work->field_5FC.vz += rsin(s1 * 32) - rsin(s2 * 32);

    if (amissile_alive_8009F490 == 1)
    {
        work->field_93C = 1;
    }
    else
    {
        if (work->field_658 == 0 && work->field_60C.vy > 0)
        {
            if (work->field_5FC.vy > 20000)
            {
                work->field_5FC.vy = 20000;
            }
            if (gUnkCameraStruct2_800B7868.position.vy < 10000)
            {
                if (work->field_93C == 0)
                {
                    work->field_93C = 1;
                    work->field_5FC.vy += 5000;
                    work->field_4BC.vy = work->field_5FC.vy;
                }
                work->field_5FC.vy -= (work->field_5FC.vy - 15000) / 16;
            }
            else
            {
                if (work->field_93C == 1)
                {
                    work->field_93C = 0;
                    work->field_5FC.vy -= 5000;
                    work->field_4BC.vy = work->field_5FC.vy;
                }
                work->field_5FC.vy -= (work->field_5FC.vy - 10000) / 16;
            }
        }
    }

    if (GM_GameStatus & (GAME_FLAG_BIT_07 | STATE_BEHIND_CAMERA))
    {
        pos.vx = (gUnkCameraStruct2_800B7868.position.vx * 31 + work->field_4BC.vx) / 32;
        pos.vy = gUnkCameraStruct2_800B7868.position.vy;
        pos.vz = (gUnkCameraStruct2_800B7868.position.vz * 31 + work->field_4BC.vz) / 32;
    }
    else
    {
        pos.vx = (GM_PlayerPosition.vx * 31 + work->field_4BC.vx) / 32;
        pos.vy = GM_PlayerPosition.vy;
        pos.vz = (GM_PlayerPosition.vz * 31 + work->field_4BC.vz) / 32;
    }

    dist = SquareRoot0(pos.vx * pos.vx + pos.vy * pos.vy + pos.vz * pos.vz);
    *(SVECTOR *)&work->field_964 = pos;

    delta = dist - work->field_8C8;
    work->field_8C8 = dist;

    if (work->field_900 != 0)
    {
        s11g_hind_800D6260(&work->field_4BC.vx, &work->field_5FC.vx, &dv, 4);
        sp20.vx = dv / 2;
        s11g_hind_800D6260(&work->field_4BC.vy, &work->field_5FC.vy, &dvy, 4);
        sp20.vy = 0;
        s11g_hind_800D6260(&work->field_4BC.vz, &work->field_5FC.vz, &dv, 4);
        sp20.vz = -dv / 2;
        goto Lclamp;
    }
    else
    {
        s11g_hind_800D6260(&work->field_4BC.vx, &work->field_5FC.vx, &dv, 32);
        sp20.vx = dv / 2;
        s11g_hind_800D6260(&work->field_4BC.vy, &work->field_5FC.vy, &dvy, 16);
        sp20.vy = 0;
        s11g_hind_800D6260(&work->field_4BC.vz, &work->field_5FC.vz, &dv, 32);
        sp20.vz = -dv / 2;
    }
Lclamp:

    if (sp20.vx > 0x80)
    {
        sp20.vx = 0x80;
    }
    else if (sp20.vx < -0x80)
    {
        sp20.vx = -0x80;
    }

    if (sp20.vz > 0x80)
    {
        sp20.vz = 0x80;
    }
    else if (sp20.vz < -0x80)
    {
        sp20.vz = -0x80;
    }

    dz = (work->field_62C.vz - work->field_4BC.vz) >> 1;
    dx = (work->field_62C.vx - work->field_4BC.vx) >> 1;

    rot.vx = 0;
    rot.vy = work->control.rot.vy;
    rot.vz = 0;
    DG_SetPos2(&DG_ZeroVector, &rot);
    DG_PutVector(&sp20, &sp20, 1);

    svec.vx = sp20.vz;
    svec.vy = ratan2(dx, dz) & 0xFFF;
    svec.vz = sp20.vx;

    switch (work->field_5C4)
    {
    case 0:
        s11g_hind_800D648C(&work->control.turn, &svec, 0x40);
        break;
    case 1:
        s11g_hind_800D648C(&work->control.turn, &svec, 0x10);
        break;
    case 2:
        s11g_hind_800D648C(&work->control.turn, &svec, 0x20);
        break;
    case 4:
        switch (work->field_5C8)
        {
        case 4:
        {
            int dv4;
            svec2 = svec;
            dv4 = (work->field_5E4 / 10) * 512 - 0x100;
            svec2.vy += dv4;
            s11g_hind_800D648C(&work->control.turn, &svec2, 0x20);
        }
        case 5:
        {
            int dv5;
            svec3 = svec;
            dv5 = (work->field_5E4 / 10) * 256 - 0x80;
            svec3.vy -= dv5;
            s11g_hind_800D648C(&work->control.turn, &svec3, 0x20);
            break;
        }
        }
        break;
    }

    if (work->field_900 != 0)
    {
        if (!(GV_Time & 0xF) || !GV_RandU(16))
        {
            {
                int rounded;

                roundedDistance = dist < 0;
                rounded = roundedDistance ? (roundedDistance = dist + 7) : dist;
                len = rounded >> 3;
            }
            svec2 = work->control.mov;
            svec2.vx += GV_RandU(0x8000) % len;
            svec2.vy += (GV_RandU(0x8000) % len) / 4;
            svec2.vz += GV_RandU(0x8000) % len;
            AN_Blast_Rand(&svec2);

            GM_SeSet2(0, 0x3F, 0xB0);
            GM_SeSet2(0, 0x3F, 0x29);
            if (GV_RandU(2))
            {
                GM_SeSet2(0, 0x3F, 0x27);
            }
            if (GV_RandU(2))
            {
                GM_SeSet2(0, 0x3F, 0x28);
            }

            work->control.turn.vx += GV_RandS(0x200);
            work->control.turn.vy += GV_RandS(0x200);
            work->field_948 = 0xFF;
        }

        GM_PadVibration = GV_RandU(2);
        GM_PadVibration2 = work->field_948;
        work->field_948 -= 8;
        s11g_hind_800D648C(&work->control.turn, &svec, 0x10);
    }

    if (work->field_95C > 0)
    {
        if (--work->field_95C == 0)
        {
            s11g_hind_800D5E54(0, &pos, work->field_960);
        }
    }

    if (work->field_940 == -1)
    {
        work->field_940 = 1;
        if (GM_GameOverTimer == 0)
        {
            GM_SetSong(0x01000002);
        }
    }

    if (GM_SnakeCurrentHealth != 0 && GM_GameOverTimer == 0)
    {
        if (work->field_940 == 0 && work->control.mov.vy > 0)
        {
            work->field_940 = 1;
            GM_SetSong(0x01FFFF03);
            if (GM_GameOverTimer == 0)
            {
                GM_SetSong(0xFF0000FE);
            }
            work->field_944 = 30;
        }
        else if (work->field_940 == 1 && work->control.mov.vy < 0)
        {
            work->field_940 = 0;
            s11g_hind_800D5E54(0, &work->control.mov, 0xC8);
            GM_SeSet2(0, 0x7F, 0xCC);
            if (GM_GameOverTimer == 0)
            {
                GM_SetSong(0x01FFFF09);
            }
        }
    }

    if (work->field_8CC == 2)
    {
        work->field_8CC = 3;
        s11g_hind_800D60D8(work->field_8C8, &pos, 0xB6);
    }
    else if (work->field_8CC == 3)
    {
        work->field_8CC = 4;
        s11g_hind_800D60D8(work->field_8C8, &pos, 0xB7);
    }
    else if (work->field_8CC == 4)
    {
        work->field_8CC = 5;
        s11g_hind_800D60D8(work->field_8C8, &pos, 0xB8);
    }

    if (work->field_658 >= 2)
    {
        if ((mts_get_tick_count() - work->last_time) >= 12)
        {
            work->last_time = mts_get_tick_count();
            if (work->nMissileDemoMode2 != 0xB)
            {
                s11g_hind_800D60D8(work->field_8C8, &pos, 0xBA);
            }
            else
            {
                GM_SeSet2(0, 0x7F, 0xBA);
            }
        }
    }
    else
    {
        if ((mts_get_tick_count() - work->last_time) >= 8)
        {
            work->last_time = mts_get_tick_count();
            switch (work->field_8CC)
            {
            case 0:
                s11g_hind_800D60D8(work->field_8C8, &pos, 0xB5);
                break;
            case 1:
                s11g_hind_800D60D8(work->field_8C8, &pos, 0xB5);
                if (ABS(work->field_4BC.vx) < 10000 && ABS(work->field_4BC.vz) < 10000)
                {
                    work->field_8CC = 2;
                    GM_SeSet2(0, 0x7F, 0xB3);
                }
                break;
            case 5:
                s11g_hind_800D60D8(work->field_8C8, &pos, 0xB9);
                if (delta == 0)
                {
                    work->field_8CC = 0;
                }
                break;
            }
        }
    }

    if ((mts_get_tick_count() - work->last_time2) >= 4)
    {
        work->last_time2 = mts_get_tick_count();
        if (work->field_5D4 == 1)
        {
            s11g_hind_800D60D8(work->field_8C8, &pos, 0xB1);
        }
    }

    len = 1;
    if (work->field_8D0 == len)
    {
        work->field_8D0 = 0;
        s11g_hind_800D60D8(work->field_8C8, &pos, 0xB0);
    }

    if (work->field_8D4 == len)
    {
        work->field_8D4 = 0;
        s11g_hind_800D60D8(0, &pos, 0xB4);
    }

    work->body.rots[1].vy -= work->field_4B4;
    work->body.rots[2].vx -= work->field_4B8;
}
