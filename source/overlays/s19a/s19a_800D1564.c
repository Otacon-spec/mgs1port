#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libdg/libdg.h"
#include "game/game.h"

extern void   *NewBlood(MATRIX *mat, int count);

void s14e_800CA538(char *work);
void s14e_800CA5D0(char *work);
void s14e_800CA718(char *work);
void s14e_800CA754(char *work);

/* put.c-style data of the zako19 put helpers (0x800D1564..0x800D1C24) */
SVECTOR s19a_dword_800C3638 = {0, 0, 100};      /* blood pos */
SVECTOR s19a_dword_800C3640 = {-1024, 0, 0};    /* blood rot */
SVECTOR s19a_dword_800C3648 = {0, 0, 100};      /* fog pos */
SVECTOR s19a_dword_800C3650 = {-1024, 0, 0};    /* fog rot */

const char *s19a_dword_800C3658[] = {
    "RATION",
    "SOCOM/BULLET * 12",
    "FA-MAS/BULLET * 25",
};

void *s19a_dword_800C3664[] = {
    s14e_800CA538,
    s14e_800CA5D0,
    s14e_800CA718,
    s14e_800CA754,
};

SVECTOR s19a_dword_800C3674 = {5, -500, 80};    /* bullet pos */

void s14e_800CA2E4(char *work, int idx, int count)
{
    MATRIX mat;

    DG_SetPos(&((OBJECT *)(work + 0x9C))->objs->objs[idx].world);
    DG_MovePos(&s19a_dword_800C3638);
    DG_RotatePos(&s19a_dword_800C3640);
    ReadRotMatrix(&mat);
    NewBlood(&mat, count);
}
