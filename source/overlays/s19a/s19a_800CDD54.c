/* s19a_800CDD54.c  —  zako reaction to a powered target hit
 *
 * TARGET: class 0, side 2, map 4, damaged 6, center 8, size 0x10,
 *         body 0x20, p_mode 0x24, vital 0x26, damage 0x28, faint 0x2A,
 *         force 0x2C, offset 0x34, flag 0x3C, a_mode 0x3E.
 * Work:   action 0x8EC, action2 0x8F0, time 0x8F4, act.field_14 0x8DC,
 *         control.turn.vz 0x70 / .vx 0x6C, body 0x9C, target 0x900.
 *
 * 0x800CFF34 and 0x800D0048 are act entries defined in s19a_800CFE30.c.
 */

#include "game/game.h"

extern SVECTOR DG_ZeroVector;
extern int     s14e_800C6ADC(SVECTOR *vec);
extern void    s14e_800C8748(char *work, int time);
extern void    s14e_800C86D4(char *work, int time);
extern void    s19a_800CFF34(void);
extern void    s19a_800D0048(void);

static inline void SetModeZ14(char *work, void *action)
{
    *(void **)(work + 0x8EC) = action;
    *(int *)(work + 0x8F4) = 0;
    *(short *)(work + 0x70) = 0;
    *(short *)(work + 0x6C) = 0;
    GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
}

int s19a_800CDD54(char *work)
{
    short   a_mode;
    TARGET *target;

    target = *(TARGET **)(work + 0x900);
    if (!(target->damaged & TARGET_POWER))
    {
        return 0;
    }

    /* retail reads the field unsigned: lhu + sll 16 + sra 16 */
    a_mode = *(u_short *)((char *)target + 0x3E) - 1;

    switch (a_mode)
    {
    case 2:
        target->force = DG_ZeroVector;
        if (target->faint <= 0)
        {
            *(int *)(work + 0x8DC) = 1;
            SetModeZ14(work, (void *)s19a_800D0048);
        }
        else
        {
            SetModeZ14(work, (void *)s19a_800CFF34);
        }
        break;
    case 3:
        *(int *)(work + 0x8DC) = 0;
        SetModeZ14(work, (void *)s19a_800D0048);
        break;
    case 0:
        target->force = DG_ZeroVector;
        if (target->vital <= 0)
        {
            *(int *)(work + 0x8DC) = 1;
            SetModeZ14(work, (void *)s19a_800D0048);
        }
        else
        {
            SetModeZ14(work, (void *)s19a_800CFF34);
        }
        break;
    case 1:
        if (s14e_800C6ADC(&target->force) < 100)
        {
            *(int *)(work + 0x8DC) = 3;
        }
        else
        {
            *(int *)(work + 0x8DC) = 2;
        }
        SetModeZ14(work, (void *)s19a_800D0048);
        break;
    case 4:
        *(int *)(work + 0x8DC) = 3;
        SetModeZ14(work, (void *)s19a_800D0048);
        break;
    case 7:
        SetModeZ14(work, (void *)s14e_800C86D4);
        break;
    case 8:
        SetModeZ14(work, (void *)s14e_800C8748);
        break;
    }

    target->damage = 0;
    target->damaged = 0;
    return 1;
}
