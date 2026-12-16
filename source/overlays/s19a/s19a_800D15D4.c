#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern SVECTOR s19a_dword_800C3648;
extern SVECTOR s19a_dword_800C3650;
extern void    AN_Fog(SVECTOR *pos);

void s14e_800CA354(char *work)
{
    MATRIX  mat;
    SVECTOR pos;

    DG_SetPos(&((OBJECT *)(work + 0x9C))->objs->objs[1].world);
    DG_MovePos(&s19a_dword_800C3648);
    DG_RotatePos(&s19a_dword_800C3650);
    ReadRotMatrix(&mat);
    pos.vx = mat.t[0];
    pos.vy = mat.t[1];
    pos.vz = mat.t[2];
    AN_Fog(&pos);
}
