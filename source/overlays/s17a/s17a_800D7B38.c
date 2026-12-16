#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "game/control.h"
#include "game/target.h"
#include "menu/menuman.h"

#define EXEC_LEVEL 5

#define CLAMP_RGB(v) (((v) > 0 && (v) >= 255) ? 255 : ((v) > 0 ? (v) : 0))

typedef struct _MGRexWork
{
    /* 0x0000 */ GV_ACT         actor;
    /* 0x0020 */ CONTROL        control;
    /* 0x009C */ OBJECT         body[3];
    /* 0x0348 */ MATRIX         light;
    /* 0x0368 */ char           pad_0368[0x20];
    /* 0x0388 */ int            field_0388;
    /* 0x038C */ int            field_038C;
    /* 0x0390 */ int            field_0390;
    /* 0x0394 */ int            field_0394;
    /* 0x0398 */ int            field_0398;
    /* 0x039C */ TARGET         target[2];
    /* 0x042C */ char           pad_042C[0x180];
    /* 0x05AC */ int            field_05AC;
    /* 0x05B0 */ int            field_05B0;
    /* 0x05B4 */ int            field_05B4;
    /* 0x05B8 */ int            field_05B8;
    /* 0x05BC */ int            field_05BC;
    /* 0x05C0 */ int            field_05C0;
    /* 0x05C4 */ int            field_05C4;
    /* 0x05C8 */ int            field_05C8;
    /* 0x05CC */ int            field_05CC;
    /* 0x05D0 */ int            field_05D0;
    /* 0x05D4 */ int            field_05D4;
    /* 0x05D8 */ int            field_05D8;
    /* 0x05DC */ int            field_05DC;
    /* 0x05E0 */ int            field_05E0;
    /* 0x05E4 */ int            field_05E4;
    /* 0x05E8 */ int            field_05E8;
    /* 0x05EC */ int            field_05EC;
    /* 0x05F0 */ int            field_05F0;
    /* 0x05F4 */ int            field_05F4;
    /* 0x05F8 */ int            field_05F8;
    /* 0x05FC */ int            field_05FC;
    /* 0x0600 */ int            field_0600;
    /* 0x0604 */ int            field_0604;
    /* 0x0608 */ int            field_0608;
    /* 0x060C */ int            field_060C;
    /* 0x0610 */ int            field_0610;
    /* 0x0614 */ int            field_0614;
    /* 0x0618 */ int            field_0618;
    /* 0x061C */ int            field_061C;
    /* 0x0620 */ int            field_0620;
    /* 0x0624 */ int            field_0624;
    /* 0x0628 */ int            field_0628;
    /* 0x062C */ int            field_062C;
    /* 0x0630 */ int            field_0630;
    /* 0x0634 */ int            field_0634;
    /* 0x0638 */ int            field_0638;
    /* 0x063C */ int            field_063C;
    /* 0x0640 */ int            field_0640;
    /* 0x0644 */ int            field_0644;
    /* 0x0648 */ int            field_0648;
    /* 0x064C */ int            field_064C;
    /* 0x0650 */ int            field_0650;
    /* 0x0654 */ int            field_0654;
    /* 0x0658 */ int            field_0658;
    /* 0x065C */ int            field_065C;
    /* 0x0660 */ int            field_0660;
    /* 0x0664 */ int            field_0664;
    /* 0x0668 */ int            field_0668;
    /* 0x066C */ int            field_066C;
    /* 0x0670 */ int            field_0670;
    /* 0x0674 */ int            field_0674;
    /* 0x0678 */ int            field_0678;
    /* 0x067C */ int            field_067C;
    /* 0x0680 */ int            field_0680;
    /* 0x0684 */ SVECTOR       *field_0684;
    /* 0x0688 */ SVECTOR        field_0688;
    /* 0x0690 */ SVECTOR        field_0690;
    /* 0x0698 */ SVECTOR        field_0698;
    /* 0x06A0 */ SVECTOR        field_06A0;
    /* 0x06A8 */ SVECTOR        field_06A8;
    /* 0x06B0 */ SVECTOR        field_06B0;
    /* 0x06B8 */ SVECTOR        field_06B8;
    /* 0x06C0 */ SVECTOR        field_06C0;
    /* 0x06C8 */ int            field_06C8;
    /* 0x06CC */ int            field_06CC;
    /* 0x06D0 */ int            field_06D0;
    /* 0x06D4 */ int            field_06D4;
    /* 0x06D8 */ SVECTOR        field_06D8;
    /* 0x06E0 */ int            field_06E0;
    /* 0x06E4 */ int            field_06E4;
    /* 0x06E8 */ int            field_06E8;
    /* 0x06EC */ SVECTOR        field_06EC;
    /* 0x06F4 */ SVECTOR        field_06F4;
    /* 0x06FC */ int            field_06FC;
    /* 0x0700 */ char           pad_0700[0x10];
    /* 0x0710 */ int            field_0710;
    /* 0x0714 */ char           pad_0714[0x48];
    /* 0x075C */ int            field_075C;
    /* 0x0760 */ int            field_0760;
    /* 0x0764 */ int            field_0764;
    /* 0x0768 */ int            field_0768;
    /* 0x076C */ char           pad_076C[0xC];
    /* 0x0778 */ int            field_0778;
    /* 0x077C */ int            field_077C;
    /* 0x0780 */ char           pad_0780[0x2C];
    /* 0x07AC */ int            field_07AC;
    /* 0x07B0 */ int            field_07B0;
    /* 0x07B4 */ int            field_07B4;
    /* 0x07B8 */ int            field_07B8;
    /* 0x07BC */ int            field_07BC;
    /* 0x07C0 */ int            field_07C0;
    /* 0x07C4 */ int            field_07C4;
    /* 0x07C8 */ MOTION_CONTROL m_ctrl0;
    /* 0x0818 */ MOTION_SEGMENT m_seg0_a[11];
    /* 0x09A4 */ MOTION_SEGMENT m_seg0_b[11];
    /* 0x0B30 */ char           pad_0B30[0x7C];
    /* 0x0BAC */ SVECTOR        rots0[10];
    /* 0x0BFC */ SVECTOR        adjust0[10];
    /* 0x0C4C */ MOTION_CONTROL m_ctrl1;
    /* 0x0C9C */ MOTION_SEGMENT m_seg1_a[14];
    /* 0x0E94 */ MOTION_SEGMENT m_seg1_b[14];
    /* 0x108C */ char           pad_108C[0x7C];
    /* 0x1108 */ SVECTOR        rots1[13];
    /* 0x1170 */ SVECTOR        adjust1[13];
    /* 0x11D8 */ MOTION_CONTROL m_ctrl2;
    /* 0x1228 */ MOTION_SEGMENT m_seg2_a[14];
    /* 0x1420 */ MOTION_SEGMENT m_seg2_b[14];
    /* 0x1618 */ char           pad_1618[0x7C];
    /* 0x1694 */ SVECTOR        rots2[13];
    /* 0x16FC */ SVECTOR        adjust2[13];
    /* 0x1764 */ int            field_1764;
    /* 0x1768 */ int            field_1768;
    /* 0x176C */ int            field_176C;
    /* 0x1770 */ OBJECT_NO_ROTS pit_t;
    /* 0x1794 */ OBJECT         pit_liq;
    /* 0x1878 */ OBJECT_NO_ROTS pit_u;
    /* 0x189C */ OBJECT_NO_ROTS radar;
    /* 0x18C0 */ OBJECT_NO_ROTS l_hatch;
    /* 0x18E4 */ OBJECT_NO_ROTS r_hatch;
    /* 0x1908 */ MATRIX         light2;
    /* 0x1928 */ char           pad_1928[0x20];
    /* 0x1948 */ TARGET        *field_1948;
    /* 0x194C */ TARGET        *field_194C;
    /* 0x1950 */ int            field_1950;
    /* 0x1954 */ int            field_1954;
    /* 0x1958 */ int            field_1958;
    /* 0x195C */ int            field_195C;
    /* 0x1960 */ int            field_1960;
    /* 0x1964 */ int            field_1964;
    /* 0x1968 */ int            field_1968;
    /* 0x196C */ int            field_196C;
    /* 0x1970 */ int            field_1970;
    /* 0x1974 */ int            field_1974;
    /* 0x1978 */ int            field_1978;
    /* 0x197C */ int            field_197C;
    /* 0x1980 */ int            field_1980;
    /* 0x1984 */ int            field_1984;
    /* 0x1988 */ char           pad_1988[0x24];
    /* 0x19AC */ CONTROL        control2;
    /* 0x1A28 */ DG_OBJ        *field_1A28;
    /* 0x1A2C */ SVECTOR        field_1A2C;
    /* 0x1A34 */ char           pad_1A34[0x68];
    /* 0x1A9C */ int            field_1A9C;
    /* 0x1AA0 */ HZD_SEG       *field_1AA0;
    /* 0x1AA4 */ HZD_SEG       *field_1AA4;
    /* 0x1AA8 */ char           pad_1AA8[0x8];
    /* 0x1AB0 */ MENU_BAR_CONF  bar;
    /* 0x1ABC */ int            field_1ABC;
    /* 0x1AC0 */ int            field_1AC0;
    /* 0x1AC4 */ int            field_1AC4;
    /* 0x1AC8 */ int            field_1AC8;
    /* 0x1ACC */ int            field_1ACC;
    /* 0x1AD0 */ char           pad_1AD0[0x28];
} MGRexWork;

/* saved REX state, restored by s17a_800DA894 / s17a_800DB210 / s17a_800DB478 */
MGRexWork s17a_800C36D4 = { 0 };
char      s17a_800C51CC[] = "MG-REX";

int SECTION(".bss") s17a_800E5E30;
int SECTION(".bss") s17a_800E5E34;
int SECTION(".bss") s17a_800E5E38[ 8 ];     /* unreferenced */

extern void s17a_800DA29C(MGRexWork *work);
extern void s17a_800DA894(MGRexWork *work);
extern int  s17a_800DEBB4(MGRexWork *work, int action, int arg);
extern void s17a_800E37D4(MGRexWork *work, HZD_SEG *segs);
extern void s17a_800E3B00(MGRexWork *work, HZD_SEG *segs);

void *s17a_800D7B38(int name, int where, int argc, char **argv)
{
    MGRexWork     *work;
    char          *str;
    int            i;
    int            val;
    SVECTOR        size;
    MENU_BAR_CONF *bar;

    if (name != 0x4754)
    {
        GV_ZeroMemory(&s17a_800C36D4, sizeof(MGRexWork));
        printf("mem clear ok!\n");
        return (void *)-1;
    }

    work = (MGRexWork *)GV_NewActor(EXEC_LEVEL, sizeof(MGRexWork));
    if (work == NULL)
    {
        return NULL;
    }

    GV_SetNamedActor(&work->actor, (GV_ACTFUNC)s17a_800DA29C, (GV_ACTFUNC)s17a_800DA894, "mgrex.c");

    work->field_0388 = name;
    work->field_038C = where;

    if (GM_InitControl(&work->control, 0, where) < 0)
    {
        GV_DestroyActor(&work->actor);
        return NULL;
    }

    work->light.t[0] = s17a_800C36D4.light.t[0];
    work->light.t[1] = s17a_800C36D4.light.t[1];
    work->light.t[2] = s17a_800C36D4.light.t[2];
    if (GCL_GetOption('a'))
    {
        work->light.t[0] = 16;
        work->light.t[1] = 16;
        work->light.t[2] = 16;
        if ((str = GCL_NextStr())) work->light.t[0] = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->light.t[1] = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->light.t[2] = GCL_StrToInt(str);
    }

    work->field_05AC = s17a_800C36D4.field_05AC;
    work->field_05B0 = s17a_800C36D4.field_05B0;
    work->field_05B4 = s17a_800C36D4.field_05B4;
    work->field_05B8 = s17a_800C36D4.field_05B8;
    if (GCL_GetOption('e'))
    {
        if ((str = GCL_NextStr())) work->field_05AC = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_05B0 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_05B4 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_05B8 = GCL_StrToInt(str);
    }

    work->field_05D4 = s17a_800C36D4.field_05D4;
    work->field_05D8 = s17a_800C36D4.field_05D8;
    work->field_05DC = s17a_800C36D4.field_05DC;
    work->field_05E0 = s17a_800C36D4.field_05E0;
    if (GCL_GetOption('c'))
    {
        if ((str = GCL_NextStr())) work->field_05D4 = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_05D8 = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_05DC = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_05E0 = GCL_StrToInt(str) * 1000;
    }

    work->field_05BC = s17a_800C36D4.field_05BC;
    work->field_05C0 = s17a_800C36D4.field_05C0;
    work->field_05C4 = s17a_800C36D4.field_05C4;
    work->field_05C8 = s17a_800C36D4.field_05C8;
    work->field_05CC = s17a_800C36D4.field_05CC;
    work->field_05D0 = s17a_800C36D4.field_05D0;
    if (GCL_GetOption('d'))
    {
        if ((str = GCL_NextStr())) work->field_05BC = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05C0 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05C4 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05C8 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05CC = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05D0 = GCL_StrToInt(str);
    }

    work->field_05E4 = s17a_800C36D4.field_05E4;
    work->field_05E8 = s17a_800C36D4.field_05E8;
    work->field_05EC = s17a_800C36D4.field_05EC;
    if (GCL_GetOption('s'))
    {
        if ((str = GCL_NextStr())) work->field_05E4 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05E8 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_05EC = GCL_StrToInt(str) * 4096 / 360;
    }

    work->field_05F0 = s17a_800C36D4.field_05F0;
    work->field_05F4 = s17a_800C36D4.field_05F4;
    work->field_05F8 = s17a_800C36D4.field_05F8;
    work->field_05FC = s17a_800C36D4.field_05FC;
    work->field_0600 = s17a_800C36D4.field_0600;
    work->field_0604 = s17a_800C36D4.field_0604;
    work->field_0608 = s17a_800C36D4.field_0608;
    work->field_060C = s17a_800C36D4.field_060C;
    work->field_0610 = s17a_800C36D4.field_0610;
    work->field_0614 = s17a_800C36D4.field_0614;
    work->field_0618 = s17a_800C36D4.field_0618;
    work->field_061C = s17a_800C36D4.field_061C;
    work->field_0620 = s17a_800C36D4.field_0620;
    if (GCL_GetOption('g'))
    {
        if ((str = GCL_NextStr())) work->field_05F0 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05F4 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_05F8 = GCL_StrToInt(str) + 1;
        if ((str = GCL_NextStr())) work->field_05FC = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0600 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0604 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0608 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_060C = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0610 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0614 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0618 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_061C = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0620 = GCL_StrToInt(str) * 1000000 / 108000;
    }

    work->field_0624 = s17a_800C36D4.field_0624;
    work->field_0628 = s17a_800C36D4.field_0628;
    work->field_062C = s17a_800C36D4.field_062C;
    work->field_0630 = s17a_800C36D4.field_0630;
    work->field_0634 = s17a_800C36D4.field_0634;
    work->field_0638 = s17a_800C36D4.field_0638;
    work->field_063C = s17a_800C36D4.field_063C;
    work->field_0640 = s17a_800C36D4.field_0640;
    work->field_0644 = s17a_800C36D4.field_0644;
    work->field_0648 = s17a_800C36D4.field_0648;
    work->field_064C = s17a_800C36D4.field_064C;
    work->field_0650 = s17a_800C36D4.field_0650;
    work->field_0654 = s17a_800C36D4.field_0654;
    work->field_0658 = s17a_800C36D4.field_0658;
    work->field_065C = s17a_800C36D4.field_065C;
    if (GCL_GetOption('l'))
    {
        if ((str = GCL_NextStr())) work->field_0624 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0628 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_062C = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0630 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0634 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0638 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_063C = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0640 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0644 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0648 = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_064C = GCL_StrToInt(str) * 1000000 / 108000;
        if ((str = GCL_NextStr())) work->field_0650 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0654 = CLAMP_RGB(GCL_StrToInt(str));
        if ((str = GCL_NextStr())) work->field_0658 = CLAMP_RGB(GCL_StrToInt(str));
        if ((str = GCL_NextStr())) work->field_065C = CLAMP_RGB(GCL_StrToInt(str));
    }

    work->field_0660 = s17a_800C36D4.field_0660;
    work->field_0664 = s17a_800C36D4.field_0664;
    work->field_0668 = s17a_800C36D4.field_0668;
    work->field_066C = s17a_800C36D4.field_066C;
    work->field_0670 = s17a_800C36D4.field_0670;
    work->field_0674 = s17a_800C36D4.field_0674;
    work->field_0678 = s17a_800C36D4.field_0678;
    work->field_067C = s17a_800C36D4.field_067C;
    work->field_0680 = s17a_800C36D4.field_0680;
    work->field_0684 = s17a_800C36D4.field_0684;
    if (GCL_GetOption('m'))
    {
        work->field_0684 = NULL;
        if ((str = GCL_NextStr())) work->field_0660 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0664 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0668 = GCL_StrToInt(str) + 1;
        if ((str = GCL_NextStr())) work->field_066C = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0670 = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0674 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0678 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_067C = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0680 = GCL_StrToInt(str) * 1000000 / 108000;
        if ((str = GCL_NextStr()))
        {
            if (GCL_StrToInt(str) == 1)
            {
                work->field_0684 = &GM_PlayerPosition;
            }
        }
    }

    work->control.mov  = s17a_800C36D4.control.mov;
    work->control.turn = s17a_800C36D4.control.turn;
    work->field_0688   = s17a_800C36D4.field_0688;
    work->field_0690   = s17a_800C36D4.field_0690;
    work->field_0698   = s17a_800C36D4.field_0698;
    work->field_06A0   = s17a_800C36D4.field_06A0;
    work->field_06A8   = s17a_800C36D4.field_06A8;
    work->field_06B0   = s17a_800C36D4.field_06B0;
    if (GCL_GetOption('p'))
    {
        if ((str = GCL_NextStr())) work->control.mov.vx = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->control.mov.vy = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->control.mov.vz = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->control.turn.vx = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->control.turn.vy = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->control.turn.vz = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0688.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0688.vx  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0688.vy  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0688.vz  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0690.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0690.vx  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0690.vy  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0690.vz  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_0698.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_0698.vx  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0698.vy  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_0698.vz  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_06A0.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_06A0.vx  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06A0.vy  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06A0.vz  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06A8.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_06A8.vx  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_06A8.vy  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_06A8.vz  = GCL_StrToInt(str) * 1000;
        if ((str = GCL_NextStr())) work->field_06B0.pad = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_06B0.vx  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06B0.vy  = GCL_StrToInt(str) * 4096 / 360;
        if ((str = GCL_NextStr())) work->field_06B0.vz  = GCL_StrToInt(str) * 4096 / 360;
    }
    else
    {
        if (work->field_0698.pad)
        {
            work->control.mov = s17a_800C36D4.field_0698;
        }
        if (work->field_06A0.pad)
        {
            work->control.turn = s17a_800C36D4.field_06A0;
        }
    }

    if (GCL_GetOption('z'))
    {
        work->field_1764 = -1;
        work->field_1768 = -1;
        if ((str = GCL_NextStr())) work->field_1768 = GCL_StrToInt(str);
        if ((str = GCL_NextStr())) work->field_1764 = GCL_StrToInt(str);
    }
    else
    {
        work->field_1764 = s17a_800C36D4.field_1764;
        work->field_1768 = s17a_800C36D4.field_1768;
    }

    if (work->field_05BC > 0)
    {
        work->field_196C = 0;
    }
    else
    {
        work->field_196C = 3;
    }

    if (GCL_GetOption('b'))
    {
        val = GCL_StrToInt(GCL_NextStr());
        if (val == 0)
        {
            work->field_196C = 0;
        }
        else if (val == 1)
        {
            work->field_196C = 3;
        }
        else if (val == 2)
        {
            work->field_196C = 5;
        }
    }

    work->control.r_sphere = -2;
    work->control.interp = 0;
    GM_ConfigControlAttribute(&work->control, 5);

    GM_InitObject(&work->body[0], GV_StrCode("mgrexw"), 0x11D, 0);
    GM_ConfigObjectJoint(&work->body[0]);
    GM_ConfigMotionControl(&work->body[0], &work->m_ctrl0, GV_StrCode("mgrexw"),
                           work->m_seg0_a, work->m_seg0_b, (CONTROL *)work->pad_0B30, work->rots0);
    GM_ConfigMotionAdjust(&work->body[0], work->adjust0);
    GM_ConfigObjectLight(&work->body[0], &work->light);
    work->m_ctrl0.rot = &work->control.rot;
    work->body[0].objs->waist_rot = NULL;

    GM_InitObject(&work->body[1], GV_StrCode("mgrexll"), 0x11D, 0);
    GM_ConfigObjectJoint(&work->body[1]);
    GM_ConfigMotionControl(&work->body[1], &work->m_ctrl1, GV_StrCode("mgrexll"),
                           work->m_seg1_a, work->m_seg1_b, (CONTROL *)work->pad_108C, work->rots1);
    GM_ConfigMotionAdjust(&work->body[1], work->adjust1);
    GM_ConfigObjectLight(&work->body[1], &work->light);
    GM_ConfigObjectRoot(&work->body[1], &work->body[0], 0);
    work->body[1].objs->waist_rot = NULL;

    GM_InitObject(&work->body[2], GV_StrCode("mgrexrl"), 0x11D, 0);
    GM_ConfigObjectJoint(&work->body[2]);
    GM_ConfigMotionControl(&work->body[2], &work->m_ctrl2, GV_StrCode("mgrexrl"),
                           work->m_seg2_a, work->m_seg2_b, (CONTROL *)work->pad_1618, work->rots2);
    GM_ConfigMotionAdjust(&work->body[2], work->adjust2);
    GM_ConfigObjectLight(&work->body[2], &work->light);
    GM_ConfigObjectRoot(&work->body[2], &work->body[0], 0);
    work->body[2].objs->waist_rot = NULL;

    work->field_0390 = 1;
    work->field_0710 = 1;
    work->control.rot.vx = work->control.turn.vx;
    work->control.rot.vy = work->control.turn.vy;
    work->control.rot.vz = work->control.turn.vz;
    work->field_075C = work->field_05F8 / 2;
    work->field_0760 = work->field_05F8 / 2;
    work->field_0768 = work->field_0668 / 2;
    work->field_0778 = work->field_05F0;
    work->field_077C = work->field_05F0;

    work->field_07AC = work->field_061C;
    work->field_07AC = (work->field_07AC < work->field_0648) ? work->field_07AC : work->field_0648;
    work->field_07AC = (work->field_07AC < work->field_067C) ? work->field_07AC : work->field_067C;

    work->field_07B0 = work->field_061C;
    work->field_07B0 = (work->field_07B0 > work->field_0648) ? work->field_07B0 : work->field_0648;
    work->field_07B0 = (work->field_07B0 > work->field_067C) ? work->field_07B0 : work->field_067C;

    work->field_07B4 = (work->field_07AC + work->field_07B0) / 2;

    work->field_07B8 = work->field_061C - work->field_05D8;
    work->field_07B8 = (work->field_07B8 < work->field_0648 - work->field_05DC)
                           ? work->field_07B8
                           : (work->field_0648 - work->field_05DC);
    work->field_07B8 = (work->field_07B8 < work->field_067C - work->field_05E0)
                           ? work->field_07B8
                           : (work->field_067C - work->field_05E0);

    work->field_07BC = work->field_061C - work->field_05D8;
    work->field_07BC = (work->field_07BC > work->field_0648 - work->field_05DC)
                           ? work->field_07BC
                           : (work->field_0648 - work->field_05DC);
    work->field_07BC = (work->field_07BC > work->field_067C - work->field_05E0)
                           ? work->field_07BC
                           : (work->field_067C - work->field_05E0);

    work->field_07C0 = (work->field_07B8 + work->field_07BC) / 2;

    work->field_0398 = (work->body[1].objs->objs[8].model->max.vz - work->body[1].objs->objs[8].model->min.vz) / 2;

    size.vx = work->field_0398;
    size.vy = work->field_0398 + 500;
    size.vz = work->field_0398;

    GM_SetTarget(&work->target[0], TARGET_AVAIL, NO_SIDE, &size);
    GM_SetTarget(&work->target[1], TARGET_AVAIL, NO_SIDE, &size);
    GM_SetPowerTarget(&work->target[0], POWER_DECREASE, -1, work->field_05E4, 0, &DG_ZeroVector);
    GM_SetPowerTarget(&work->target[1], POWER_DECREASE, -1, work->field_05E4, 0, &DG_ZeroVector);
    work->target[0].weapon = 10;
    work->target[1].weapon = 10;

    size.vy = work->field_0398 * 2;
    work->field_1948 = GM_AllocTarget();
    work->field_194C = GM_AllocTarget();
    GM_SetTarget(work->field_1948, TARGET_AVAIL | TARGET_PUSH, NO_SIDE, &size);
    GM_SetPowerTarget(work->field_1948, POWER_CONST, -1, 0, 0, &DG_ZeroVector);
    GM_SetTarget(work->field_194C, TARGET_AVAIL | TARGET_PUSH, NO_SIDE, &size);
    GM_SetPowerTarget(work->field_194C, POWER_CONST, -1, 0, 0, &DG_ZeroVector);

    work->field_06B8.vx = (work->body[0].objs->objs[2].model->max.vx - work->body[0].objs->objs[2].model->min.vx) * 5 / 16;
    work->field_06B8.vy = (work->body[0].objs->objs[2].model->max.vy - work->body[0].objs->objs[2].model->min.vy) / 5;
    work->field_06C0.vx = -((work->body[0].objs->objs[2].model->max.vx - work->body[0].objs->objs[2].model->min.vx) * 5 / 16);
    work->field_06C0.vy = (work->body[0].objs->objs[2].model->max.vy - work->body[0].objs->objs[2].model->min.vy) / 5;

    work->field_06C8 = work->field_05FC + work->field_060C;
    work->field_06CC = work->field_0600 + work->field_060C;
    work->field_06D0 = work->field_0604;
    work->field_06D4 = work->field_0608 + work->field_0610;

    work->field_06D8.vy = (work->body[0].objs->objs[9].model->min.vy - work->body[0].objs->objs[9].model->max.vy) / 2;
    work->field_06D8.vz = (work->body[0].objs->objs[9].model->max.vz - work->body[0].objs->objs[9].model->min.vz) * 3 / 4;

    work->field_06E0 = work->field_062C + work->field_0638;
    work->field_06E4 = work->field_0630 + work->field_0638;
    work->field_06E8 = work->field_0634 + work->field_063C;

    work->field_06EC.vy = -((work->body[1].objs->objs[1].model->max.vy - work->body[1].objs->objs[1].model->min.vy) / 5);
    work->field_06EC.vz = (work->body[1].objs->objs[1].model->max.vz - work->body[1].objs->objs[1].model->min.vz) * 6 / 7;
    work->field_06F4.vy = -((work->body[2].objs->objs[1].model->max.vy - work->body[2].objs->objs[1].model->min.vy) / 5);
    work->field_06F4.vz = (work->body[2].objs->objs[1].model->max.vz - work->body[2].objs->objs[1].model->min.vz) * 6 / 7;

    for (i = 0; i < 10; i++)
    {
        work->body[0].objs->objs[i].world = DG_ZeroMatrix;
    }
    for (i = 0; i < 13; i++)
    {
        work->body[1].objs->objs[i].world = DG_ZeroMatrix;
    }
    for (i = 0; i < 13; i++)
    {
        work->body[2].objs->objs[i].world = DG_ZeroMatrix;
    }

    work->field_1A9C = work->body[0].objs->objs[3].model->pos.vy;

    if (work->field_196C == 0)
    {
        work->field_1960 = 1;
        work->field_1954 = -1;
        s17a_800DEBB4(work, 12, 0);
        GM_ConfigObjectAction(&work->body[0], 47, 0, 0);
        GM_ConfigObjectAction(&work->body[1], 47, 0, 0);
        GM_ConfigObjectAction(&work->body[2], 47, 0, 0);
        work->field_1ABC = work->field_1AC0 = work->field_1AC4 = work->field_05BC;
    }
    else if (work->field_196C == 3)
    {
        s17a_800DEBB4(work, 0, 0);
        GM_ConfigObjectAction(&work->body[0], 0, 0, 0);
        GM_ConfigObjectAction(&work->body[1], 0, 0, 0);
        GM_ConfigObjectAction(&work->body[2], 0, 0, 0);
        work->field_1ABC = work->field_1AC0 = work->field_1AC4 = work->field_05C4;
        work->body[0].objs->objs[3].model->pos.vy -= 500;
    }
    else
    {
        work->field_1960 = 1;
        work->field_1954 = -1;
        s17a_800DEBB4(work, 13, 0);
        GM_ConfigObjectAction(&work->body[0], 49, 0, 0);
        GM_ConfigObjectAction(&work->body[1], 49, 0, 0);
        GM_ConfigObjectAction(&work->body[2], 49, 0, 0);
        work->body[0].objs->objs[3].model->pos.vy -= 500;
    }

    work->bar.name = s17a_800C51CC;
    bar = &work->bar;
    bar->left[0] = 0x10;
    bar->left[1] = 0x6F;
    bar->left[2] = 0x9F;
    bar->right[0] = 0x1A;
    bar->right[1] = 0xBB;
    bar->right[2] = 0x8A;

    GM_InitObjectNoRots(&work->pit_t, GV_StrCode("pit_t"), 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->pit_t, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->pit_t, &work->body[0], 2);

    GM_InitObjectNoRots(&work->pit_u, GV_StrCode("pit_u"), 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->pit_u, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->pit_u, &work->body[0], 3);

    GM_InitObject(&work->pit_liq, GV_StrCode("pit_liq"), 0x31D, 0);
    GM_ConfigObjectRoot(&work->pit_liq, &work->body[0], 3);
    GM_ConfigObjectLight(&work->pit_liq, &work->light2);
    GM_ConfigObjectJoint(&work->pit_liq);

    if (work->field_196C == 0)
    {
        GM_InitObjectNoRots(&work->radar, GV_StrCode("radar_f1"), 0x15D, 0);
        DG_InvisibleObjs(work->pit_t.objs);
        DG_InvisibleObjs(work->pit_liq.objs);
        DG_InvisibleObjs(work->pit_u.objs);
        work->field_1A28 = &work->body[0].objs->objs[6];
    }
    else if (work->field_196C == 3 || work->field_196C == 5)
    {
        GM_InitObjectNoRots(&work->radar, GV_StrCode("radar_f3"), 0x15D, 0);
        work->field_1A28 = &work->pit_liq.objs->objs[1];
    }

    GM_ConfigObjectLight((OBJECT *)&work->radar, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->radar, &work->body[0], 6);

    GM_InitControl(&work->control2, name, where);
    GM_ConfigControlAttribute(&work->control2, 0);
    work->control2.r_sphere = -2;
    GM_ConfigControlRadarparam(&work->control2, 0, 20000, 200, 0);

    if (work->field_196C == 0)
    {
        work->field_1970 = 0;
        work->field_1974 = 0;
        work->field_1978 = 0;
        work->field_197C = 0;
    }
    else
    {
        work->field_1970 = s17a_800C36D4.field_1970;
        work->field_1974 = s17a_800C36D4.field_1974;
        work->field_1978 = s17a_800C36D4.field_1978;
        work->field_197C = s17a_800C36D4.field_197C;
    }

    GM_InitObjectNoRots(&work->l_hatch, GV_StrCode("l_hatch1") + work->field_1970, 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->l_hatch, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->l_hatch, &work->body[1], 1);

    GM_InitObjectNoRots(&work->r_hatch, GV_StrCode("r_hatch1") + work->field_1974, 0x15D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->r_hatch, &work->light);
    GM_ConfigObjectRoot((OBJECT *)&work->r_hatch, &work->body[2], 1);

    s17a_800C36D4 = *work;

    work->field_1AA0 = GV_Malloc(sizeof(HZD_SEG) * 45);
    s17a_800E37D4(work, work->field_1AA0);
    for (i = 0; i < 37; i++)
    {
        HZD_QueueDynamicSegment2(work->control.map->hzd, &work->field_1AA0[i], 0x7F);
    }

    work->field_1AA4 = &work->field_1AA0[37];
    s17a_800E3B00(work, work->field_1AA4);
    for (i = 0; i < 8; i++)
    {
        HZD_QueueDynamicSegment2(work->control.map->hzd, &work->field_1AA4[i], 0x51);
    }

    work->field_1980 = 1;
    work->field_1984 = 255;
    work->field_1A2C = GM_PlayerPosition;
    work->field_06FC = 2;
    work->field_1ACC = 3;
    s17a_800E5E30 = 0;
    work->field_1964 = 0;
    s17a_800E5E34 = 0;
    work->field_176C = work->rots0[0].vy;
    GM_GameStatus &= ~0x80000000;

    return &work->actor;
}
