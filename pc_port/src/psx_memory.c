/*
 * psx_memory.c - give the game its PSX address space.
 *
 * The decomp is full of KSEG0 constants (0x801E0000 heap bottom, 0x1F800000
 * scratchpad, bit-31 pointer tests). On wasm32 the 4 GB linear memory can hold
 * those addresses directly: we push the heap break past 0x80200000 at boot so
 * malloc never hands that range out, and the game sees RAM exactly where the
 * PSX had it. PSX_ADDR() remains available for hosts that cannot do this.
 */
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include "psx_memory.h"
#include "mgs_log.h"

uint8_t *g_PsxRamBase;
uint8_t *g_PsxScratchBase;

#ifdef __EMSCRIPTEN__
#define PSX_KSEG0      0x80000000u
#define PSX_SCRATCHPAD 0x1F800000u

void PsxMemory_Init(void)
{
    uintptr_t brk = (uintptr_t)sbrk(0);
    uintptr_t want = PSX_KSEG0 + PSX_RAM_SIZE + 0x10000;

    if (brk > PSX_SCRATCHPAD)
    {
        MGS_WARN("heap break %08lx already past the scratchpad", (unsigned long)brk);
    }
    if (sbrk((intptr_t)(want - brk)) == (void *)-1)
    {
        MGS_WARN("cannot reserve PSX address space (sbrk to %08lx failed)", (unsigned long)want);
        return;
    }
    g_PsxRamBase = (uint8_t *)(uintptr_t)PSX_KSEG0;
    g_PsxScratchBase = (uint8_t *)(uintptr_t)PSX_SCRATCHPAD;
    {
        /* Point PsyCross' getScratchAddr() at the same 0x1F800000 scratchpad
         * that game code accesses directly via SCRPAD_ADDR. */
        extern char *_scratchData;
        _scratchData = (char *)g_PsxScratchBase;
    }
    memset(g_PsxRamBase, 0, PSX_RAM_SIZE);
    memset(g_PsxScratchBase, 0, 0x400);
    MGS_LOG("PSX RAM at %p, scratchpad at %p (heap break was %08lx)",
            (void *)g_PsxRamBase, (void *)g_PsxScratchBase, (unsigned long)brk);
    {
        /* The stack follows the static data. Ordering-table links are 24 bits,
         * so every static the game links primitives through must sit below
         * 16 MB; past that nothing is drawn (black screen, "[OT] bad nextPtr"
         * from PsyCross). Trim PsyCross tables in CMakeLists.txt if this fires. */
        extern uintptr_t emscripten_stack_get_end(void);
        uintptr_t data_end = emscripten_stack_get_end();
        if (data_end > 0x1000000u)
        {
            MGS_WARN("STATIC DATA ENDS AT %08lx, ABOVE 16 MB: THE SCREEN WILL STAY BLACK", (unsigned long)data_end);
        }
        else
        {
            MGS_LOG("static data ends at %08lx (%lu KB below the 16 MB limit)",
                    (unsigned long)data_end, (unsigned long)((0x1000000u - data_end) >> 10));
        }
    }
}
#else
static uint8_t s_ram[PSX_RAM_SIZE];
static uint8_t s_scratch[0x400];

void PsxMemory_Init(void)
{
    g_PsxRamBase = s_ram;
    g_PsxScratchBase = s_scratch;
    MGS_WARN("host cannot map KSEG0: hardcoded PSX addresses need PSX_ADDR()");
}
#endif
