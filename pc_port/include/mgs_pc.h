/* mgs_pc.h - PC port runtime interfaces shared by pc_port/src and the prelude. */
#ifndef MGS_PC_H
#define MGS_PC_H

/* BIOS thread / interrupt replacements (src/mts_pc.c) */
int  mgs_OpenTh(int (*func)(), unsigned int sp, unsigned int gp);
int  mgs_CloseTh(int tid);
int  mgs_ChangeTh(int tid);
int  mgs_EnterCriticalSection();
void mgs_ExitCriticalSection();
void mgs_SwEnterCriticalSection();
void mgs_SwExitCriticalSection();
int  mgs_VSync(int mode);
int  mgs_VSyncCallback(void (*f)(void));
int  mgs_ResetCallback(void);

void mts_pc_pump_vsync(void);
void mts_pc_idle(void);
void mts_pc_after_interrupt(void);
int  mts_pc_current_thread(void);
int  mts_pc_vblank_count(void);

/* src/present.c: finish the frame just submitted with DrawOTag and show it */
void mgs_pc_present(void);
struct _GV_ACT;
void mgs_pc_kogaku_register(struct _GV_ACT *act);
void mgs_pc_kogaku_unregister(struct _GV_ACT *act);
void mgs_pc_kogaku_clear_all(void);
void mgs_pc_kogaku_pre_draw(int which);
int  mgs_pc_in_pre_draw(void);
int  mgs_pc_pre_draw_which(void);

/* src/overlay_pc.c: stage overlays linked into the executable */
void  mgs_pc_overlay_select(int strcode_id);
void  mgs_pc_overlay_reset(void);
void *mgs_pc_overlay_charas(void);

/* gen/chara_fixups.c: native constructors for the chara table entries that
   the stage sources still give as raw PSX addresses */
typedef struct
{
    int          id;
    unsigned int psx_addr;
    void        *func;
} MgsCharaFixup;

typedef struct
{
    const char          *name;
    const MgsCharaFixup *fixups;
} MgsCharaFixupSet;

extern const MgsCharaFixupSet mgs_chara_fixups[];

/* gen/data_fixups.c: overlay data words that hold a PSX address, and the
   native address that belongs there (tools/gen_data_fixups.py). */
typedef struct
{
    void *word;
    void *value;
} MgsDataFixup;

extern const MgsDataFixup mgs_data_fixups[];
void mgs_pc_apply_data_fixups(void);

/* src/cd_pc.c */
int  mgs_cd_open(const char *path);
void mgs_cd_open_other(const char *path);
void mgs_cd_on_vblank(void);

/* src/psx_memory.c */
void PsxMemory_Init(void);

#endif
