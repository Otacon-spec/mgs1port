#include "common.h"

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "linkvar.h"
#include "psxdefs.h"

/*---------------------------------------------------------------------------*/
/* mg_hatch.c part 2
 *
 * Canonical overlay image base: 0x800C3208.
 * This file covers 0x800E32B4 (the mg_hatch wall/collision scratch builder).
 */

extern int     amissile_alive_8009F490;
extern SVECTOR svector_8009F494;
extern int     dword_8009F49C;

/* overlay .data wall description tables */
extern char s17a_800C5438[];
extern char s17a_800C5470[];
extern char s17a_800C54A8[];

extern CONTROL *GM_PlayerControl;

extern void s17a_800E3BA8( void *work, int action );

/*---------------------------------------------------------------------------*/

typedef struct _MghWall                  /* 0x1C */
{
    SVECTOR pos;                         /* 0x00 */
    SVECTOR vec;                         /* 0x08 */
    SVECTOR rot;                         /* 0x10 */
    int     index;                       /* 0x18 */
} MghWall;

typedef struct _MghScrEntry              /* 0x24 */
{
    SVECTOR *vec;                        /* 0x00 */
    MATRIX   mat;                        /* 0x04 */
} MghScrEntry;

typedef struct _MghWork
{
    char  pad_000[ 0x9C ];
    OBJECT body[ 3 ];                    /* 0x09C */
    char  pad_348[ 0x1A2C - 0x348 ];
    SVECTOR field_1A2C;                  /* 0x1A2C */
} MghWork;

/*---------------------------------------------------------------------------*/

void s17a_800E32B4(MghWork *work)
{
  MghScrEntry *scr;
  MghWall *wall;
  SVECTOR *vec;
  DG_OBJS *objs;
  DG_OBJ *obj;
  int i;
  int count;
  int vx;
  int vy;
  int vz;
  int *p;
  int *spad;
  int t;
  int v;
  /* Keep the hazard reset ordered before the missile-state read. */
  *(volatile int *)&dword_8009F49C = 0;
  if (!*(volatile int *)&amissile_alive_8009F490)
  {
    return;
  }
  scr = (MghScrEntry *) (0x1f800000 + 0x10);
  wall = (MghWall *) s17a_800C5438;
  objs = work->body[1].objs;
  count = 0;
  for (i = 0; i < 2; i++, scr++, wall++, count++)
  {
    obj = &objs->objs[wall->index];
    RotMatrix_gte(&wall->rot, &scr->mat);
    scr->mat.t[2] = 0;
    scr->mat.t[1] = 0;
    scr->mat.t[0] = 0;
    CompMatrix(&obj->world, &scr->mat, &scr->mat);
    DG_SetPos(&scr->mat);
    DG_MovePos(&wall->pos);
    ReadRotMatrix(&scr->mat);
    scr->vec = &wall->vec;
  }

  objs = work->body[2].objs;
  wall = (MghWall *) s17a_800C5470;
  for (i = 0; i < 2; count++, i++, scr++, wall++)
  {
    obj = &objs->objs[wall->index];
    RotMatrix_gte(&wall->rot, &scr->mat);
    scr->mat.t[2] = 0;
    scr->mat.t[1] = 0;
    scr->mat.t[0] = 0;
    CompMatrix(&obj->world, &scr->mat, &scr->mat);
    DG_SetPos(&scr->mat);
    DG_MovePos(&wall->pos);
    ReadRotMatrix(&scr->mat);
    scr->vec = &wall->vec;
  }

  objs = work->body[0].objs;
  wall = (MghWall *) s17a_800C54A8;
  for (i = 0; i < 7; count++, i++, scr++, wall++)
  {
    obj = &objs->objs[wall->index];
    RotMatrix_gte(&wall->rot, &scr->mat);
    scr->mat.t[2] = 0;
    scr->mat.t[1] = 0;
    scr->mat.t[0] = 0;
    CompMatrix(&obj->world, &scr->mat, &scr->mat);
    DG_SetPos(&scr->mat);
    DG_MovePos(&wall->pos);
    ReadRotMatrix(&scr->mat);
    scr->vec = &wall->vec;
  }

  if (count > 0) { spad = (int *) 0x1f800000; }
  scr = (MghScrEntry *) (spad + 4);
  for (i = count; i > 0; scr++, i--)
  {
    DG_TransposeMatrix(&scr->mat, &scr->mat);
    p = (int *)0x1f800000;
    v = svector_8009F494.vx;
    t = scr->mat.t[0];
    v -= t;
    *p = v;
    v = svector_8009F494.vy;
    t = scr->mat.t[1];
    v -= t;
    *++p = v;
    v = svector_8009F494.vz;
    t = scr->mat.t[2];
    v -= t;
    *++p = v;
    p = (int *)0x1f800000;
    ApplyMatrixLV(&scr->mat, (VECTOR *)p, (VECTOR *)p);
    vec = scr->vec;
    vx = vec->vx;
    vy = vec->vy;
    vz = vec->vz;
    if (((((((*((int *) 0x1F800000)) < vx) && ((-vx) < (*((int *) 0x1F800000)))) && ((*((int *) 0x1F800004)) < vy)) && ((-vy) < (*((int *) 0x1F800004)))) && ((*((int *) 0x1F800008)) < vz)) && ((-vz) < (*((int *) 0x1F800008))))
    {
      dword_8009F49C = 1;
      if (linkvarbuf[1] > 0)
      {
        s17a_800E3BA8(work, 2);
        work->field_1A2C = GM_PlayerControl->mov;
      }
    }
  }

}
