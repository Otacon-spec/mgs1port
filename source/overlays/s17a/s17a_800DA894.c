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

extern MGRexWork s17a_800C36D4;

void s17a_800DA894(MGRexWork *work)
{
    GM_FreeControl(&work->control);
    GM_FreeObject(&work->body[0]);
    GM_FreeObject(&work->body[1]);
    GM_FreeObject(&work->body[2]);
    GM_FreeControl(&work->control2);
    GM_FreeObject((OBJECT *)&work->field_1770);
    GM_FreeObject((OBJECT *)&work->field_1878);
    GM_FreeObject((OBJECT *)&work->field_1794);
    GM_FreeObject((OBJECT *)&work->field_189C);
    GM_FreeObject((OBJECT *)&work->field_18C0);
    GM_FreeObject((OBJECT *)&work->field_18E4);

    *(int *)(*(int *)((char *)work->body[0].objs + 0x19C) + 0x24) = work->field_1A9C;
    GM_FreeTarget(work->field_1948);
    GM_FreeTarget(work->field_194C);

    if (work->field_1AA0 != NULL) {
        int i;

        for (i = 0; i < 0x2D; i++) {
            HZD_DequeueDynamicSegment(work->control.map->hzd, &work->field_1AA0[i]);
        }
        GV_Free(work->field_1AA0);
        work->field_1AA0 = NULL;
    }
    s17a_800C36D4 = *work;
}
