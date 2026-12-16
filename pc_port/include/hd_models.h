/*
 * hd_models.h - Opt-in sidecar HD model renderer for mgs1port.
 *
 * Keeps all PSX structs, KSEG0 memory layout, OAR animations, and gameplay
 * logic 100% untouched. When disabled (or when a model has no HD override),
 * every hook is an immediate no-op and the game renders identically to vanilla.
 */
#ifndef MGS_PC_HD_MODELS_H
#define MGS_PC_HD_MODELS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct _DG_DEF;
struct DG_CHANL;

/* Configure directory containing HD .mhd model files and enable/disable. */
void mgs_hd_init(const char *dir, int enabled);
void mgs_hd_set_enabled(int enabled);
int  mgs_hd_is_enabled(void);

/* Hook 1 (loader.c): record DG_DEF* -> GV_StrCode(model) mapping off PSX RAM. */
void mgs_hd_register_kmd(const void *def, int id);

/* Hook 2 (chanl.c): inspect channel queue after DG_BoundChanl; for each
 * visible DG_OBJS with an HD asset, snapshot its bone/light state and clear
 * objs->bound_mode = 0 so the PSX Trans/Shade/Divide/Sort passes skip it. */
void mgs_hd_collect_channel(struct DG_CHANL *chanl);

/* Hook 3 (chanl.c / DG_DrawOTag): returns non-zero if any HD draw is queued
 * for the current frame. */
int  mgs_hd_has_draws(void);

/* Enable/disable PGXP depth-buffer writing for Channel 1 PSX 3D scenery so
 * walls, railings, and foreground props properly occlude HD characters. */
void mgs_hd_begin_world_pass(void);
void mgs_hd_end_world_pass(void);

/* Render all queued HD models into PsyCross's active scene framebuffer with
 * depth testing, then restore all OpenGL/WebGL2 state cleanly. */
void mgs_hd_render_pass(void);

/* Optional live debug close-up camera framing Snake (0=off, 1=full 3/4, 2=face). */
void mgs_hd_set_debug_camera(int mode);
int  mgs_hd_override_lookat(struct DG_CHANL *chanl, void *eye_sv, void *center_sv, int *clip_distance);

#ifdef __cplusplus
}
#endif

#endif /* MGS_PC_HD_MODELS_H */
