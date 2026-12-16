#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libdg/libdg.h"
#include "libgv/libgv.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "game/control.h"
#include "game/map.h"
#include "menu/menuman.h"
#include "libgcl/libgcl.h"

typedef struct _MGRexWork
{
    /* 0x0000 */ GV_ACT          actor;
    /* 0x0020 */ CONTROL         control;
    /* 0x009C */ OBJECT          body[3];
    /* 0x0348 */ MATRIX          light;
    /* 0x0368 */ char            pad_0368[0x3B8];
    /* 0x0720 */ int             field_0720;
    /* 0x0724 */ int             field_0724;
    /* 0x0728 */ char            pad_0728[0x103C];
    /* 0x1764 */ int             field_1764;
    /* 0x1768 */ char            pad_1768[0x08];
    /* 0x1770 */ OBJECT_NO_ROTS  field_1770;
    /* 0x1794 */ OBJECT_NO_ROTS  field_1794;
    /* 0x17B8 */ char            pad_17B8[0xC0];
    /* 0x1878 */ OBJECT_NO_ROTS  field_1878;
    /* 0x189C */ OBJECT_NO_ROTS  field_189C;
    /* 0x18C0 */ OBJECT_NO_ROTS  field_18C0;
    /* 0x18E4 */ OBJECT_NO_ROTS  field_18E4;
    /* 0x1908 */ char            pad_1908[0x40];
    /* 0x1948 */ TARGET         *field_1948;
    /* 0x194C */ TARGET         *field_194C;
    /* 0x1950 */ char            pad_1950[0x10];
    /* 0x1960 */ int             field_1960;
    /* 0x1964 */ int             field_1964;
    /* 0x1968 */ char            pad_1968[0x24];
    /* 0x198C */ short           field_198C;
    /* 0x198E */ short           field_198E;
    /* 0x1990 */ char            pad_1990[0x1C];
    /* 0x19AC */ CONTROL         control2;
    /* 0x1A28 */ char            pad_1A28[0x04];
    /* 0x1A2C */ SVECTOR         field_1A2C;
    /* 0x1A34 */ char            pad_1A34[0x68];
    /* 0x1A9C */ int             field_1A9C;
    /* 0x1AA0 */ HZD_SEG        *field_1AA0;
    /* 0x1AA4 */ char            pad_1AA4[0x04];
    /* 0x1AA8 */ int             field_1AA8;
    /* 0x1AAC */ char            pad_1AAC[0x04];
    /* 0x1AB0 */ int             field_1AB0;
    /* 0x1AB4 */ char            pad_1AB4[0x08];
    /* 0x1ABC */ int             field_1ABC;
    /* 0x1AC0 */ int             field_1AC0;
    /* 0x1AC4 */ int             field_1AC4;
    /* 0x1AC8 */ char            pad_1AC8[0x30];
} MGRexWork;

extern int       GM_GameStatus;
extern int       GM_GameOverTimer;
extern SVECTOR   GM_PlayerPosition;
extern MGRexWork s17a_800C36D4;

extern int  s17a_800DEBB4(MGRexWork *work, int action, int arg);
extern void s17a_800DA9DC(MGRexWork *work);
extern void THING_Msg_SendMessage(unsigned short address, unsigned short message);

void s17a_800DB210(MGRexWork *work)
{
    if (work->field_1964 < 5) {
        work->field_1A2C = GM_PlayerPosition;
    }
    s17a_800DA9DC(work);
}

void s17a_800DB268(MGRexWork *work)
{
    work->field_0724 = -1;
    if (work->field_1960 != 0) {
        s17a_800DEBB4(work, 2, 0);
    }
    work->field_198C = GV_NearExp8(work->field_198C, GV_RandS(0x80));
    work->field_198E = GV_NearExp8(work->field_198E, GV_RandS(0x80));
    MENU_DrawBar2(28, work->field_1AC0 * 0x5DC / work->field_1ABC,
                  work->field_1AC4 * 0x5DC / work->field_1ABC, 0x5DC,
                  (MENU_BAR_CONF *)&work->field_1AB0);
    GM_GameStatus |= 0x800000;
    work->field_1AA8++;
    if (work->field_1AA8 < 0x21) {
        return;
    }
    if (GM_GameOverTimer != 0) {
        s17a_800DEBB4(work, 0, 0);
        return;
    }
    THING_Msg_SendMessage(0x62FE, 0x71F1);
    THING_Msg_SendMessage(0x7169, 0x3223);
    work->field_0720 = 0;
    s17a_800C36D4 = *work;
    GV_DestroyActor(work);
    GM_GameStatus &= ~0x800000;
    GM_GameStatus &= ~0x8000;
    GCL_ExecProc(work->field_1764, NULL);
}
