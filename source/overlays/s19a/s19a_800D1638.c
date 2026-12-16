#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "game/game.h"
#include "game/item.h"
#include "include/linkvar.h"

extern const char *s19a_dword_800C3658[3];

void s19a_800D1638(char *work)
{
    SVECTOR   step;
    SVECTOR  *mov;
    Item_Info item;
    int       rand;

    step = *(SVECTOR *)(work + 0x8D4);
    rand = 10;
    mov = (SVECTOR *)(work + 0x20);

    step.vx += GV_RandU(rand);
    step.vy += 100;
    rand = GV_RandU(rand);
    step.vz += rand;
    rand = GV_RandU(4);

    switch (rand)
    {
    case 0:
    case 1:
        item.type = 4;
        item.id = IT_Ration;
        item.num = 1;
        item.message = s19a_dword_800C3658[0];
        break;
    case 2:
        if (GM_SocomFlag < 0)
        {
            item.type = 4;
            item.id = IT_Ration;
            item.num = 1;
            item.message = s19a_dword_800C3658[0];
        }
        else
        {
            item.type = 2;
            item.id = WP_Socom;
            item.num = 12;
            item.message = s19a_dword_800C3658[1];
        }
        break;
    case 3:
        if (GM_FamasFlag < 0)
        {
            item.type = 4;
            item.id = IT_Ration;
            item.num = 1;
            item.message = s19a_dword_800C3658[0];
        }
        else
        {
            item.id = WP_Famas;
            item.type = 2;
            item.num = 25;
            item.message = s19a_dword_800C3658[2];
        }
        break;
    }

    item.time = 900;
    NewItemPut(mov, &step, &item);
}
