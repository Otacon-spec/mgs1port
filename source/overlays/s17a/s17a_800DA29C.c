/*
 * s17a_800DA29C - Metal Gear REX demo actor, per-frame act function (mgrex.c).
 *
 * Target: MGS Integral overlay s17a, 0x800DA29C..0x800DA894 (382 words), a
 * standalone function at the tail of the raw stub asm/overlays/s17a/s17a_800D7B38.s
 * (that stub ends exactly at 0x800DA894, the next function s17a_800DA894 starts
 * there).  Canonical target: build/canonical_targets/s17a.bin, base 0x800C3208.
 *
 * Structure (verified against the canonical disassembly):
 *   - per-frame bookkeeping: frame counter, angle latch (0x176C -> 0x0BAE),
 *     zero the 8-byte input block at 0x0B74, motion/control/object update of the
 *     three body objects, DG light matrices, then the GM_GameStatus-gated copy
 *     of the light translation into work->light2.t[]
 *   - ratan2 of body[0].objs->objs[4].world.m[0][2]/m[2][2] latched into 0x1A3C
 *   - jump-table dispatch on work->field_196C (8 entries at 0x800E5BF8)
 *   - health-bar interpolation (field_1AC0/field_1AC4, GV_NearSpeed)
 *   - GM_MoveTarget/GM_PushTarget for both targets from objs[8].world.t[]
 *   - camera distance (SquareRoot0 of squared XZ delta), two GV_SendMessage
 *     proximity barks guarded by the s17a_800E5E30 cooldown counter
 *   - RotMatrixY/DG_SetPos of body[0] world, DG_PutVector of the 6 reference
 *     vectors (s17a_800C51D4) into the scratchpad, then min/max scan of the
 *     transformed X/Z and the +/-13000 / +/-25000 correction of control.mov
 *
 * Verification (real PSYQ 4.4 pipeline: cpppsx -> cc1psx -O2 -G0 -> aspsx):
 *   382/382 words identical to the canonical target, 0 differing words.
 *   The 64 relocation-carrying words were compared by opcode+rs+rt only and
 *   each was additionally resolved by symbol: every jal target and every
 *   %hi/%lo symbol address equals the canonical target address, and the
 *   8-entry switch table resolves to the canonical case bodies
 *   (800DA470/480/490/4A0/4B0/4C0/4D0/4D8).
 */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libdg/libdg.h"
#include "libgv/libgv.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "game/control.h"
#include "game/target.h"
#include "game/camera.h"

typedef struct _MGRexWork
{
    /* 0x0000 */ GV_ACT   actor;
    /* 0x0020 */ CONTROL  control;
    /* 0x009C */ OBJECT   body[3];
    /* 0x0348 */ MATRIX   light;
    /* 0x0368 */ char     pad_0368[0x28];
    /* 0x0390 */ int      field_0390;
    /* 0x0394 */ char     pad_0394[0x7E0];
    /* 0x0B74 */ short    field_0B74;
    /* 0x0B76 */ short    field_0B76;
    /* 0x0B78 */ short    field_0B78;
    /* 0x0B7A */ short    field_0B7A;
    /* 0x0B7C */ char     pad_0B7C[0x32];
    /* 0x0BAE */ short    field_0BAE;
    /* 0x0BB0 */ char     pad_0BB0[0x14];
    /* 0x0BC4 */ short    field_0BC4;
    /* 0x0BC6 */ short    field_0BC6;
    /* 0x0BC8 */ short    field_0BC8;
    /* 0x0BCA */ char     pad_0BCA[0x1A];
    /* 0x0BE4 */ SVECTOR  field_0BE4;
    /* 0x0BEC */ SVECTOR  field_0BEC;
    /* 0x0BF4 */ char     pad_0BF4[0x514];
    /* 0x1108 */ SVECTOR  field_1108;
    /* 0x1110 */ char     pad_1110[0x584];
    /* 0x1694 */ SVECTOR  field_1694;
    /* 0x169C */ char     pad_169C[0xD0];
    /* 0x176C */ int      field_176C;
    /* 0x1770 */ char     pad_1770[0x198];
    /* 0x1908 */ MATRIX   light2;
    /* 0x1928 */ char     pad_1928[0x20];
    /* 0x1948 */ TARGET  *field_1948;
    /* 0x194C */ TARGET  *field_194C;
    /* 0x1950 */ char     pad_1950[0x14];
    /* 0x1964 */ int      field_1964;
    /* 0x1968 */ int      field_1968;
    /* 0x196C */ int      field_196C;
    /* 0x1970 */ char     pad_1970[0x34];
    /* 0x19A4 */ SVECTOR  field_19A4;
    /* 0x19AC */ char     pad_19AC[0x90];
    /* 0x1A3C */ int      field_1A3C;
    /* 0x1A40 */ char     pad_1A40[0x60];
    /* 0x1AA0 */ void    *field_1AA0;
    /* 0x1AA4 */ void    *field_1AA4;
    /* 0x1AA8 */ char     pad_1AA8[0x18];
    /* 0x1AC0 */ int      field_1AC0;
    /* 0x1AC4 */ int      field_1AC4;
    /* 0x1AC8 */ int      field_1AC8;
    /* 0x1ACC */ int      field_1ACC;
    /* 0x1AD0 */ int      field_1AD0;
    /* 0x1AD4 */ char     pad_1AD4[0x24];
} MGRexWork;

extern int     s17a_800E5E30;
SVECTOR s17a_800C51D4[6] = {
    {  6000, 0,  6000 }, { -6000, 0,  6000 },
    { -5000, 0,     0 }, {     0, 0, -5000 },
    { -2000, 0, -5000 }, {  2000, 0, -5000 },
};

extern void s17a_800DA9DC(MGRexWork *work);
extern void s17a_800DB210(MGRexWork *work);
extern void s17a_800DB268(MGRexWork *work);
extern void s17a_800DB478(MGRexWork *work);
extern void s17a_800DB63C(MGRexWork *work);
extern void s17a_800DB728(MGRexWork *work);
extern void s17a_800DB854(MGRexWork *work);
extern void s17a_800DB85C(MGRexWork *work);
extern void s17a_800DBC24(MGRexWork *work);
extern void s17a_800DECE4(MGRexWork *work);
extern void s17a_800E32B4(MGRexWork *work);
extern void s17a_800E37D4(MGRexWork *work, void *arg);
extern void s17a_800E3B00(MGRexWork *work, void *arg);
extern void s17a_800E44C0(MGRexWork *work);

void s17a_800DA29C(MGRexWork *work)
{
    SVECTOR  vec;
    GV_MSG   msg;
    MATRIX  *mat;
    SVECTOR *p;
    int      i;
    int      dist;
    int      minx;
    int      minz;
    int      maxx;
    int      maxz;
    int      angle;

    work->field_1964++;
    work->field_0BAE = *(u_short *)&work->field_176C;
    memset(&work->field_0B74, 0, 8);

    GM_ActMotion(&work->body[0]);
    GM_ActMotion(&work->body[1]);
    GM_ActMotion(&work->body[2]);

    work->field_1694 = DG_ZeroVector;
    work->field_1108 = work->field_1694;

    work->control.step.vx = work->field_0B74 * 10;
    work->control.step.vy = 0;
    work->control.step.vz = work->field_0B78 * 10;
    work->control.mov.vy = work->body[0].height * 10;
    GM_ActControl(&work->control);

    GM_ActObject(&work->body[0]);
    DG_GetLightMatrix(&work->control.mov, &work->light);
    DG_GetLightMatrix2(&work->control.mov, &work->light2);

    if (!(GM_GameStatus & 8))
    {
        work->light2.t[0] = work->light.t[0];
        work->light2.t[1] = work->light.t[1];
        work->light2.t[2] = work->light.t[2];
    }

    work->field_0BE4.vx = 0;
    work->field_0BE4.vy = 0;
    work->field_0BE4.vz = 0;
    work->field_0BEC = work->field_19A4;

    if (work->field_196C >= 3)
    {
        work->field_0BC4 = 0xAA;
        work->field_0BC6 = 0;
        work->field_0BC8 = 0;
    }

    work->field_1A3C = ratan2(work->body[0].objs->objs[4].world.m[0][2],
                              work->body[0].objs->objs[4].world.m[2][2]) & 0xFFF;

    switch (work->field_196C)
    {
    case 0:
        s17a_800DB63C(work);
        break;
    case 1:
        s17a_800DA9DC(work);
        break;
    case 2:
        s17a_800DB268(work);
        break;
    case 3:
        s17a_800DB210(work);
        break;
    case 4:
        s17a_800DB478(work);
        break;
    case 5:
        s17a_800DB728(work);
        break;
    case 6:
        s17a_800DB854(work);
        break;
    case 7:
        break;
    }

    s17a_800DECE4(work);
    s17a_800E44C0(work);
    s17a_800DBC24(work);

    work->field_0390 = 0;
    if (work->field_1AC4 == work->field_1AC0)
    {
        work->field_1AC8 = 10;
    }
    else if (--work->field_1AC8 < 0)
    {
        work->field_1AC0 = GV_NearSpeed(work->field_1AC0, work->field_1AC4, 0x40);
    }

    mat = &work->body[1].objs->objs[8].world;
    vec.vx = *(u_short *)&mat->t[0];
    vec.vy = *(u_short *)&mat->t[1];
    vec.vz = *(u_short *)&mat->t[2];
    GM_MoveTarget(work->field_1948, &vec);
    GM_PushTarget(work->field_1948);

    mat = &work->body[2].objs->objs[8].world;
    vec.vx = *(u_short *)&mat->t[0];
    vec.vy = *(u_short *)&mat->t[1];
    vec.vz = *(u_short *)&mat->t[2];
    GM_MoveTarget(work->field_194C, &vec);
    GM_PushTarget(work->field_194C);

    s17a_800DB85C(work);
    s17a_800E37D4(work, work->field_1AA0);
    s17a_800E3B00(work, work->field_1AA4);
    s17a_800E32B4(work);

    dist = SquareRoot0((GM_SnakeCamera.position.vx - work->control.mov.vx) * (GM_SnakeCamera.position.vx - work->control.mov.vx) + (GM_SnakeCamera.position.vz - work->control.mov.vz) * (GM_SnakeCamera.position.vz - work->control.mov.vz));

    if (work->field_1AD0 == 0)
    {
        if (dist < 0x2710 || GM_SnakeCamera.position.vz < work->control.mov.vz || s17a_800E5E30 != 0)
        {
            msg.address = 0xC356;
            msg._len = 2;
            msg.message[0] = 1;
            msg.message[1] = 0xDD2;
            GV_SendMessage(&msg);
            work->field_1AD0 = 1;
        }
    }
    else if (dist >= 0x2EE1 && work->control.mov.vz + 0x7D0 < GM_SnakeCamera.position.vz && s17a_800E5E30 == 0)
    {
        msg.address = 0xC356;
        msg._len = 2;
        msg.message[0] = 1;
        msg.message[1] = 0xD5CC;
        GV_SendMessage(&msg);
        work->field_1AD0 = 0;
    }

    if (s17a_800E5E30 != 0)
    {
        s17a_800E5E30--;
    }

    angle = work->field_0BAE;
    work->field_176C = angle;
    RotMatrixY(angle, &work->body[0].objs->world);
    p = (SVECTOR *)0x1F800000;
    work->field_0BAE = 0;
    DG_SetPos(&work->body[0].objs->world);
    DG_PutVector(s17a_800C51D4, p, 6);

    minz = 0x7D00;
    minx = 0x7D00;
    for (i = 6; i > 0; i--)
    {
        int vx;
        int vz;

        vx = p->vx;
        if (minx < vx)
        {
            vx = minx;
        }
        minx = vx;
        vz = p->vz;
        if (minz < vz)
        {
            vz = minz;
        }
        minz = vz;
        p++;
    }

    p = (SVECTOR *)0x1F800000;
    maxz = -0x7D00;
    maxx = -0x7D00;
    for (i = 6; i > 0; i--)
    {
        int vx;
        int vz;

        vx = p->vx;
        if (vx < maxx)
        {
            vx = maxx;
        }
        maxx = vx;
        vz = p->vz;
        if (vz < maxz)
        {
            vz = maxz;
        }
        maxz = vz;
        p++;
    }

    if (minx < -0x32C8)
    {
        work->control.mov.vx -= 0x32C8;
        work->control.mov.vx -= minx;
    }
    if (minz < -0x61A8)
    {
        work->control.mov.vz -= 0x61A8;
        work->control.mov.vz -= minz;
    }
    if (maxx > 0x32C8)
    {
        work->control.mov.vx += 0x32C8;
        work->control.mov.vx -= maxx;
    }
    if (maxz > 0x61A8)
    {
        work->control.mov.vz += 0x61A8;
        work->control.mov.vz -= maxz;
    }
}
