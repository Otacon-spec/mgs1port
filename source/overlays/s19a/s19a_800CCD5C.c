#include "common.h"
#include "libgv/libgv.h"
#include "libhzd/libhzd.h"
#include "game/game.h"

extern int ZAKO14_GameFlag;

int s19a_800CCD5C(char *work)
{
    CONTROL *ctrl;
    GV_MSG  *msg;
    int      count;
    SVECTOR  pos;

    ctrl = (CONTROL *)(work + 0x20);
    count = *(signed char *)((char *)ctrl + 0x56) = GV_ReceiveMessage(ctrl->name, (GV_MSG **)(work + 0x7C));
    msg = *(GV_MSG **)((char *)ctrl + 0x5C);

    for (; count > 0; count--, msg++)
    {
        if (msg->message[0] == 0x430F)
        {
            *(char *)(work + 0xB7A) = msg->message[1];
            pos.vx = msg->message[2];
            pos.vy = msg->message[3];
            pos.vz = msg->message[4];
            if (pos.vy < 30000)
            {
                *(char *)(work + 0xB78) = HZD_GetAddress((*(MAP **)(work + 0x4C))->hzd, &pos, -1);
            }
            else
            {
                *(char *)(work + 0xB78) = -1;
            }
            return 1;
        }
    }

    return 0;
}

void s19a_800CCE34(char *work)
{
    if (*(int *)(work + 0xC30) != 0 && ZAKO14_GameFlag > 0)
    {
        *(int *)(work + 0x9E4) = 1;
        GM_ConfigControlAttribute((CONTROL *)(work + 0x20), 0xD);
        *(int *)(work + 0xC30) = 0;
        *(int *)(work + 0xB6C) = 0;
    }

    s19a_800CCD5C(work);
}
