#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern SVECTOR s19a_dword_800C3674;

extern void  AN_BulletSmoke(MATRIX *mtx, int arg);
extern void *AN_FamasFlash(MATRIX *mtx);
extern void *NewBulletEx(int flag, MATRIX *world, int side, int color, int type,
                         int size, int damage, int length, int speed);
extern int   s14e_800CA8D8(char *work, void *func);

void s14e_800CA754(char *work)
{
    SVECTOR  rot;
    MATRIX   bullet_pos;
    MATRIX  *world;
    int      flag;

    rot = DG_ZeroVector;
    rot.vz = GV_RandU(128);

    world = &((OBJECT *)(work + 0x9C))->objs->objs[4].world;
    DG_SetPos(world);
    DG_MovePos(&s19a_dword_800C3674);
    DG_RotatePos(&rot);

    rot.vx = GV_RandS(16) + 1024;
    rot.vz = 0;
    DG_RotatePos(&rot);

    ReadRotMatrix(&bullet_pos);

    if (GV_Time & 3)
    {
        flag = 0x100;
        NewBulletEx(flag, &bullet_pos, 2, 1, 0, 10,
                    *(short *)(work + 0xB82), 10000, 750);
    }
    else
    {
        flag = 0x100 | 0x1000;
        NewBulletEx(flag, &bullet_pos, 2, 1, 0, 10,
                    *(short *)(work + 0xB82), 10000, 750);
    }

    GM_SeSetMode((SVECTOR *)(work + 0x20), 45, 1);
    AN_BulletSmoke(world, 0);
    AN_FamasFlash(&bullet_pos);

    s14e_800CA8D8(work, s14e_800CA754);
}
