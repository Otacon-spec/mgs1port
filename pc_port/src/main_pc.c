/*
 * main_pc.c - Metal Gear Solid PC port entry point (after sh1pc's main_pc.c).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "mgs_log.h"
#include "mgs_pc.h"
#include "psx_memory.h"
#ifdef MGS_PC_HD_MODELS
#include "hd_models.h"
#endif

#include <PsyX/PsyX_public.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

extern int mgs_game_main(void); /* source/main/main.c main() */
extern void PsyX_CDFS_Init(const char *imageFileName, int track, int sectorSize);
extern void GR_SetPsxDisplayBuffers(int x0, int y0, int x1, int y1, int w, int h);
extern float g_PsyX_FogStrength;
extern int   g_PsxUsePgxp;
extern int   g_cfg_pgxpZBuffer;
extern int   g_PcWidescreenMode;
extern int   g_PcMenuPillarbox;
extern int   g_PcHorPlusEnabled;
extern float g_cfg_brightness;

extern const char *g_mgs_warp_stage;
extern int         g_mgs_warp_frame;
extern const char *g_mgs_warp2_stage;
extern int         g_mgs_warp2_frame;
extern int         g_mgs_debug_movie;
extern int         g_mgs_debug_pos;
extern int         g_mgs_debug_god;
extern int         g_mgs_debug_stealth;

/* 1: play streamed audio (demo soundtracks, voices, Codec) through the sound
   driver; 0 (-stream 0): skip it, as the port did before the SPU interrupt was
   emulated. Streaming rewrites sound RAM under playing voices, so it needs the
   software SPU. */
int mgs_pc_stream_audio = 1;

/* 0 (-spu 0): PsyCross per-voice OpenAL backend, 1-3: its software SPU. */
static int         s_spu_renderer = 1;
extern int PsyX_SPUAL_ConfigureRenderer(int renderer, int idealClip, int referenceClip, int referenceDither);

static const char *s_disc = "/disc/mgs1.bin";

/*
 * Memory cards. PsyCross emulates the BIOS card calls on gamedata/save/N.MCD
 * (a standard 128 KB card image) but does not create "gamedata". In the
 * browser that directory is kept in IndexedDB so saves survive a reload.
 */
#ifdef __EMSCRIPTEN__
static volatile int s_saves_ready;

EMSCRIPTEN_KEEPALIVE void mgs_pc_saves_loaded(void)
{
    s_saves_ready = 1;
}

void mgs_pc_saves_flush(void)
{
    EM_ASM({
        if (!Module.mgsSyncing) {
            Module.mgsSyncing = true;
            FS.syncfs(false, function (err) { Module.mgsSyncing = false; });
        }
    });
}
#else
void mgs_pc_saves_flush(void)
{
}
#endif

static void mgs_pc_saves_init(void)
{
#ifdef __EMSCRIPTEN__
    EM_ASM({
        try { FS.mkdir('/gamedata'); } catch (e) {}
        try { FS.mount(IDBFS, {}, '/gamedata'); } catch (e) { console.warn('IDBFS mount failed: ' + e); }
        FS.syncfs(true, function (err) {
            if (err) console.warn('save load failed: ' + err);
            try { FS.mkdir('/gamedata/save'); } catch (e) {}
            Module._mgs_pc_saves_loaded();
        });
    });
    while (!s_saves_ready)
    {
        emscripten_sleep(10);
    }
#else
    mkdir("gamedata", 0755);
    mkdir("gamedata/save", 0755);
#endif
}

int main(int argc, char **argv)
{
    int i;

    setvbuf(stdout, NULL, _IONBF, 0);
    int win_w = 0, win_h = 0;
    int tex_filter = 0;
    int psx_dither = 0;
    int post_fx = 0;
    int bright_pct = 100;
    int use_pgxp = 1;
    int use_wide = 1;
#ifdef MGS_PC_HD_MODELS
    const char *hd_dir = "/hd_models";
    int use_hd = 0;
#endif
    for (i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-disc") && i + 1 < argc)
        {
            s_disc = argv[++i];
        }
        else if (!strcmp(argv[i], "-res") && i + 1 < argc)
        {
            sscanf(argv[++i], "%dx%d", &win_w, &win_h);
        }
        else if (!strcmp(argv[i], "-filter") && i + 1 < argc)
        {
            tex_filter = atoi(argv[++i]);
        }
        else if (!strcmp(argv[i], "-dither") && i + 1 < argc)
        {
            psx_dither = atoi(argv[++i]);
        }
        else if (!strcmp(argv[i], "-post") && i + 1 < argc)
        {
            post_fx = atoi(argv[++i]);
        }
        else if (!strcmp(argv[i], "-bright") && i + 1 < argc)
        {
            bright_pct = atoi(argv[++i]);
        }
        else if (!strcmp(argv[i], "-pgxp") && i + 1 < argc)
        {
            use_pgxp = atoi(argv[++i]);
        }
        else if (!strcmp(argv[i], "-wide") && i + 1 < argc)
        {
            use_wide = atoi(argv[++i]);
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
        else if (!strcmp(argv[i], "-movie") && i + 1 < argc)
        {
            g_mgs_debug_movie = (int)strtol(argv[++i], NULL, 0);
        }
        else if (!strcmp(argv[i], "-pos"))
        {
            g_mgs_debug_pos = 1;
        }
        else if (!strcmp(argv[i], "-god"))
        {
            g_mgs_debug_god = 1;
            g_mgs_debug_stealth = 1;
        }
        else if (!strcmp(argv[i], "-warp2") && i + 1 < argc)
        {
            g_mgs_warp2_stage = argv[++i];
        }
        else if (!strcmp(argv[i], "-warp2-frame") && i + 1 < argc)
        {
            g_mgs_warp2_frame = atoi(argv[++i]);
        }
        else if (!strcmp(argv[i], "-warp-frame") && i + 1 < argc)
        {
            g_mgs_warp_frame = atoi(argv[++i]);
        }
#ifdef MGS_PC_HD_MODELS
        else if (!strcmp(argv[i], "-hd-models") && i + 1 < argc)
        {
            hd_dir = argv[++i];
            use_hd = 1;
        }
        else if (!strcmp(argv[i], "-hd") && i + 1 < argc)
        {
            use_hd = atoi(argv[++i]);
        }
#endif
    }

    if (win_w <= 0 || win_h <= 0)
    {
        win_w = 1280;
        win_h = use_wide ? 720 : 960;
    }

    MGS_LOG("Metal Gear Solid - PC port (decomp + PsyCross), disc '%s' (%dx%d wide=%d filter=%d pgxp=%d)",
            s_disc, win_w, win_h, use_wide, tex_filter, use_pgxp);
    PsxMemory_Init();
    mgs_pc_apply_data_fixups();

    g_cfg_textureFilter = tex_filter;
    g_cfg_bilinearFiltering = tex_filter ? 1 : 0;
    g_cfg_psxDither = psx_dither ? 1 : 0;
    g_cfg_postProcess = (post_fx >= 0 && post_fx <= 8) ? post_fx : 0;
    if (bright_pct >= 50 && bright_pct <= 200)
    {
        g_cfg_brightness = (float)bright_pct / 100.0f;
    }
    g_PsxUsePgxp = use_pgxp;
    /* Keep PSX OT painter's order so 2D cinema bars, HUD, and transparent water
     * are never overwritten by 3D geometry in the hardware Z-buffer. */
    g_cfg_pgxpZBuffer = 0;
    g_PcWidescreenMode = use_wide ? 1 : 0;
    g_PcMenuPillarbox = 1;
    g_PcHorPlusEnabled = 0;
    /* Disable PsyCross's Silent Hill per-vertex fog hack: PsyCross reads
     * POLY_GT4 p1/p2/p3 as fog density, while MGS writes the GPU code byte
     * (0x3C) into p1/p2/p3 via LCOPY2 and leaves pad2=0, darkening corners
     * 1..3 of every quad by ~47% and producing quilted shading artifacts. */
    g_PsyX_FogStrength = 0.0f;

    PsyX_Initialise("Metal Gear Solid", win_w, win_h, 0);
    /* Register MGS's horizontal PSX display buffers ((0,0) and (320,0), 320x224)
     * so PsyCross's GR_StoreFrameBufferPsx packs rendered frames back into VRAM
     * for Stealth Camo refraction (kogaku2.c), underwater distortion (wt_view.c),
     * motion blur (blur.c / blurpure.c), and Codec background tint (radio.c). */
    GR_SetPsxDisplayBuffers(0, 0, 320, 0, 320, 224);
#ifdef MGS_PC_HD_MODELS
    mgs_hd_init(hd_dir, use_hd);
#endif
    PsyX_CDFS_Init(s_disc, 0, 0);
    mgs_cd_open(s_disc);
    mgs_cd_open_other("/disc/other.bin");

    if (s_spu_renderer && !PsyX_SPUAL_ConfigureRenderer(s_spu_renderer, 0, 0, 0))
    {
        MGS_WARN("software SPU renderer %d not available", s_spu_renderer);
        s_spu_renderer = 0;
    }
    if (!s_spu_renderer)
    {
        mgs_pc_stream_audio = 0;
    }
    mgs_pc_saves_init();
    MGS_LOG("entering game main()");
    mgs_game_main();
    MGS_WARN("game main() returned");
    return 0;
}
