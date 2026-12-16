#include "common.h"
#include "linkvar.h"
#include "game/game.h"
#include "../kojo/hind.h"
#include "okajima/bullet.h"

int s11g_blastoff_800DBF88(HindWork *work)
{
    MATRIX  mtx;
    VECTOR  tgt;
    int     pad;
    VECTOR  cur;
    SVECTOR vec;
    SVECTOR diff;
    SVECTOR angle;
    SVECTOR aim;
    int     s2;
    int     len;
    int     lim;
    int     avy;
    int     avx;
    int     mode;
    int     ammo;

    DG_SetPos(&work->body.objs->objs[0].world);
    vec.vx = work->body.objs->objs[3].model->pos.vx;
    vec.vy = work->body.objs->objs[3].model->pos.vy;
    vec.vz = work->body.objs->objs[3].model->pos.vz;
    DG_MovePos(&vec);
    ReadRotMatrix(&mtx);
    memset(&vec, 0, 8);
    DG_PutVector(&vec, &vec, 1);
    diff.vx = (vec.vx - work->field_62C.vx) >> 2;
    diff.vy = (vec.vy - work->field_62C.vy) >> 2;
    diff.vz = (vec.vz - work->field_62C.vz) >> 2;
    tgt.vy = ratan2(diff.vx, diff.vz);
    SquareRoot0(diff.vx * diff.vx + diff.vy * diff.vy + diff.vz * diff.vz);

    diff.vx = 0;
    diff.vy = 0;
    diff.vz = work->body.objs->objs[4].model->max.vz - work->body.objs->objs[4].model->min.vz;
    DG_MovePos(&diff);
    memset(&diff, 0, 8);
    DG_PutVector(&diff, &diff, 1);
    diff.vx = vec.vx - diff.vx;
    diff.vy = vec.vy - diff.vy;
    diff.vz = vec.vz - diff.vz;
    cur.vy = ratan2(diff.vx, diff.vz);

    angle.vx = 0;
    angle.vz = 0;
    angle.vy = tgt.vy - cur.vy;
    if (angle.vy < -0x800) angle.vy += 0x1000;
    if (angle.vy >= 0x801) angle.vy -= 0x1000;

    DG_SetPos(&mtx);
    DG_RotatePos(&angle);

    vec.vx = work->body.objs->objs[4].model->pos.vx;
    vec.vy = work->body.objs->objs[4].model->pos.vy;
    vec.vz = work->body.objs->objs[4].model->pos.vz;
    DG_MovePos(&vec);
    memset(&vec, 0, 8);
    DG_PutVector(&vec, &vec, 1);
    diff.vx = (vec.vx - work->field_62C.vx) >> 2;
    diff.vy = (vec.vy - work->field_62C.vy) >> 2;
    diff.vz = (vec.vz - work->field_62C.vz) >> 2;
    tgt.vx = ratan2(diff.vy, SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz));

    diff.vx = 0;
    diff.vy = 0;
    diff.vz = work->body.objs->objs[4].model->max.vz - work->body.objs->objs[4].model->min.vz;
    DG_MovePos(&diff);
    memset(&diff, 0, 8);
    DG_PutVector(&diff, &diff, 1);
    diff.vx = vec.vx - diff.vx;
    diff.vy = vec.vy - diff.vy;
    diff.vz = vec.vz - diff.vz;
    cur.vx = ratan2(diff.vy, SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz));

    angle.vx = tgt.vx - cur.vx;

    avx = angle.vx;
    if (abs(avx) > work->field_44C + work->field_454)
    {
        s2 = 0;
        angle.vx = 0;
        angle.vy = 0;
    }
    else if (abs(avy = angle.vy) > work->field_450 + work->field_458)
    {
        s2 = 0;
        angle.vx = 0;
        angle.vy = 0;
    }
    else
    {
        lim = work->field_44C;
        s2 = 1;
        angle.vx = MIN(avx, lim);
        angle.vx = MAX(angle.vx, -work->field_44C);
        angle.vy = MIN(avy, work->field_450);
        angle.vy = MAX(angle.vy, -work->field_450);
    }
    len = SquareRoot0(mtx.m[0][0] * mtx.m[0][0] + mtx.m[1][0] * mtx.m[1][0] + mtx.m[2][0] * mtx.m[2][0]);
    if (len == 0) return 1;
    tgt.vz = tgt.vy = tgt.vx = 0x1000000 / len;
    ScaleMatrix(&mtx, &tgt);

    work->body.rots[3].vy = GV_NearExp2P(work->body.rots[3].vy, angle.vy);
    work->body.rots[4].vx = GV_NearExp2P(work->body.rots[4].vx, angle.vx);

    DG_SetPos(&mtx);
    vec.vx = 0;
    vec.vy = work->body.rots[3].vy;
    vec.vz = 0;
    DG_RotatePos(&vec);

    vec.vx = work->body.objs->objs[4].model->pos.vx;
    vec.vy = work->body.objs->objs[4].model->pos.vy;
    vec.vz = work->body.objs->objs[4].model->pos.vz;
    DG_MovePos(&vec);

    vec.vx = work->body.rots[4].vx;
    vec.vy = 0;
    vec.vz = 0;
    DG_RotatePos(&vec);

    vec.vx = 0;
    vec.vy = 0;
    vec.vz = work->body.objs->objs[4].model->max.vz - work->body.objs->objs[4].model->min.vz;
    DG_MovePos(&vec);
    ReadRotMatrix(&mtx);

    if (work->field_930 != 0) return s2;
    mode = work->field_4AC;
    if ((unsigned)(mode - 2) >= 2) return s2;
    ammo = work->field_5D4;
    if (ammo == 1 && !(GV_Time % work->field_448))
    {

        if (mode == 2)
        {
            if (--work->field_954 < 0)
            {
                work->field_954 = GV_RandU(8) + 4;
                work->field_958 = ammo - work->field_958;
            }
            if (work->field_958 != 0) return 1;
        }

        work->field_504 = work->field_448;

        aim.vx = GM_PlayerPosition.vx + (work->field_63C.vx - GM_PlayerPosition.vx) / 4;
        aim.vy = GM_PlayerPosition.vy + (work->field_63C.vy - GM_PlayerPosition.vy) / 4;
        aim.vz = GM_PlayerPosition.vz + (work->field_63C.vz - GM_PlayerPosition.vz) / 4;

        switch ((short)((unsigned short)GM_DifficultyFlag + 1))
        {
        default:
        case 0:
        case 1:
            lim = 0x5A;
            break;
        case 2:
        case 3:
            lim = 0x87;
            break;
        case 4:
            lim = 0xB4;
            break;
        }

        NewBulletEx(0x220, &mtx, 2, 1, 0, work->field_45C, lim, work->field_464, work->field_468);
        goto ret;
    }
    return 2;
ret:
    return s2;
}
