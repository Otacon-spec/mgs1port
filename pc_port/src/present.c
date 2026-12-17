/* present.c - frame presentation for the PC port. */
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "mgs_pc.h"
#include "linkvar.h"
#include "sound/g_sound.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include <PsyX/PsyX_public.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

extern int  DrawSync(int mode);
extern void PsyX_EndScene(void);
extern void mgs_pc_fmv_draw(void);
extern int  g_GPUDisabledState;
extern DISPENV activeDispEnv;
extern DRAWENV activeDrawEnv;
extern int  g_PcHorPlusEnabled;
extern int  g_PcWidescreenMode;
extern int  g_PsxUsePgxp;
extern int  g_cfg_textureFilter;
extern int  g_cfg_bilinearFiltering;
extern int  g_cfg_psxDither;
extern int  g_cfg_postProcess;
extern float g_cfg_brightness;
extern DG_CHANL DG_Chanls[3];

int g_mgs_presented;

/* Debug stage warp (-warp STAGE [-warp-frame N]): once N frames have been
   presented, request a load of STAGE, the way the GCL "load" command does.
   Lets the smoke test reach stages without playing up to them. */
const char *g_mgs_warp_stage;
int         g_mgs_warp_frame = 2400;

extern int GM_LoadRequest;
extern int GV_PauseLevel;
extern int GM_SetArea(int stage_id, char *stage_name);
extern int GV_StrCode(const char *string);
extern void mgs_pc_set_stage_flags(int code);

/* Debug: -movie ID plays that FMV (an id from the disc's movie table) 240
   frames after the warp, through the warped stage's movie chara (only the
   stages whose overlay links game/movie.c have one, e.g. s04c). */
int g_mgs_debug_movie = -1;
extern void *GM_GetCharaID(int chara_id);
extern void *FS_GetMovieInfo(unsigned int id);

static void mgs_pc_debug_movie(void)
{
    void *(*new_movie)(unsigned int);
    int   i;

    if (g_mgs_debug_movie < 0 || g_mgs_presented != g_mgs_warp_frame + 240)
    {
        return;
    }
    printf("[MGS] movie ids on this disc:");
    for (i = 0; i < 0x10000; i++)
    {
        if (FS_GetMovieInfo((unsigned int)i))
        {
            printf(" %d", i);
        }
    }
    printf("\n");
    new_movie = (void *(*)(unsigned int))GM_GetCharaID(0x3453); /* CHARA_MOVIE */
    printf("[MGS] debug movie %d (%s)\n", g_mgs_debug_movie, new_movie ? "playing" : "this stage has no movie chara");
    if (new_movie)
    {
        new_movie((unsigned int)g_mgs_debug_movie);
    }
    g_mgs_debug_movie = -1;
}

/* A second warp: -warp2 STAGE -warp2-frame N. */
const char *g_mgs_warp2_stage;
int         g_mgs_warp2_frame = 2600;

/* Live Dev Menu warp request (triggered from shell.html Dev panel). */
static char s_dev_warp_buf[32];
static volatile int s_dev_warp_pending;

EMSCRIPTEN_KEEPALIVE void mgs_pc_dev_warp(const char *stage)
{
    if (!stage || !stage[0]) return;
    strncpy(s_dev_warp_buf, stage, sizeof(s_dev_warp_buf) - 1);
    s_dev_warp_buf[sizeof(s_dev_warp_buf) - 1] = '\0';
    s_dev_warp_pending = 1;
}

/* Optional QoL mod: Skip Konami/KCEJ startup logos on boot (off by default). */
int g_mgs_pc_skip_logos = 0;

EMSCRIPTEN_KEEPALIVE void mgs_pc_set_skip_logos(int enabled)
{
    g_mgs_pc_skip_logos = enabled ? 1 : 0;
}

/* Optional QoL mod: Quick-Swap owned weapons (kind=0) or items (kind=1)
 * without opening the inventory menu. dir is +1 (next) or -1 (prev). */
extern int   GM_GameStatus;
extern void *GM_PlayerControl;
extern int   menu_weapon_isWeaponDisabled_8003DF30(int weaponId);
extern void  GM_SeSet2(int x, int vol, int se_id);

EMSCRIPTEN_KEEPALIVE void mgs_pc_quick_swap(int kind, int dir)
{
    int step = (dir < 0) ? -1 : 1;
    int cur, next, tries;

    /* Only allow during active gameplay (not title, codec, demo, or pause). */
    if (!GM_PlayerControl || GV_PauseLevel != 0)
        return;
    if (GM_GameStatus & (0x08000000 | 0x04000000 | 0x02000000 | 0x01000000))
        return;

    if (kind == 0)
    {
        /* Weapons: -1 (None) .. WP_Max-1 */
        cur = GM_CurrentWeaponId;
        if (cur < -1 || cur >= WP_Max) cur = -1;
        next = cur;
        for (tries = 0; tries < WP_Max + 1; tries++)
        {
            next += step;
            if (next >= WP_Max) next = -1;
            else if (next < -1) next = WP_Max - 1;
            if (next == -1 || (GM_Weapons[next] >= 0 && !menu_weapon_isWeaponDisabled_8003DF30(next)))
            {
                if (next != cur)
                {
                    GM_CurrentWeaponId = (short)next;
                    GM_SeSet2(0, 63, SE_ITEM_CURSOR);
                }
                return;
            }
        }
    }
    else
    {
        /* Items: -1 (None) .. IT_Max-1 */
        cur = GM_CurrentItemId;
        if (cur < -1 || cur >= IT_Max) cur = -1;
        next = cur;
        for (tries = 0; tries < IT_Max + 1; tries++)
        {
            next += step;
            if (next >= IT_Max) next = -1;
            else if (next < -1) next = IT_Max - 1;
            if (next == -1 || GM_Items[next] > 0)
            {
                if (next != cur)
                {
                    GM_CurrentItemId = (short)next;
                    GM_SeSet2(0, 63, SE_ITEM_CURSOR);
                }
                return;
            }
        }
    }
}

/* Optional QoL mod: 3rd-person Free Orbit Camera (off by default).
 * Driven by right-stick or mouse drag + wheel; auto-yields during cutscenes,
 * Codec, pause, and first-person view. */
static int g_mgs_pc_freecam = 0;
static int g_fc_yaw   = 2048; /* PS1 4096-unit angle */
static int g_fc_pitch = 420;  /* ~37 deg downward */
static int g_fc_dist  = 5200; /* world units */

EMSCRIPTEN_KEEPALIVE void mgs_pc_set_freecam(int enabled)
{
    g_mgs_pc_freecam = enabled ? 1 : 0;
    printf("[MGS] opt freecam=%d\n", g_mgs_pc_freecam);
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_freecam_reset(void)
{
    g_fc_yaw   = 2048;
    g_fc_pitch = 420;
    g_fc_dist  = 5200;
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_freecam_input(int dyaw, int dpitch, int ddist)
{
    g_fc_yaw = (g_fc_yaw + dyaw) & 4095;
    g_fc_pitch += dpitch;
    if (g_fc_pitch < 48)   g_fc_pitch = 48;
    if (g_fc_pitch > 960)  g_fc_pitch = 960;
    g_fc_dist += ddist;
    if (g_fc_dist < 1800)  g_fc_dist = 1800;
    if (g_fc_dist > 12000) g_fc_dist = 12000;
}

int mgs_pc_freecam_apply(SVECTOR *eye_out, SVECTOR *target_out,
                         const SVECTOR *snake_target, int first_person)
{
    SVECTOR rot, offset;
    int ex, ey, ez;

    if (!g_mgs_pc_freecam || first_person != 0)
        return 0;
    if (!GM_PlayerControl || GV_PauseLevel != 0)
        return 0;
    if (GM_GameStatus & (0x08000000 | 0x04000000 | 0x02000000 | 0x01000000))
        return 0;

    rot.vx = (short)g_fc_pitch;
    rot.vy = (short)g_fc_yaw;
    rot.vz = 0;
    rot.pad = 0;
    GV_DirVec3(&rot, g_fc_dist, &offset);

    *target_out = *snake_target;
    ex = (int)snake_target->vx - (int)offset.vx;
    ey = (int)snake_target->vy - (int)offset.vy;
    ez = (int)snake_target->vz - (int)offset.vz;
    if (ex > 32767) ex = 32767; else if (ex < -32768) ex = -32768;
    if (ey > 32767) ey = 32767; else if (ey < -32768) ey = -32768;
    if (ez > 32767) ez = 32767; else if (ez < -32768) ez = -32768;
    eye_out->vx = (short)ex;
    eye_out->vy = (short)ey;
    eye_out->vz = (short)ez;
    eye_out->pad = 0;
    return 1;
}

static void mgs_pc_debug_warp(void)
{
    int code;

    const char *stage = NULL;

    if (s_dev_warp_pending)
    {
        if (GV_PauseLevel != 0)
        {
            return; /* wait until Codec / pause menu closes so radio task isn't killed mid-call */
        }
        /* Don't warp from boot/title/opening before New Game initializes resident gameplay memory. */
        if (GM_CurrentStageFlag == 0 ||
            GM_CurrentStageFlag == GV_StrCode("init") ||
            GM_CurrentStageFlag == GV_StrCode("opening") ||
            GM_CurrentStageFlag == GV_StrCode("title") ||
            GM_CurrentStageFlag == GV_StrCode("abst"))
        {
            return;
        }
        s_dev_warp_pending = 0;
        stage = s_dev_warp_buf;
    }
    else if (g_mgs_warp_stage && g_mgs_presented >= g_mgs_warp_frame)
    {
        if (GV_PauseLevel != 0)
        {
            return;
        }
        stage = g_mgs_warp_stage;
        g_mgs_warp_stage = NULL;
    }
    else if (g_mgs_warp2_stage && g_mgs_presented >= g_mgs_warp2_frame)
    {
        if (GV_PauseLevel != 0)
        {
            return;
        }
        stage = g_mgs_warp2_stage; /* e.g. after "-warp change" put disc 2 in */
        g_mgs_warp2_stage = NULL;
    }
    if (!stage)
    {
        return;
    }
    code = GV_StrCode(stage);
    mgs_pc_set_stage_flags(code);
    GM_SetArea(code, (char *)stage);
    GM_LoadRequest = 1;
    printf("[MGS] debug warp to stage '%s'\n", stage);
}

/* Debug: -pos logs the player's position twice a second (for scripted runs). */
int g_mgs_debug_pos;
extern SVECTOR GM_PlayerPosition;

/* Debug: -god keeps the life bar full (and with CLI -god also stealth on,
   so a scripted run gets past the guards). From the Dev Menu, God HP and
   Stealth Camo are toggled independently. */
int g_mgs_debug_god;
int g_mgs_debug_stealth;
extern short linkvarbuf[];

EMSCRIPTEN_KEEPALIVE void mgs_pc_dev_set_god(int on)
{
    g_mgs_debug_god = on ? 1 : 0;
    printf("[MGS] Dev God Mode (HP): %s\n", g_mgs_debug_god ? "ON" : "OFF");
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_dev_set_stealth(int on)
{
    g_mgs_debug_stealth = on ? 1 : 0;
    if (!g_mgs_debug_stealth && linkvarbuf[15] == 10)
    {
        linkvarbuf[15] = -1; /* unequip IT_Stealth so Snake is visible again */
    }
    printf("[MGS] Dev Stealth Camo: %s\n", g_mgs_debug_stealth ? "ON" : "OFF");
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_set_filter(int mode)
{
    g_cfg_textureFilter = mode > 0 ? mode : 0;
    g_cfg_bilinearFiltering = mode > 0 ? 1 : 0;
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_set_dither(int on)
{
    g_cfg_psxDither = on ? 1 : 0;
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_set_post(int mode)
{
    g_cfg_postProcess = (mode >= 0 && mode <= 8) ? mode : 0;
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_set_brightness(int pct)
{
    if (pct >= 50 && pct <= 200)
    {
        g_cfg_brightness = (float)pct / 100.0f;
    }
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_set_pgxp(int on)
{
    g_PsxUsePgxp = on ? 1 : 0;
}

/* Live keyboard remapping from shell.html Quick Options (SDL2 scancodes). */
EMSCRIPTEN_KEEPALIVE void mgs_pc_set_keybind(int slot, int scancode)
{
    switch (slot)
    {
    case 0:  g_cfg_keyboardMapping.kc_dpad_up    = scancode; break;
    case 1:  g_cfg_keyboardMapping.kc_dpad_down  = scancode; break;
    case 2:  g_cfg_keyboardMapping.kc_dpad_left  = scancode; break;
    case 3:  g_cfg_keyboardMapping.kc_dpad_right = scancode; break;
    case 4:  g_cfg_keyboardMapping.kc_circle     = scancode; break;
    case 5:  g_cfg_keyboardMapping.kc_cross      = scancode; break;
    case 6:  g_cfg_keyboardMapping.kc_square     = scancode; break;
    case 7:  g_cfg_keyboardMapping.kc_triangle   = scancode; break;
    case 8:  g_cfg_keyboardMapping.kc_l1         = scancode; break;
    case 9:  g_cfg_keyboardMapping.kc_r1         = scancode; break;
    case 10: g_cfg_keyboardMapping.kc_l2         = scancode; break;
    case 11: g_cfg_keyboardMapping.kc_r2         = scancode; break;
    case 12: g_cfg_keyboardMapping.kc_start      = scancode; break;
    case 13: g_cfg_keyboardMapping.kc_select     = scancode; break;
    default: break;
    }
}

/* On PS1, DrawOTag in DG_SwapFrame starts an async GPU DMA while kogaku2.c
 * runs at GV_ACTOR_MANAGER and patches packs[1 - GV_Clock] in CPU RAM right
 * before the GPU reaches Snake's OT buckets. On PC, DrawOTag parses the whole
 * OT synchronously inside DG_SwapFrame, BEFORE GV_ACTOR_MANAGER runs! Keep a
 * tiny table of live kogaku2 actors and invoke their act() callback right
 * before DrawOTag so packs[1 - GV_Clock] gets its 16-bit display-buffer tpage
 * and refracted screen-space UVs in time for DrawOTag. */
static GV_ACT *s_kogaku_acts[8];
static int     s_in_pre_draw;
static int     s_pre_draw_which;

int mgs_pc_in_pre_draw(void)
{
    return s_in_pre_draw;
}

int mgs_pc_pre_draw_which(void)
{
    return s_pre_draw_which;
}

void mgs_pc_kogaku_register(GV_ACT *act)
{
    int i;
    for (i = 0; i < 8; i++)
    {
        if (s_kogaku_acts[i] == act) return;
    }
    for (i = 0; i < 8; i++)
    {
        if (!s_kogaku_acts[i])
        {
            s_kogaku_acts[i] = act;
            return;
        }
    }
}

void mgs_pc_kogaku_unregister(GV_ACT *act)
{
    int i;
    for (i = 0; i < 8; i++)
    {
        if (s_kogaku_acts[i] == act)
        {
            s_kogaku_acts[i] = NULL;
        }
    }
}

void mgs_pc_kogaku_clear_all(void)
{
    memset(s_kogaku_acts, 0, sizeof(s_kogaku_acts));
}

void mgs_pc_kogaku_pre_draw(int which)
{
    int i;
    s_in_pre_draw = 1;
    s_pre_draw_which = which;
    for (i = 0; i < 8; i++)
    {
        GV_ACT *a = s_kogaku_acts[i];
        if (a && a->act && a->filename && !strcmp(a->filename, "kogaku2.c") &&
            a->act != (GV_ACTFUNC)GV_DestroyActorQuick)
        {
            a->act(a);
        }
        else if (a && (!a->filename || strcmp(a->filename, "kogaku2.c")))
        {
            s_kogaku_acts[i] = NULL;
        }
    }
    s_in_pre_draw = 0;
}

void mgs_pc_present(void)
{
    g_mgs_presented++;
    if (g_mgs_debug_god)
    {
        linkvarbuf[11] = linkvarbuf[12]; /* GM_SnakeCurrentHealth = GM_SnakeMaxHealth */
    }
    if (g_mgs_debug_stealth)
    {
        linkvarbuf[47] = 1;              /* GM_Items[IT_Stealth]: own the stealth camouflage... */
        linkvarbuf[15] = 10;             /* GM_CurrentItemId = IT_Stealth: ...and wear it */
    }
    if (g_mgs_debug_pos && g_mgs_presented % 15 == 0)
    {
        printf("[MGS] pos %d %d %d\n", GM_PlayerPosition.vx, GM_PlayerPosition.vy, GM_PlayerPosition.vz);
    }
    mgs_pc_debug_warp();
    mgs_pc_debug_movie();
    DrawSync(0);
#ifdef MGS_PC_TEST_RED
    { RECT r = { 0, 0, 1024, 512 }; ClearImage(&r, 255, 0, 0); DrawSync(0); }
#endif
    mgs_pc_fmv_draw(); /* a playing movie goes over the scene (subtitles sit below it) */
    PsyX_EndScene();
    /* Enable 16:9 Hor+ widescreen only when the 3D object channel has active
     * geometry; 2D menus, title screen, Codec, and FMVs stay cleanly 4:3 pillarboxed. */
    g_PcHorPlusEnabled = (g_PcWidescreenMode == 1 && DG_Chanls[1].objs_index > 0) ? 1 : 0;
}

#ifdef MGS_PC_DEBUG
/* Debug: count packets reachable from an OT head, by GPU command byte. */
void mgs_pc_note_ot(void *head)
{
    static int calls, dumped;
    unsigned int *p = head;
    int n = 0, words = 0, cmds[256] = {0}, i;
    if ((++calls % 30) != 0) return;
    while (p && n < 100000)
    {
        unsigned int tag = *p, len = tag >> 24;
        if (len) {
            unsigned char code = ((unsigned char *)p)[7];
            cmds[code]++; words += len;
            if (!dumped && (code == 0x2c || code == 0x2e || code == 0x3c || code == 0x3e)) {
                POLY_FT4 *ft = (POLY_FT4 *)p;
                printf("PRIM code=%02x len=%u rgb=(%u,%u,%u) xy=(%d,%d %d,%d %d,%d %d,%d) uv=(%u,%u %u,%u) tpage=%04x clut=%04x\n",
                    code, len, ft->r0, ft->g0, ft->b0,
                    ft->x0, ft->y0, ft->x1, ft->y1, ft->x2, ft->y2, ft->x3, ft->y3,
                    ft->u0, ft->v0, ft->u3, ft->v3, ft->tpage, ft->clut);
                printf("ENV gpuDis=%d disp=(%d,%d %dx%d) drawClip=(%d,%d %dx%d) ofs=(%d,%d) isbg=%d\n",
                    g_GPUDisabledState,
                    activeDispEnv.disp.x, activeDispEnv.disp.y, activeDispEnv.disp.w, activeDispEnv.disp.h,
                    activeDrawEnv.clip.x, activeDrawEnv.clip.y, activeDrawEnv.clip.w, activeDrawEnv.clip.h,
                    activeDrawEnv.ofs[0], activeDrawEnv.ofs[1], activeDrawEnv.isbg);
                dumped = 1;
            }
        }
        n++;
        if ((tag & 0xffffff) == 0xffffff) break;
        p = (unsigned int *)mgs_psx_ptr24(tag & 0xffffff);
    }
    printf("OT %p: %d nodes, %d words;", head, n, words);
    for (i = 0; i < 256; i++) if (cmds[i]) printf(" %02x:%d", i, cmds[i]);
    printf("\n");
}
#endif
