/* pc_stubs.c - symbols the PSX link provided that have no PC equivalent yet. */
#include <stdint.h>

/* Linker-defined end of .bss on PSX (mts prints it at boot). */
unsigned char _bss_orgend[4];

/* PsyCross hook: sh1pc's fast-forward toggle (unused by MGS). */
int g_PcFastForward = 0;

/* libcd entry points PsyCross does not implement. MGS calls them while
 * recovering from read errors, which cannot happen on an image. */
void CdFlush(void) { }
int  CdReset(int mode) { (void)mode; return 1; }

/* asm/safechk.s: the retail anti-modchip / disc check. An image is a valid disc. */
int SafetyCheck(int minute, int second, int sector)
{
    (void)minute; (void)second; (void)sector;
    return 0;
}

/* Undocumented PsyQ libgpu helper (used by wt_view.c). */
void SetPriority(void *p, int pbc, int pbw)
{
    (void)pbc; (void)pbw;
    if (p) *(unsigned int *)p = 0; /* zero-length tag: skipped by DrawOTag */
}

/* libcd: nothing polls the drive this way on an image. */
int CdReady(int mode, unsigned char *result) { (void)mode; (void)result; return 0; /* CdlNoIntr */ }

/* PocketStation (libmcx): none attached. */
void McxStartCom(void) { }
void McxStopCom(void) { }
int  McxSync(int mode, int *cmd, int *result) { (void)mode; if (cmd) *cmd = 0; if (result) *result = 0; return 1; }
int  McxCardType(int port) { (void)port; return 0; }
int  McxGetSerial(int port, int *serial) { (void)port; if (serial) *serial = 0; return 0; }
int  McxShowTrans(int port, int dir, int timeout) { (void)port; (void)dir; (void)timeout; return 0; }
int  McxHideTrans(int port) { (void)port; return 0; }
