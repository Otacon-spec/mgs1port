/* present.c - frame presentation for the PC port. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgs_pc.h"

extern int  DrawSync(int mode);
extern void PsyX_EndScene(void);
extern int  g_GPUDisabledState;
extern DISPENV activeDispEnv;
extern DRAWENV activeDrawEnv;

int g_mgs_presented;

void mgs_pc_present(void)
{
    g_mgs_presented++;
    DrawSync(0);
#ifdef MGS_PC_TEST_RED
    { RECT r = { 0, 0, 1024, 512 }; ClearImage(&r, 255, 0, 0); DrawSync(0); }
#endif
    PsyX_EndScene();
}

#ifdef MGS_PC_DEBUG
/* Debug: count packets reachable from an OT head, by GPU command byte. */
void mgs_pc_note_ot(void *head)
{
    static int calls, dumped;
    unsigned int *p = head;
    int n = 0, words = 0, cmds[256] = {0}, i;
    if ((++calls % 30) != 0) return;
    while (p && n < 100000)
    {
        unsigned int tag = *p, len = tag >> 24;
        if (len) {
            unsigned char code = ((unsigned char *)p)[7];
            cmds[code]++; words += len;
            if (!dumped && (code == 0x2c || code == 0x2e || code == 0x3c || code == 0x3e)) {
                POLY_FT4 *ft = (POLY_FT4 *)p;
                printf("PRIM code=%02x len=%u rgb=(%u,%u,%u) xy=(%d,%d %d,%d %d,%d %d,%d) uv=(%u,%u %u,%u) tpage=%04x clut=%04x\n",
                    code, len, ft->r0, ft->g0, ft->b0,
                    ft->x0, ft->y0, ft->x1, ft->y1, ft->x2, ft->y2, ft->x3, ft->y3,
                    ft->u0, ft->v0, ft->u3, ft->v3, ft->tpage, ft->clut);
                printf("ENV gpuDis=%d disp=(%d,%d %dx%d) drawClip=(%d,%d %dx%d) ofs=(%d,%d) isbg=%d\n",
                    g_GPUDisabledState,
                    activeDispEnv.disp.x, activeDispEnv.disp.y, activeDispEnv.disp.w, activeDispEnv.disp.h,
                    activeDrawEnv.clip.x, activeDrawEnv.clip.y, activeDrawEnv.clip.w, activeDrawEnv.clip.h,
                    activeDrawEnv.ofs[0], activeDrawEnv.ofs[1], activeDrawEnv.isbg);
                dumped = 1;
            }
        }
        n++;
        if ((tag & 0xffffff) == 0xffffff) break;
        p = (unsigned int *)mgs_psx_ptr24(tag & 0xffffff);
    }
    printf("OT %p: %d nodes, %d words;", head, n, words);
    for (i = 0; i < 256; i++) if (cmds[i]) printf(" %02x:%d", i, cmds[i]);
    printf("\n");
}
#endif
