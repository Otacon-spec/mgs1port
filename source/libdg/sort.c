#include "libdg.h"
#if defined(MGS_PC_PORT) && defined(MGS_PC_HD_MODELS)
#include "hd_models.h"
extern void PsyX_SetNextPrimSz(unsigned short s0, unsigned short s1, unsigned short s2, unsigned short s3, int arg3);
extern void PsyX_CaptureGteDepths(void *prim);
#endif

typedef struct _SCRATCHPAD_UNK {
    u_int **buf;
    u_long *ot;
    int     len;
} SCRATCHPAD_UNK;

extern unsigned int *ptr_800B1400[256];

static inline SCRATCHPAD_UNK * get_scratch(void)
{
    return (SCRATCHPAD_UNK *)0x1f800000;
}

static inline unsigned int ** get_buf(void)
{
    return *(unsigned int ***)0x1f800000;
}

static inline int DG_GetCurrentGroupID(void)
{
    return DG_CurrentGroupID;
}

void DG_SortChanl( DG_CHANL *chanl, int idx )
{
    unsigned int *list;
    unsigned int **buf;

    u_long *ot;
    u_long *ot2;
    u_long *indexed_ot;
    u_long *ot_ptr;

    int i;

    unsigned int index;
    int index2;
    unsigned int len;

    int group_id;

    int prim_size;
    int prim_count;

    void **pQueue;
    DG_PRIM *pPrim;
    char *prim;

    SCRATCHPAD_UNK *pad = get_scratch();

    pad->buf = ptr_800B1400;
    pad->ot = chanl->ot[idx] + 1;

    buf = get_buf();
    ot = pad->ot;

#if defined(MGS_PC_PORT) && defined(MGS_PC_HD_MODELS)
    int hd_world_depth = mgs_hd_has_draws();
#endif

    for (i = 256; i > 0; i--)
    {
#ifdef MGS_PC_PORT
        list = (unsigned int *)PSX_PTR24(*buf++);
#else
        list = *buf++;
#endif

        while (list != 0)
        {
            index = *list;
            ot_ptr = &ot[index >> 24];
#if defined(MGS_PC_PORT) && defined(MGS_PC_HD_MODELS)
            if (hd_world_depth)
            {
                unsigned short sz = (unsigned short)((index >> 24) << 8);
                if (sz < 256) sz = 256;
                PsyX_SetNextPrimSz(sz, sz, sz, sz, 0);
                PsyX_CaptureGteDepths(list);
            }
#endif
#ifdef MGS_PC_PORT
            *list = ((*ot_ptr) & 0xffffff) | 0x0c000000;
            *ot_ptr = ((unsigned int)list) & 0xffffff;
#else
            *list = (*ot_ptr) | 0x0c000000;
            *ot_ptr = (unsigned int)list;
#endif
            list = (unsigned int *)PSX_PTR24(index & 0xffffff);
        }
    }

    pQueue = (void **)&chanl->queue[chanl->prim_index];
    group_id = DG_GetCurrentGroupID();

    for (i = chanl->queue_size - chanl->prim_index; i > 0; i--)
    {
        pPrim = *pQueue++;

        if (pPrim->type & DG_PRIM_INVISIBLE)
        {
            continue;
        }

        if (pPrim->group_id && !(pPrim->group_id & group_id))
        {
            continue;
        }

        // TODO: clean up
        ((SCRATCHPAD_UNK *)0x1f800000)->len = pPrim->raise;

        prim_count = pPrim->prim_count;
        prim = (char *)pPrim->packs[idx];
        prim_size = (short)pPrim->psize;

        do {} while (0);
        ot2 = *(u_long **)0x1f800004;

        do {} while (0);
        len = *(unsigned int *)0x1f800008;

        while (--prim_count >= 0)
        {
            index2 = *((u_short *)prim);

            if (index2 > 0)
            {
                index2 -= len;

                if (index2 < 0)
                {
                    index2 = 0;
                }

                index2 >>= 8;

                indexed_ot = &ot2[index2];
                addPrim(indexed_ot, prim);
            }

            prim += prim_size;
        }
    }
}
