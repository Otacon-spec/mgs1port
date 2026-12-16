/*
 * s19a_borrowed.c - functions the s19a/s19ar overlays take from other stages.
 *
 * The PSX link of s19a pulls five small functions out of s08b, s14e and s19b
 * as separate objects. The PC build links whole overlays, each with its
 * symbols renamed to <overlay>__<name>, so s19a's references stay unresolved.
 * None of the five touches overlay globals, so they forward to the copy in the
 * overlay that owns the source (or, for the one with no C source in the tree,
 * reimplement its one line).
 */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

/* Unprototyped on purpose: only the address is taken. */
extern void s14e__s14e_800C5DAC();
extern void s14e__s14e_800C6ADC();
extern void s14e__s14e_800CA8D8();
extern void s19b__s19b_jeep_mrl_800D4098();

void s14e_800C5DAC(void *work)
{
    ((void (*)(void *))(void *)s14e__s14e_800C5DAC)(work);
}

int s14e_800C6ADC(SVECTOR *vec)
{
    return ((int (*)(SVECTOR *))(void *)s14e__s14e_800C6ADC)(vec);
}

int s14e_800CA8D8(void *work, void *func)
{
    return ((int (*)(void *, void *))(void *)s14e__s14e_800CA8D8)(work, func);
}

void s19b_jeep_mrl_800D4098(void *work)
{
    ((void (*)(void *))(void *)s19b__s19b_jeep_mrl_800D4098)(work);
}

/* Die function of the s19a countdown strip ("timer.c"): same as tenmetu.c's
   Die, it frees the prim stored right after the actor header. */
void s08b_tenmetu_800D5D40(void *work)
{
    GM_FreePrim(*(DG_PRIM **)((char *)work + sizeof(GV_ACT)));
}
