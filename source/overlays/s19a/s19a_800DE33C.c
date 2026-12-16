#include "common.h"
#include "libgv/libgv.h"

extern void s17a_800D2500(void *work);
extern void s17a_800D25DC(void *work);
extern int  s17a_800D2618(void *work, void *a1, int a2, int a3);

/* also used by the drumsmke.c constructor in s19a_800DE3E0.c */
const char s19a_aDrumsmke_800E0410[] = "drumsmke.c";

void *s08b_bunsin2_800D594C(void *a0, int a1, int a2)
{
    GV_ACT *work;

    work = GV_NewActor(5, 0x1AC);
    if (work != NULL)
    {
        GV_SetNamedActor(work, (GV_ACTFUNC)s17a_800D2500, (GV_ACTFUNC)s17a_800D25DC, s19a_aDrumsmke_800E0410);
        if (s17a_800D2618(work, a0, a1, a2) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}
