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

/* ---------------------------------------------------------------------------
 * FMV: MDEC decoder (libpress) and CD streaming (libcd St*). Not implemented.
 * game/movie.c skips its movies on PC; the other users (title attract movie,
 * ending, camera album) see a stream that never delivers a frame.
 * ------------------------------------------------------------------------ */
void DecDCTReset(int mode) { (void)mode; }
void DecDCTvlcBuild(void *table) { (void)table; }
int  DecDCTvlc2(void *bs, void *buf, void *table) { (void)bs; (void)buf; (void)table; return 0; }
void DecDCTin(void *buf, int mode) { (void)buf; (void)mode; }
void DecDCTout(void *buf, int size) { (void)buf; (void)size; }
int  DecDCToutSync(int mode) { (void)mode; return 0; }
void *DecDCToutCallback(void (*func)(void)) { (void)func; return 0; }

void StSetRing(void *ring, unsigned int size) { (void)ring; (void)size; }
void StUnSetRing(void) { }
void StSetStream(unsigned int mode, unsigned int start, unsigned int end, void (*f1)(void), void (*f2)(void))
{
    (void)mode; (void)start; (void)end; (void)f1; (void)f2;
}
unsigned int StGetNext(void **addr, void **header) { (void)addr; (void)header; return 1; /* no frame ready */ }
unsigned int StFreeRing(void *base) { (void)base; return 0; }

int CdRead2(int mode) { (void)mode; return 1; }
int CdReady(int mode, unsigned char *result) { (void)mode; (void)result; return 0; /* CdlNoIntr */ }

/* PocketStation (libmcx): none attached. */
void McxStartCom(void) { }
void McxStopCom(void) { }
int  McxSync(int mode, int *cmd, int *result) { (void)mode; if (cmd) *cmd = 0; if (result) *result = 0; return 1; }
int  McxCardType(int port) { (void)port; return 0; }
int  McxGetSerial(int port, int *serial) { (void)port; if (serial) *serial = 0; return 0; }
int  McxShowTrans(int port, int dir, int timeout) { (void)port; (void)dir; (void)timeout; return 0; }
int  McxHideTrans(int port) { (void)port; return 0; }
