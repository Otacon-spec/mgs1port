#include "common.h"
#include "libgv/libgv.h"

extern void s19a_800DB53C(void *work);
extern void s19b_jeep_mrl_800D4098(void *work);
extern int  s19a_800DB668(void *work, int name, void *a2);
extern const char s19a_aMeryl_800E0380[];

void *s19b_jeep_mrl_800D40D4(int a0, int a1, void *a2)
{
    char *work;

    work = (char *)GV_NewActor(6, 0x820);
    if (work != NULL)
    {
        GV_SetNamedActor((GV_ACT *)work, (GV_ACTFUNC)s19a_800DB53C, (GV_ACTFUNC)s19b_jeep_mrl_800D4098, "pkjp_mrl.c");
        *(int *)(work + 0x20) = a0;
        *(int *)(work + 0x24) = a1;
        if (s19a_800DB668(work, GV_StrCode(s19a_aMeryl_800E0380), a2) < 0)
        {
            GV_DestroyActor((GV_ACT *)work);
            return NULL;
        }
    }
    return (void *)work;
}
