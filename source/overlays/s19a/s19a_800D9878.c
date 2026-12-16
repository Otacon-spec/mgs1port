#include "linkvar.h"
#include "game/game.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"

#define EXEC_LEVEL GV_ACTOR_USER

typedef struct _Work
{
    GV_ACT         actor;          /* 0x000 */
    void          *field_20;       /* 0x020 */
    void          *field_24;       /* 0x024 */
    int            field_28;       /* 0x028 */
    int            field_2C;       /* 0x02C */
    CONTROL        control;        /* 0x030 */
    OBJECT         field_AC;       /* 0x0AC */
    OBJECT         field_190;      /* 0x190 */
    OBJECT_NO_ROTS field_274;      /* 0x274 */
    MATRIX         field_298[2];   /* 0x298 */
    TARGET         field_2D8;      /* 0x2D8 */
    OBJECT_NO_ROTS field_320;      /* 0x320 */
    OBJECT_NO_ROTS field_344;      /* 0x344 */
    MATRIX         field_368[2];   /* 0x368 */
    char           pad_3A8[0x570 - 0x3A8];
    int            field_570;      /* 0x570 */
    int            field_574;      /* 0x574 */
    int            field_578;      /* 0x578 */
    int            field_57C;      /* 0x57C */
    int            field_580;      /* 0x580 */
    int            field_584;      /* 0x584 */
    int            field_588;      /* 0x588 */
    int            field_58C;      /* 0x58C */
    int            field_590;      /* 0x590 */
    int            field_594;      /* 0x594 */
    int            field_598;      /* 0x598 */
    HZD_HDL       *field_59C;      /* 0x59C */
    HZD_SEG        field_5A0[8];   /* 0x5A0 */
} Work;

extern MATRIX *s19a_dword_800E0E10;
extern int     s19a_dword_800E0E18;
extern int     s19a_dword_800E0E1C;

extern int  THING_Gcl_GetInt(int opt);
extern void s19a_800D8E8C(Work *work);
extern void s19a_800D974C(Work *work);
extern void s19a_800D981C(Work *work);
extern void s19a_800D9DBC(Work *work);

int s19a_800D9878(Work *work, int name, int map)
{
    CONTROL *control;
    OBJECT  *body;
    OBJECT  *meryl;
    HZD_SEG *seg;
    int      i;

    control = &work->control;
    if (GM_InitControl(control, name, map) < 0)
    {
        return -1;
    }

    GM_ConfigControlHazard(control, -1, -2, -1);
    GM_ConfigControlInterp(control, 0);
    GM_ConfigControlString(control, GCL_GetOption('p'), GCL_GetOption('d'));

    work->field_594 = THING_Gcl_GetInt('e');

    body = &work->field_AC;
    meryl = &work->field_190;
    GM_InitObject(body, 0x26C7, 0x6D, 0);
    GM_InitObject(meryl, 0x26D9, 0x2D, 0);
    GM_ConfigObjectJoint(meryl);
    GM_ConfigObjectLight(body, work->field_298);
    GM_ConfigObjectLight(meryl, work->field_298);

    GM_InitObjectNoRots(&work->field_274, 0x3FA9, 0x6D, 0);
    GM_ConfigObjectLight((OBJECT *)&work->field_274, work->field_298);
    s19a_dword_800E0E10 = (MATRIX *)work->field_274.objs;

    {
        OBJECT *object;
        MATRIX *light;

        object = (OBJECT *)&work->field_320;
        GM_InitObjectNoRots(&work->field_320, 0x7607, 0x16D, 0);
        work->field_320.objs->root = (MATRIX *)body->objs;
        light = (MATRIX *)&work->field_368;
        GM_ConfigObjectLight(object, light);

        object = (OBJECT *)&work->field_344;
        GM_InitObjectNoRots(&work->field_344, 0xDA10, 0x16D, 0);
        work->field_344.objs->root = (MATRIX *)body->objs;
        GM_ConfigObjectLight(object, light);
    }
    work->field_344.objs->flag |= 0x80;

    work->field_368[0].t[0] = 0;
    work->field_368[0].t[1] = 0;
    work->field_368[0].t[2] = 0;
    s19a_800D981C(work);

    work->field_59C = GM_GetMap(map)->hzd;
    work->field_AC.objs->world = DG_ZeroMatrix;
    s19a_800D9DBC(work);

    seg = work->field_5A0;
    for (i = 4; i > 0; i--)
    {
        HZD_QueueDynamicSegment2(work->field_59C, seg++, 0x100);
    }
    for (i = 4; i > 0; i--)
    {
        HZD_QueueDynamicSegment2(work->field_59C, seg++, 0x45);
    }

    work->field_58C = THING_Gcl_GetInt('c');
    work->field_28 = map;
    work->field_2C = name;
    work->field_570 = 0;
    work->field_574 = 0;
    work->field_578 = 0;
    work->field_580 = control->rot.vy;
    work->field_584 = 0;
    s19a_dword_800E0E1C = 0;
    s19a_dword_800E0E18 = 0;

    return 0;
}

void *NewPJeep(int name, int map)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, s19a_800D8E8C, s19a_800D974C, "pjeep.c");

        if (s19a_800D9878(work, name, map) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }

    return work;
}
