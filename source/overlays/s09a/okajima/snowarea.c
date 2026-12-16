#include <stdlib.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "strcode.h"

/*---------------------------------------------------------------------------*/

#define EXEC_LEVEL GV_ACTOR_USER

typedef struct _SnowEntry
{
    SVECTOR  pos;
    SVECTOR  f8;
    SVECTOR  rot;
    SVECTOR  f18;
    DG_PRIM *prim;
    SVECTOR  vecs[32];
} SnowEntry;

typedef struct _Work
{
    GV_ACT    actor;
    SVECTOR   min;
    SVECTOR   max;
    SVECTOR   f30;
    SVECTOR   f38;
    int       n_entries;
    int       f44;
    SnowEntry entries[32];
    int       colors[32];
    int       f2548;
    GV_MSG   *msgs;
} Work;

/*---------------------------------------------------------------------------*/

static RECT    snow_rect_800C386C = {0, 0, 2, 2};




static void Snow_800C5260(int *colors, int n_colors)
{
    TILE tile;
    int  color;
    int  shade;

    setTile(&tile);
    color = LLOAD(&tile.r0) & RGBA_A_MASK;

    while (--n_colors >= 0)
    {
        shade = GV_RandU(64) + 192;
        *colors++ = color | shade / 2 | (shade / 2) << 8 | shade << 16;
    }
}

static void Snow_800C52F0(TILE *packs1, TILE *packs2, int n_packs, int *colors)
{
    int rnd;

    while (--n_packs >= 0)
    {
        rnd = GV_RandU(2) + 1;

        setTile(packs1);
        LSTORE(*colors, &packs1->r0);
        setWH(packs1, rnd, rnd);

        setTile(packs2);
        LSTORE(*colors, &packs2->r0);
        setWH(packs2, rnd, rnd);

        packs1++;
        packs2++;
        colors++;
    }
}

static void Snow_800C53A0(SVECTOR *dst, int x0, int x1, int y0, int y1, int z0, int z1)
{
    dst->vx = ((rand() & 0xFF) * (x1 - x0)) / 256 + x0;
    dst->vy = ((rand() & 0xFF) * (y1 - y0)) / 256 + y0;
    dst->vz = ((rand() & 0xFF) * (z1 - z0)) / 256 + z0;
}

static void Snow_800C547C(SVECTOR *dst, SVECTOR *src, SVECTOR *scale)
{
    dst->vx = src->vx + ((rand() & 0xFF) * scale->vx) / 256;
    dst->vy = src->vy + ((rand() & 0xFF) * scale->vy) / 256;
    dst->vz = src->vz + ((rand() & 0xFF) * scale->vz) / 256;
}

static void Snow_800C5544(Work *work, SnowEntry *entry, int arg2)
{
    SVECTOR *vec;
    int i;
    Snow_800C53A0(&entry->pos, work->min.vx, work->max.vx, work->min.vy, work->max.vy, work->min.vz, work->max.vz);
    if (arg2 != 0)
    {
        entry->pos.vy = work->max.vy - GV_RandU(256);
    }
    Snow_800C53A0(&entry->f18, -8, 8, -8, 8, -8, 8);
    entry->rot = DG_ZeroVector;
    Snow_800C547C(&entry->f8, &work->f30, &work->f38);
    GV_AddVec3(&work->f30, &work->f38, &entry->f8);
    vec = entry->vecs;
    for (i = 32; i > 0; i--)
    {
        Snow_800C53A0(vec, -1500, 1500, -1500, 1500, -1500, 1500);
        vec++;
    }
}


static void Snow_800C592C(Work *work)
{
    int     n_msgs;
    GV_MSG *msg;

    n_msgs = GV_ReceiveMessage(GV_StrCode("雪"), &work->msgs);
    if (n_msgs <= 0)
    {
        return;
    }

    msg = work->msgs;
    while (--n_msgs >= 0)
    {
        switch (msg->message[0])
        {
        case HASH_ON:
            work->f2548 = 1;
            break;

        case HASH_OFF:
            work->f2548 = 0;
            break;

        }

        msg++;
    }
}

static int Snow_800C59C8(Work *work, SnowEntry *entry)
{
    if (entry->pos.vy < work->min.vy - 1000 || entry->pos.vy > work->max.vy + 1000)
    {
        Snow_800C5544(work, entry, 1);
        return 1;
    }
    return 0;
}


static void Act(Work *work)
{
    SnowEntry *entry;
    int        n_entries;

    entry = work->entries;

    Snow_800C592C(work);

    n_entries = work->n_entries;

    while (n_entries > 0)
    {
        if (work->f2548 == 0)
        {
            DG_InvisiblePrim(entry->prim);
            entry++;
        }
        else
        {
            DG_VisiblePrim(entry->prim);

            if (!Snow_800C59C8(work, entry))
            {
                entry->pos.vy += GV_RandS(2);
                GV_AddVec3(&entry->pos, &entry->f8, &entry->pos);
                GV_AddVec3(&entry->rot, &entry->f18, &entry->rot);
            }

            DG_SetPos2(&entry->pos, &entry->rot);

            DG_PutPrim(entry->prim);
            entry++;
        }

        n_entries--;
    }
}

static void Die(Work *work)
{
    int        n_entries;
    SnowEntry *entry;

    n_entries = work->n_entries;
    entry = work->entries;

    while (n_entries > 0)
    {
        GM_FreePrim(entry->prim);

        n_entries--;
        entry++;
    }
}

static void GetOptions(Work *work)
{
    char *opt;
    int n_entries;
    int x, y, z;
    int var_a2;

    work->n_entries = 32;

    opt = GCL_GetOption('l');
    if (opt != NULL)
    {
        GCL_StrToSV(opt, (short *)&work->min);
    }

    opt = GCL_GetOption('h');
    if (opt != NULL)
    {
        GCL_StrToSV(opt, (short *)&work->max);
    }

    opt = GCL_GetOption('s');
    if (opt != NULL)
    {
        GCL_StrToSV(opt, (short *)&work->f30);
    }

    opt = GCL_GetOption('w');
    if (opt != NULL)
    {
        GCL_StrToSV(opt, (short *)&work->f38);
    }

    opt = GCL_GetOption('n');
    if (opt != NULL)
    {
        n_entries = GCL_StrToInt(opt);

        if (n_entries <= 0)
        {
            n_entries = 1;
        }

        if (n_entries > 1024)
        {
            n_entries = 1024;
        }

        work->n_entries = (n_entries + 31) / 32;
    }

    x = work->f30.vx;
    y = work->f30.vy;
    z = work->f30.vz;

    if (x < 0)
    {
        x = -x;
    }

    if (y < 0)
    {
        y = -y;
    }

    if (z < 0)
    {
        z = -z;
    }

    var_a2 = 2;
    if (x >= y)
    {
        if (x >= z)
        {
            var_a2 = 0;
            z = x;
        }
    }
    else if (y >= z)
    {
        var_a2 = 1;
        z = y;
    }

    work->f44 = var_a2 * 2 + (z > 0);
}

static int GetResources(Work *work, int map)
{
    SnowEntry *entry;
    int        n_entries;
    DG_PRIM   *prim;

    GM_CurrentMap = map;

    Snow_800C5260(work->colors, 32);

    entry = work->entries;
    for (n_entries = work->n_entries; n_entries > 0; n_entries--)
    {
        prim = GM_MakePrim(DG_PRIM_RECTANGLE | DG_PRIM_TILE, 32, entry->vecs, &snow_rect_800C386C);
        entry->prim = prim;
        if (prim == NULL)
        {
            return -1;
        }

        Snow_800C52F0(prim->packs[0], prim->packs[1], 32, work->colors);
        Snow_800C5544(work, entry, 0);

        entry++;
    }

    work->f2548 = 1;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewSnowArea(int name, int where, int argc, char **argv)
{
    Work *work;

    work = GV_NewActor(EXEC_LEVEL, sizeof(Work));
    if (work != NULL)
    {
        GetOptions(work);

        GV_SetNamedActor(&work->actor, Act, Die, "snowarea.c");

        if (GetResources(work, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }

    return (void *)work;
}
