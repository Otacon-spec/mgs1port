/* mts_glue.c - pieces of the cooperative mts backend that need mts internals. */
#define __IN_MTS_NEW__
#include <sys/types.h>
#include "mgs_log.h"
#include "mgs_pc.h"
#include "mts/mts_new.h"

extern MTS_TASK mts_tasks_800C0C30[];
extern int      mts_active_task_800C0DB0;

/* After the vsync handler ran, resume the task it made active (on PSX the
 * exception return would land there). */
void mts_pc_after_interrupt(void)
{
    int active = mts_active_task_800C0DB0;
    int tid;

    if (active < 0 || active >= MTS_NR_TASK)
    {
        return;
    }
    tid = mts_tasks_800C0C30[active].tid;
    if (tid != mts_pc_current_thread())
    {
        mgs_ChangeTh(tid);
    }
}

extern void PsyX_UpdateInput(void);
extern unsigned char padbuf_800C1480[2][34];

extern void mgs_pc_saves_flush(void);

void mgs_pc_on_vblank(void)
{
    static int ticks;

    PsyX_UpdateInput();
    if (++ticks % 300 == 0)
    {
        mgs_pc_saves_flush(); /* push the memory card images to IndexedDB */
    }
    /* Keep Port 1 reported as a connected digital pad even when no key is held,
     * otherwise mts_pad reports the controller unplugged on every key release. */
    if (padbuf_800C1480[0][0] != 0)
    {
        padbuf_800C1480[0][0] = 0x00;
        padbuf_800C1480[0][1] = 0x41;
        padbuf_800C1480[0][2] = 0xFF;
        padbuf_800C1480[0][3] = 0xFF;
    }
#ifdef MGS_PC_DEBUG
    {
        static unsigned short prev_btn = 0xFFFF;
        unsigned short cur = (unsigned short)((padbuf_800C1480[0][2] << 8) | padbuf_800C1480[0][3]);
        if (cur != prev_btn)
        {
            MGS_LOG("PAD0 buttons=%04x (pressed=%04x)", cur, (unsigned short)(~cur));
            prev_btn = cur;
        }
    }
#endif
    mgs_cd_on_vblank();
}

#include "linkvar.h"

/* For the debug stage warp in present.c. */
void mgs_pc_set_stage_flags(int code)
{
    GM_PreviousStageFlag = GM_CurrentStageFlag;
    GM_CurrentStageFlag = code;
}
