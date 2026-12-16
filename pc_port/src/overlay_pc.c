/*
 * overlay_pc.c - stage overlay selection.
 *
 * On PSX a stage overlay (<stage>.bin) is copied to the overlay base and the
 * game finds its actors through the CHARA table at its start. The PC build
 * links every overlay (gen/overlay_registry.c); selecting one makes
 * GM_GetCharaID search that overlay's compiled table.
 */
#include <stddef.h>
#include <string.h>
#include "mgs_log.h"
#include "mgs_pc.h"

typedef struct
{
    const char *name;
    int         strcode;
    void       *charas;
} MgsOverlay;

extern const MgsOverlay mgs_overlays[];
extern const int        mgs_overlay_count;

static const int s_empty[2] = { 0, 0 };
static void *s_current = (void *)s_empty;

/* GV_StrCode() as used for stage file ids (libgv/strcode.c). */
static int strcode(const char *s)
{
    unsigned int id = 0;
    unsigned char c;
    while ((c = (unsigned char)*s++) != 0)
    {
        id = (id << 5 | id >> 11);
        id += c;
        id &= 0xFFFF;
    }
    return (int)id;
}

/* A chara table entry: { class id, constructor } (game/chara.h CHARA). */
typedef struct
{
    unsigned short id;
    void          *func;
} PcChara;

/* Replace the raw PSX addresses left in a stage's chara table with the
   overlay's native functions. Idempotent. */
static void fix_chara_table(const char *name, PcChara *table)
{
    const MgsCharaFixupSet *set;
    const MgsCharaFixup    *fix;

    for (set = mgs_chara_fixups; set->name; set++)
    {
        if (!strcmp(set->name, name))
        {
            break;
        }
    }
    for (; table->func != NULL; table++)
    {
        unsigned int addr = (unsigned int)table->func;
        if (addr < 0x80000000u)
        {
            continue;
        }
        for (fix = set->name ? set->fixups : NULL; fix && fix->func; fix++)
        {
            if (fix->id == table->id && fix->psx_addr == addr)
            {
                table->func = fix->func;
                break;
            }
        }
        if ((unsigned int)table->func >= 0x80000000u)
        {
            MGS_WARN("stage '%s': chara %04x still at PSX address %08x", name, table->id, addr);
        }
    }
}

/* Overlays are linked in statically, so their data is patched once. */
void mgs_pc_apply_data_fixups(void)
{
    const MgsDataFixup *fix;

    for (fix = mgs_data_fixups; fix->word; fix++)
    {
        *(void **)fix->word = fix->value;
    }
}

void mgs_pc_overlay_select(int id)
{
    int i;
    MGS_LOG("overlay_select id=%04x", id & 0xFFFF);
    for (i = 0; i < mgs_overlay_count; i++)
    {
        int code = mgs_overlays[i].strcode ? mgs_overlays[i].strcode : strcode(mgs_overlays[i].name);
        /* the loader receives GV_CacheID(name, ext) = ((ext-'a')<<16)|strcode */
        if ((code & 0xFFFF) == (id & 0xFFFF))
        {
            s_current = mgs_overlays[i].charas;
            fix_chara_table(mgs_overlays[i].name, (PcChara *)s_current);
            MGS_LOG("overlay '%s' selected", mgs_overlays[i].name);
            return;
        }
    }
    MGS_WARN("no PC overlay for stage binary id %04x", id);
    s_current = (void *)s_empty;
}

void mgs_pc_overlay_reset(void)
{
    s_current = (void *)s_empty;
}

void *mgs_pc_overlay_charas(void)
{
    return s_current;
}
