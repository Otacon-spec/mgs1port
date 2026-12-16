/* s19a_800CE54C.c  —  zako14 pad-command -> action selection
 *
 * Reads pad.press (0xB38) and installs an act function:
 *   family A uses SetMode2 semantics  (action2 0x8F0 / time2 0x8F8, return 0)
 *   family B uses SetMode  semantics  (action 0x8EC / time 0x8F4,  return 1)
 * plus control.turn.vz 0x70 / .vx 0x6C and GM_ConfigMotionAdjust.
 *
 * Each arm is written out in full (like source/animal/zako11a/action.c
 * s11a_800CABF0): cc1psx cross-jumps the identical arm tails, reproducing
 * the single shared tail block placed after the last arm.
 */

#include "game/game.h"

extern void s11a_800CD198(void);
extern void s11a_800CD264(void);
extern void s11a_800CD330(void);
extern void s11a_800CD3C8(void);
extern void s11a_800CD460(void);
extern void s11a_800CD514(void);
extern void s11a_800CD5DC(void);
extern void s11a_800CD680(void);
extern void s11a_800CD748(void);
extern void s11a_800CD960(void);
extern void s11a_800CDAA8(void);
extern void s14e_800C77F8(void);
extern void s10a_800CAA88(void);
extern void s19a_800CED08(void);
extern void s10a_800CAB78(void);

static inline void SetModeZ14(char *work, void *action)
{
    *(void **)(work + 0x8EC) = action;
    *(int *)(work + 0x8F4) = 0;
    *(short *)(work + 0x70) = 0;
    *(short *)(work + 0x6C) = 0;
    GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
}

static inline void SetMode2Z14(char *work, void *action)
{
    if (*(void **)(work + 0x8F0) == NULL)
    {
        *(void **)(work + 0x8F0) = action;
        *(int *)(work + 0x8F8) = 0;
    }

    *(short *)(work + 0x70) = 0;
    *(short *)(work + 0x6C) = 0;
    GM_ConfigMotionAdjust((OBJECT *)(work + 0x9C), NULL);
}

int s14e_800C7194(char *work)
{
    int press;

    press = *(int *)(work + 0xB38);

    if (press & 0x1)
    {
        SetMode2Z14(work, (void *)s11a_800CD198);
        return 0;
    }

    if (press & 0x2)
    {
        SetMode2Z14(work, (void *)s11a_800CD264);
        return 0;
    }

    if (press & 0x4)
    {
        SetMode2Z14(work, (void *)s11a_800CD330);
        return 0;
    }

    if (press & 0x2000)
    {
        SetMode2Z14(work, (void *)s11a_800CD3C8);
        return 0;
    }

    if (press & 0x40)
    {
        SetMode2Z14(work, (void *)s11a_800CD460);
        return 0;
    }

    if (press & 0x80)
    {
        SetMode2Z14(work, (void *)s11a_800CD514);
        return 0;
    }

    if (press & 0x400)
    {
        SetMode2Z14(work, (void *)s11a_800CD5DC);
        return 0;
    }

    if (press & 0x800)
    {
        SetMode2Z14(work, (void *)s11a_800CD680);
        return 0;
    }

    if (press & 0x200)
    {
        SetMode2Z14(work, (void *)s11a_800CD748);
        return 0;
    }

    if (press & 0x800000)
    {
        SetMode2Z14(work, (void *)s11a_800CD960);
        return 0;
    }

    if (press & 0x1000000)
    {
        SetMode2Z14(work, (void *)s11a_800CDAA8);
        return 0;
    }

    if (press & 0x100)
    {
        SetModeZ14(work, (void *)s14e_800C77F8);
        return 1;
    }

    if (press & 0x20)
    {
        SetModeZ14(work, (void *)s10a_800CAA88);
        return 1;
    }

    if (press & 0x400000)
    {
        SetModeZ14(work, (void *)s19a_800CED08);
        return 1;
    }

    if (press & 0x30000)
    {
        SetModeZ14(work, (void *)s10a_800CAB78);
        *(short *)(work + 0x734) = 0;
        return 1;
    }

    return 0;
}
