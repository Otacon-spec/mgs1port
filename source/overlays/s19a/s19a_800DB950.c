#include "common.h"
#include "game/game.h"

extern void s19a_800DBA54(char *work, int flag);
extern void s19a_800DBC28(char *work, int flag);
extern void s19b_jeep_sne_800D424C(char *work, int flag);
extern void s19b_jeep_sne_800D4414(char *work, int flag);
extern void s19b_jeep_sne_800D4574(char *work, int flag);
extern void s19b_jeep_sne_800D46D4(char *work, int flag);

int s19a_800DB950(char *work)
{
    int flag;

    flag = *(int *)(work + 0x800);

    if (flag & 0x2)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D46D4;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x1)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D424C;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x20)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D4414;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x200)
    {
        *(void **)(work + 0x7EC) = (void *)s19b_jeep_sne_800D4574;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x1000)
    {
        *(void **)(work + 0x7EC) = (void *)s19a_800DBA54;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    if (flag & 0x2000)
    {
        *(void **)(work + 0x7EC) = (void *)s19a_800DBC28;
        *(int *)(work + 0x7F4) = 0;
        *(short *)(work + 0x78) = 0;
        *(short *)(work + 0x74) = 0;
        return 1;
    }

    return 0;
}
