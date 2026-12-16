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

/* 1: play streamed audio (demo soundtracks, voices, Codec) through the sound
   driver; 0 (-stream 0): skip it, as the port did before the SPU interrupt was
   emulated. Streaming rewrites sound RAM under playing voices, so it needs the
   software SPU. */
int mgs_pc_stream_audio = 1;

/* 0 (-spu 0): PsyCross per-voice OpenAL backend, 1-3: its software SPU. */
static int         s_spu_renderer = 1;
extern int PsyX_SPUAL_ConfigureRenderer(int renderer, int idealClip, int referenceClip, int referenceDither);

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
        else if (!strcmp(argv[i], "-spu") && i + 1 < argc)
        {
            s_spu_renderer = atoi(argv[++i]);
        }
        else if (!strcmp(argv[i], "-stream") && i + 1 < argc)
        {
            mgs_pc_stream_audio = atoi(argv[++i]);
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

    if (s_spu_renderer && !PsyX_SPUAL_ConfigureRenderer(s_spu_renderer, 0, 0, 0))
    {
        MGS_WARN("software SPU renderer %d not available", s_spu_renderer);
        s_spu_renderer = 0;
    }
    if (!s_spu_renderer)
    {
        mgs_pc_stream_audio = 0;
    }
    MGS_LOG("entering game main()");
    mgs_game_main();
    MGS_WARN("game main() returned");
    return 0;
}
