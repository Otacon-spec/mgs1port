#ifndef _RANK_POCKET_H_
#define _RANK_POCKET_H_

#include "libgv/libgv.h"
#include "libdg/libdg.h"

/* One animated panel of the pocket-station screens.  Panels form a doubly
   linked list (newest first) and own a buffer of `n_prims` POLY_FT4
   (gt4 == 0) or POLY_GT4 (gt4 != 0) packets that are copied into the
   overlay's DG_PRIM every frame. */
typedef struct PocketElem PocketElem;
typedef void ( *PocketElemFn )( void *work, PocketElem *elem );

struct PocketElem
{
    PocketElem  *prev;      /* 0x00 */
    PocketElem  *next;      /* 0x04 */
    PocketElemFn func;      /* 0x08 */
    short        time;      /* 0x0C frames since the current state started */
    short        age;       /* 0x0E frames since the panel was activated */
    u_short      n_prims;   /* 0x10 */
    u_char       gt4;       /* 0x12 */
    u_char       sort_on;   /* 0x13 use sort_z as the packet z */
    int          state;     /* 0x14 */
    int          field_18;  /* 0x18 */
    u_char       sort_z;    /* 0x1C */
    u_char       pad_1D;
    u_short      input;     /* 0x1E latched pad events (1 ok, 2 cancel, 4 ...) */
    void        *prims;     /* 0x20 */
    u_short      id;        /* 0x24 */
    u_short      active;    /* 0x26 */
    int          sel;       /* 0x28 */
};

typedef struct PocketUpdate
{
    u_short id;
    u_short active;
} PocketUpdate;

#endif /* _RANK_POCKET_H_ */
