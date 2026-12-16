/*
 * pc_prelude.h - force-included before every game translation unit.
 * Keeps PC-only glue out of the decomp sources (sh1pc layout).
 */
#ifndef MGS_PC_PRELUDE_H
#define MGS_PC_PRELUDE_H

#include <stdint.h>
#include "psx_memory.h"
#include "mgs_log.h"

/* MGS' mts library declares printf/fprintf with PSX signatures
 * (fprintf takes an int stream). Route them to PC implementations. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#define printf  mgs_printf
#define fprintf mgs_fprintf
int mgs_printf(const char *fmt, ...);
int mgs_fprintf(int stream, const char *fmt, ...);


#include "mgs_pc.h"

/* BIOS services the game calls directly: route to the cooperative backend.
 * (Renaming in game TUs only, so PsyCross keeps its own symbols.) */
#define OpenTh                  mgs_OpenTh
#define CloseTh                 mgs_CloseTh
#define ChangeTh                mgs_ChangeTh
#define EnterCriticalSection    mgs_EnterCriticalSection
#define ExitCriticalSection     mgs_ExitCriticalSection
#define SwEnterCriticalSection  mgs_SwEnterCriticalSection
#define SwExitCriticalSection   mgs_SwExitCriticalSection
#define VSync                   mgs_VSync
#define VSyncCallback           mgs_VSyncCallback
#define ResetCallback           mgs_ResetCallback

/* SPU interrupt: PsyCross has none, and the sound driver's whole tick hangs
 * off it (pc_port/src/mts_pc.c). */
#define SpuSetIRQ               mgs_SpuSetIRQ
#define SpuSetIRQAddr           mgs_SpuSetIRQAddr
#define SpuSetIRQCallback       mgs_SpuSetIRQCallback

/* The PSX main() becomes a function called by pc_port/src/main_pc.c */
#define main                    mgs_game_main

/* libc names the PSX game redefines with its own semantics */
#define random                  mgs_random

/* SDK entry points that libfs/select.c overrides with its own stubs */
#define PCinit                  mgs_PCinit
#define PCopen                  mgs_PCopen
#define PCread                  mgs_PCread
#define PCclose                 mgs_PCclose
#define CdReadCallback          mgs_CdReadCallback

/* CD drive: emulated at the libcd level in src/cd_pc.c */
#define CdInit                  mgs_CdInit
#define CdReset                 mgs_CdReset
#define CdFlush                 mgs_CdFlush
#define CdReadyCallback         mgs_CdReadyCallback
#define CdSyncCallback          mgs_CdSyncCallback
#define CdControl               mgs_CdControl
#define CdControlB              mgs_CdControlB
#define CdGetSector             mgs_CdGetSector

/* GCC-style register variables / empty asm barriers used to pin PSX codegen */
#define asm(...)

/* PC GTE replacements for the asm macros defined locally in .c files */
#include <libgte.h>
#include <libgpu.h>
#include "gte_mgs_local.h"
#include "libgte_extra.h"
#include <libcd.h>

#endif
