/*
 * main_pc.c - Metal Gear Solid PC port entry point (after sh1pc's main_pc.c).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mgs_log.h"
#include "mgs_pc.h"
#include "psx_memory.h"

#include <PsyX/PsyX_public.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

extern int mgs_game_main(void); /* source/main/main.c main() */
extern void PsyX_CDFS_Init(const char *imageFileName, int track, int sectorSize);

extern const char *g_mgs_warp_stage;
extern int         g_mgs_warp_frame;

static const char *s_disc = "/disc/mgs1.bin";

int main(int argc, char **argv)
{
    int i;

    setvbuf(stdout, NULL, _IONBF, 0);
    for (i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-disc") && i + 1 < argc)
        {
            s_disc = argv[++i];
        }
        else if (!strcmp(argv[i], "-warp") && i + 1 < argc)
        {
            g_mgs_warp_stage = argv[++i];
        }
        else if (!strcmp(argv[i], "-warp-frame") && i + 1 < argc)
        {
            g_mgs_warp_frame = atoi(argv[++i]);
        }
    }

    MGS_LOG("Metal Gear Solid - PC port (decomp + PsyCross), disc '%s'", s_disc);
    PsxMemory_Init();

    PsyX_Initialise("Metal Gear Solid", 640, 480, 0);
    PsyX_CDFS_Init(s_disc, 0, 0);
    mgs_cd_open(s_disc);

    MGS_LOG("entering game main()");
    mgs_game_main();
    MGS_WARN("game main() returned");
    return 0;
}
