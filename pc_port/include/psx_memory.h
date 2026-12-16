/* psx_memory.h - PSX address space for the PC port (see src/psx_memory.c). */
#ifndef MGS_PSX_MEMORY_H
#define MGS_PSX_MEMORY_H
#include <stdint.h>

#define PSX_RAM_SIZE (2 * 1024 * 1024)

extern uint8_t *g_PsxRamBase;
extern uint8_t *g_PsxScratchBase;

/* Translate a KSEG0/KUSEG RAM address. Identity on wasm32. */
#define PSX_ADDR(addr) ((void *)(g_PsxRamBase + ((uintptr_t)(addr) & 0x1FFFFF)))

void PsxMemory_Init(void);
#endif
