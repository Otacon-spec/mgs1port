#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern int     s19b_jlamp2_800D50F4(char *work);
extern SVECTOR s19a_dword_800C38EC;
extern SVECTOR s19a_dword_800C38E4;
extern void    s19a_800DC0D4(MATRIX *mat);
extern void   *NewBullet(MATRIX *pMtx, int a2, int a3, int noiseLen);

int s19a_800DA840(char *work)
{
    if (s19b_jlamp2_800D50F4(work))
    {
        (*(TARGET **)(work + 0x910))->class = 1;
        *(int *)(work + 0x944) = 4;
        *(int *)(work + 0x908) += GV_RandS(0x200);
        return 1;
    }
    return 0;
}

void s19a_800DA8A0(char *work)
{
    MATRIX  mat;
    SVECTOR pos;
    SVECTOR vec;

    RotMatrix(&s19a_dword_800C38EC, &mat);
    MulMatrix0((MATRIX *)(work + 0x8E4), &mat, &mat);
    DG_SetPos((MATRIX *)(work + 0x8E4));
    RotTrans(&s19a_dword_800C38E4, mat.t, &vec);
    NewBullet(&mat, 1, 1, 0);
    pos.vx = mat.t[0];
    pos.vy = mat.t[1];
    pos.vz = mat.t[2];
    GM_SeSet(&pos, 0x2E);
    s19a_800DC0D4(&mat);
}
