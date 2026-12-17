/*
 * hd_models.c - Opt-in WebGL2 / OpenGL 3 sidecar HD model renderer.
 *
 * Binary format ".mhd" (MHD1, little-endian):
 *   Header (32 bytes):
 *     char     magic[4]    = "MHD1"
 *     uint32_t version     = 1
 *     uint32_t model_id    = GV_StrCode (e.g. 0x992d for snake.kmd)
 *     uint32_t n_bones     = target MGS1 bone count (1..24)
 *     uint32_t n_textures
 *     uint32_t n_submeshes
 *     uint32_t n_vertices
 *     uint32_t n_indices
 *   Followed by:
 *     float    inv_bind[n_bones * 16]   (column-major 4x4)
 *     Vertex   vertices[n_vertices]     (52 bytes each: pos3, norm3, uv2, u8 joints[4], f32 weights[4])
 *     uint32_t indices[n_indices]
 *     Submesh  submeshes[n_submeshes]   (16 bytes: index_offset, index_count, tex_index, flags)
 *     Texture  textures[n_textures]     (header: u32 w, u32 h, u32 format=0(RGBA8), u32 byte_len; followed by RGBA8 bytes)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <GLES3/gl3.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>
#endif
#endif

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "libdg/libdg.h"
#include "hd_models.h"
#include "mgs_log.h"

/* PsyCross exported scene globals */
extern GLuint GR_ScreenFBO(void);
extern float  g_PsxWorldOrtho[4];
extern int    g_PsxWorldOrthoValid;
extern int    g_PsxUsePgxp;
extern int    g_cfg_pgxpZBuffer;
extern float  PGXP_GetSzMax(void);
extern SVECTOR DG_Ambient;
extern int    GM_GameStatus;
#include "game/game.h"
extern DG_CHANL DG_Chanls[3];

static int s_debug_cam_mode = 0;
static int s_world_depth_active = 0;

#define HD_MAX_BONES   24
#define HD_MAX_DRAWS   64
#define HD_MAX_ASSETS  64
#define HD_KMD_MAP_CAP 1024

typedef struct {
    char     magic[4];
    uint32_t version;
    uint32_t model_id;
    uint32_t n_bones;
    uint32_t n_textures;
    uint32_t n_submeshes;
    uint32_t n_vertices;
    uint32_t n_indices;
} MhdHeader;

typedef struct {
    float   pos[3];
    float   norm[3];
    float   uv[2];
    uint8_t joints[4];
    float   weights[4];
} MhdVertex; /* 52 bytes */

typedef struct {
    uint32_t index_offset;
    uint32_t index_count;
    uint32_t tex_index;
    uint32_t flags; /* bit 0 = alpha cutout, bit 1 = double-sided */
} MhdSubmesh;

typedef struct {
    uint32_t model_id;
    int      loaded;       /* 1 = ready, -1 = missing on disk */
    uint32_t n_bones;
    uint32_t n_textures;
    uint32_t n_submeshes;
    uint32_t n_vertices;
    uint32_t n_indices;
    float    inv_bind[HD_MAX_BONES][16];
    MhdSubmesh *submeshes;
    GLuint  *textures;
    GLuint   vao;
    GLuint   vbo;
    GLuint   ebo;
} HdAsset;

typedef struct {
    HdAsset *asset;
    int      n_bones;
    float    bone_screen[HD_MAX_BONES][16]; /* MGS1 obj->screen * inv_bind (column-major) */
    float    bone_world[HD_MAX_BONES][9];   /* 3x3 rotation part of obj->world (column-major) */
    float    light_dir[3][3];
    float    light_col[3][3];
    float    ambient[3];
    float    alpha;
    int      thermal;
} HdDrawCmd;

typedef struct {
    const void *def;
    uint16_t    model_id;
} KmdMapEntry;

static char        s_hd_dir[256] = "/hd_models";
static int         s_hd_enabled  = 0;
static KmdMapEntry s_kmd_map[HD_KMD_MAP_CAP];
static HdAsset     s_assets[HD_MAX_ASSETS];
static int         s_asset_count = 0;

static HdDrawCmd   s_draws[HD_MAX_DRAWS];
static int         s_draw_count  = 0;
static float       s_clip_dist   = 320.0f;

/* GL pipeline state */
static int         s_gl_ready    = 0;
static GLuint      s_prog        = 0;
static GLuint      s_white_tex   = 0;
static GLint       s_u_bone_scr  = -1;
static GLint       s_u_bone_wld  = -1;
static GLint       s_u_proj_p    = -1; /* vec4(clipDist, orthoL, orthoR, orthoT) */
static GLint       s_u_proj_b    = -1; /* vec4(orthoB, ofsX, ofsY, 0) */
static GLint       s_u_ldir      = -1;
static GLint       s_u_lcol      = -1;
static GLint       s_u_amb       = -1;
static GLint       s_u_params    = -1; /* vec4(alpha, alphaCutout, thermal, 0) */
static GLint       s_u_tex       = -1;

static const char *kVertSrc =
    "#version 300 es\n"
    "precision highp float;\n"
    "layout(location=0) in vec3 a_pos;\n"
    "layout(location=1) in vec3 a_norm;\n"
    "layout(location=2) in vec2 a_uv;\n"
    "layout(location=3) in vec4 a_joints;\n"
    "layout(location=4) in vec4 a_weights;\n"
    "uniform mat4 u_boneScr[24];\n"
    "uniform mat3 u_boneWld[24];\n"
    "uniform vec4 u_projA;\n" /* x=clipDist, y=orthoL, z=orthoR, w=orthoT */
    "uniform vec4 u_projB;\n" /* x=orthoB, y=ofsX, z=ofsY, w=0 */
    "out vec2 v_uv;\n"
    "out vec3 v_normW;\n"
    "void main() {\n"
    "    int j0 = int(a_joints.x + 0.5);\n"
    "    int j1 = int(a_joints.y + 0.5);\n"
    "    int j2 = int(a_joints.z + 0.5);\n"
    "    int j3 = int(a_joints.w + 0.5);\n"
    "    vec4 p = vec4(a_pos, 1.0);\n"
    "    vec4 viewP = (u_boneScr[j0] * p) * a_weights.x\n"
    "               + (u_boneScr[j1] * p) * a_weights.y\n"
    "               + (u_boneScr[j2] * p) * a_weights.z\n"
    "               + (u_boneScr[j3] * p) * a_weights.w;\n"
    "    vec3 nW = (u_boneWld[j0] * a_norm) * a_weights.x\n"
    "            + (u_boneWld[j1] * a_norm) * a_weights.y\n"
    "            + (u_boneWld[j2] * a_norm) * a_weights.z\n"
    "            + (u_boneWld[j3] * a_norm) * a_weights.w;\n"
    "    v_normW = normalize(nW + vec3(1e-6));\n"
    "    v_uv = a_uv;\n"
    "    float H = u_projA.x;\n"
    "    float oL = u_projA.y, oR = u_projA.z, oT = u_projA.w, oB = u_projB.x;\n"
    "    float ox = u_projB.y, oy = u_projB.z;\n"
    "    float szMax = max(u_projB.w, 1024.0);\n"
    "    float vz = max(viewP.z, 16.0);\n"
    "    float wSpan = max(oR - oL, 1.0);\n"
    "    float hSpan = max(oB - oT, 1.0);\n"
    "    float cx = (2.0 * H * viewP.x + (2.0 * (ox - oL) - wSpan) * vz) / wSpan;\n"
    "    float cy = (-2.0 * H * viewP.y + (hSpan - 2.0 * (oy - oT)) * vz) / hSpan;\n"
    "    float dvz = min(vz, szMax);\n"
    "    float cz = (2.0 * dvz / szMax - 1.0) * vz;\n"
    "    gl_Position = vec4(cx, cy, cz, vz);\n"
    "}\n";

static const char *kFragSrc =
    "#version 300 es\n"
    "precision mediump float;\n"
    "in vec2 v_uv;\n"
    "in vec3 v_normW;\n"
    "uniform sampler2D u_tex;\n"
    "uniform vec3 u_ldir[3];\n"
    "uniform vec3 u_lcol[3];\n"
    "uniform vec3 u_amb;\n"
    "uniform vec4 u_params;\n" /* x=alpha, y=cutout, z=thermal, w=0 */
    "out vec4 o_col;\n"
    "void main() {\n"
    "    vec4 tex = texture(u_tex, v_uv);\n"
    "    if (u_params.y > 0.5 && tex.a < 0.35) discard;\n"
    "    vec3 N = normalize(v_normW);\n"
    "    vec3 lit = u_amb * 1.45 + vec3(0.22);\n"
    "    for (int i = 0; i < 3; i++) {\n"
    "        float ndl = max(dot(N, u_ldir[i]), 0.0);\n"
    "        lit += u_lcol[i] * ndl * 1.45;\n"
    "    }\n"
    "    float rim = pow(clamp(1.0 - abs(N.y) * 0.5, 0.0, 1.0), 2.0) * 0.14;\n"
    "    vec3 rgb = tex.rgb * clamp(lit, vec3(0.55), vec3(2.1)) + vec3(rim) * tex.rgb;\n"
    "    if (u_params.z > 0.5) {\n"
    "        float luma = dot(rgb, vec3(0.299, 0.587, 0.114));\n"
    "        rgb = mix(vec3(0.85, 0.15, 0.05), vec3(1.0, 0.95, 0.35), clamp(luma * 1.4, 0.0, 1.0));\n"
    "    }\n"
    "    float outA = (u_params.w > 0.5) ? (tex.a * u_params.x) : u_params.x;\n"
    "    o_col = vec4(rgb, outA);\n"
    "}\n";

static GLuint compile_shader(GLenum type, const char *src)
{
    GLuint sh = glCreateShader(type);
    glShaderSource(sh, 1, &src, NULL);
    glCompileShader(sh);
    GLint ok = 0;
    glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[512];
        glGetShaderInfoLog(sh, sizeof(log), NULL, log);
        MGS_WARN("[HD] shader compile error: %s", log);
        glDeleteShader(sh);
        return 0;
    }
    return sh;
}

static int ensure_gl_init(void)
{
    if (s_gl_ready) return s_gl_ready > 0;
    GLuint vs = compile_shader(GL_VERTEX_SHADER, kVertSrc);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, kFragSrc);
    if (!vs || !fs)
    {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        s_gl_ready = -1;
        return 0;
    }
    s_prog = glCreateProgram();
    glAttachShader(s_prog, vs);
    glAttachShader(s_prog, fs);
    glLinkProgram(s_prog);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint ok = 0;
    glGetProgramiv(s_prog, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[512];
        glGetProgramInfoLog(s_prog, sizeof(log), NULL, log);
        MGS_WARN("[HD] program link error: %s", log);
        glDeleteProgram(s_prog);
        s_prog = 0;
        s_gl_ready = -1;
        return 0;
    }
    s_u_bone_scr = glGetUniformLocation(s_prog, "u_boneScr");
    s_u_bone_wld = glGetUniformLocation(s_prog, "u_boneWld");
    s_u_proj_p   = glGetUniformLocation(s_prog, "u_projA");
    s_u_proj_b   = glGetUniformLocation(s_prog, "u_projB");
    s_u_ldir     = glGetUniformLocation(s_prog, "u_ldir");
    s_u_lcol     = glGetUniformLocation(s_prog, "u_lcol");
    s_u_amb      = glGetUniformLocation(s_prog, "u_amb");
    s_u_params   = glGetUniformLocation(s_prog, "u_params");
    s_u_tex      = glGetUniformLocation(s_prog, "u_tex");

    uint8_t white[4] = { 255, 255, 255, 255 };
    glGenTextures(1, &s_white_tex);
    glBindTexture(GL_TEXTURE_2D, s_white_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    s_gl_ready = 1;
    MGS_LOG("[HD] WebGL2/GL3 sidecar renderer initialized");
    return 1;
}

static void mat4_mul(float out[16], const float a[16], const float b[16])
{
    int col, row, k;
    for (col = 0; col < 4; col++)
    {
        for (row = 0; row < 4; row++)
        {
            float sum = 0.0f;
            for (k = 0; k < 4; k++)
            {
                sum += a[k * 4 + row] * b[col * 4 + k];
            }
            out[col * 4 + row] = sum;
        }
    }
}

static void psx_matrix_to_mat4(float out[16], const MATRIX *m)
{
    const float s = 1.0f / 4096.0f;
    /* Column-major: col c, row r => m->m[r][c] * s */
    out[0]  = m->m[0][0] * s; out[1]  = m->m[1][0] * s; out[2]  = m->m[2][0] * s; out[3]  = 0.0f;
    out[4]  = m->m[0][1] * s; out[5]  = m->m[1][1] * s; out[6]  = m->m[2][1] * s; out[7]  = 0.0f;
    out[8]  = m->m[0][2] * s; out[9]  = m->m[1][2] * s; out[10] = m->m[2][2] * s; out[11] = 0.0f;
    out[12] = (float)m->t[0]; out[13] = (float)m->t[1]; out[14] = (float)m->t[2]; out[15] = 1.0f;
}

static void psx_matrix_to_mat3(float out[9], const MATRIX *m)
{
    const float s = 1.0f / 4096.0f;
    out[0] = m->m[0][0] * s; out[1] = m->m[1][0] * s; out[2] = m->m[2][0] * s;
    out[3] = m->m[0][1] * s; out[4] = m->m[1][1] * s; out[5] = m->m[2][1] * s;
    out[6] = m->m[0][2] * s; out[7] = m->m[1][2] * s; out[8] = m->m[2][2] * s;
}

void mgs_hd_init(const char *dir, int enabled)
{
    if (dir && dir[0])
    {
        strncpy(s_hd_dir, dir, sizeof(s_hd_dir) - 1);
        s_hd_dir[sizeof(s_hd_dir) - 1] = '\0';
    }
    s_hd_enabled = enabled ? 1 : 0;
    MGS_LOG("[HD] Sidecar models %s (dir='%s')", s_hd_enabled ? "ENABLED" : "disabled", s_hd_dir);
}

void mgs_hd_set_enabled(int enabled)
{
    s_hd_enabled = enabled ? 1 : 0;
    MGS_LOG("[HD] Sidecar models live toggle: %s", s_hd_enabled ? "ON" : "OFF");
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_dev_set_hd_models(int on)
{
    mgs_hd_set_enabled(on);
}

void mgs_hd_set_debug_camera(int mode)
{
    s_debug_cam_mode = mode;
    MGS_LOG("[HD] Debug close-up camera mode: %d", s_debug_cam_mode);
}

EMSCRIPTEN_KEEPALIVE void mgs_pc_dev_set_closeup(int mode)
{
    mgs_hd_set_debug_camera(mode);
}

int mgs_hd_override_lookat(DG_CHANL *chanl, void *eye_sv, void *center_sv, int *clip_distance)
{
    if (s_debug_cam_mode <= 0 || chanl != &DG_Chanls[1])
        return 0;
    if (!GM_PlayerBody || !GM_PlayerBody->objs)
        return 0;

    SVECTOR *eye    = (SVECTOR *)eye_sv;
    SVECTOR *center = (SVECTOR *)center_sv;
    const MATRIX *w = &GM_PlayerBody->objs->world;

    /* Column 2 of objs->world is Snake's local +Z (forward), Column 0 is +X (left), 1.3.12 fixed */
    float fx = (float)w->m[0][2] / 4096.0f;
    float fz = (float)w->m[2][2] / 4096.0f;
    float flen = sqrtf(fx * fx + fz * fz);
    if (flen < 1e-3f) { fx = 0.0f; fz = 1.0f; }
    else { fx /= flen; fz /= flen; }
    /* Left vector in XZ plane */
    float lx = fz;
    float lz = -fx;

    int px = w->t[0];
    int py = w->t[1];
    int pz = w->t[2];

    if (s_debug_cam_mode == 1)
    {
        /* Full-body 3/4 hero close-up (head to boots) */
        center->vx = (short)px;
        center->vy = (short)(py - 140);
        center->vz = (short)pz;
        eye->vx    = (short)(px + (int)(fx * 2350.0f + lx * 560.0f));
        eye->vy    = (short)(py + 150);
        eye->vz    = (short)(pz + (int)(fz * 2350.0f + lz * 560.0f));
        *clip_distance = 320;
        return 1;
    }
    else if (s_debug_cam_mode == 2)
    {
        /* Face & upper-torso close-up portrait (head is at py + 404) */
        center->vx = (short)px;
        center->vy = (short)(py + 310);
        center->vz = (short)pz;
        eye->vx    = (short)(px + (int)(fx * 960.0f + lx * 210.0f));
        eye->vy    = (short)(py + 365);
        eye->vz    = (short)(pz + (int)(fz * 960.0f + lz * 210.0f));
        *clip_distance = 340;
        return 1;
    }
    return 0;
}

int mgs_hd_is_enabled(void)
{
    return s_hd_enabled;
}

void mgs_hd_register_kmd(const void *def, int id)
{
    if (!def) return;
    uintptr_t h = ((uintptr_t)def >> 3) & (HD_KMD_MAP_CAP - 1);
    for (int i = 0; i < HD_KMD_MAP_CAP; i++)
    {
        uintptr_t idx = (h + (uintptr_t)i) & (HD_KMD_MAP_CAP - 1);
        if (s_kmd_map[idx].def == NULL || s_kmd_map[idx].def == def)
        {
            s_kmd_map[idx].def      = def;
            s_kmd_map[idx].model_id = (uint16_t)(id & 0xffff);
            return;
        }
    }
}

static uint16_t lookup_kmd_id(const void *def)
{
    if (!def) return 0;
    uintptr_t h = ((uintptr_t)def >> 3) & (HD_KMD_MAP_CAP - 1);
    for (int i = 0; i < HD_KMD_MAP_CAP; i++)
    {
        uintptr_t idx = (h + (uintptr_t)i) & (HD_KMD_MAP_CAP - 1);
        if (s_kmd_map[idx].def == NULL) return 0;
        if (s_kmd_map[idx].def == def) return s_kmd_map[idx].model_id;
    }
    return 0;
}

static HdAsset *get_or_load_asset(uint16_t model_id)
{
    for (int i = 0; i < s_asset_count; i++)
    {
        if (s_assets[i].model_id == model_id)
        {
            return (s_assets[i].loaded == 1) ? &s_assets[i] : NULL;
        }
    }
    if (s_asset_count >= HD_MAX_ASSETS) return NULL;

    HdAsset *a = &s_assets[s_asset_count++];
    memset(a, 0, sizeof(*a));
    a->model_id = model_id;
    a->loaded   = -1;

    char path[320];
    snprintf(path, sizeof(path), "%s/%04x.mhd", s_hd_dir, (unsigned)model_id);
    FILE *fp = fopen(path, "rb");
    if (!fp)
    {
        return NULL;
    }

    MhdHeader hdr;
    if (fread(&hdr, sizeof(hdr), 1, fp) != 1 ||
        memcmp(hdr.magic, "MHD1", 4) != 0 ||
        hdr.version != 1 ||
        hdr.n_bones == 0 || hdr.n_bones > HD_MAX_BONES ||
        hdr.n_vertices == 0 || hdr.n_indices == 0)
    {
        MGS_WARN("[HD] invalid header in %s", path);
        fclose(fp);
        return NULL;
    }

    if (!ensure_gl_init())
    {
        fclose(fp);
        return NULL;
    }

    if (fread(a->inv_bind, sizeof(float) * 16, hdr.n_bones, fp) != hdr.n_bones)
    {
        fclose(fp);
        return NULL;
    }

    MhdVertex *verts = (MhdVertex *)malloc(sizeof(MhdVertex) * hdr.n_vertices);
    uint32_t  *inds  = (uint32_t *)malloc(sizeof(uint32_t) * hdr.n_indices);
    MhdSubmesh *subs = (MhdSubmesh *)malloc(sizeof(MhdSubmesh) * hdr.n_submeshes);
    if (!verts || !inds || !subs ||
        fread(verts, sizeof(MhdVertex), hdr.n_vertices, fp) != hdr.n_vertices ||
        fread(inds, sizeof(uint32_t), hdr.n_indices, fp) != hdr.n_indices ||
        fread(subs, sizeof(MhdSubmesh), hdr.n_submeshes, fp) != hdr.n_submeshes)
    {
        free(verts); free(inds); free(subs);
        fclose(fp);
        return NULL;
    }

    /* Save GL bindings before uploading */
    GLint prevVao = 0, prevVbo = 0, prevEbo = 0, prevTex = 0;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &prevVao);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &prevVbo);
    glGetIntegerv(GL_ELEMENT_ARRAY_BUFFER_BINDING, &prevEbo);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &prevTex);

    glGenVertexArrays(1, &a->vao);
    glGenBuffers(1, &a->vbo);
    glGenBuffers(1, &a->ebo);

    glBindVertexArray(a->vao);
    glBindBuffer(GL_ARRAY_BUFFER, a->vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(sizeof(MhdVertex) * hdr.n_vertices), verts, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, a->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)(sizeof(uint32_t) * hdr.n_indices), inds, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(MhdVertex), (const void *)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(MhdVertex), (const void *)12);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(MhdVertex), (const void *)24);
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_FALSE, sizeof(MhdVertex), (const void *)32);
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(MhdVertex), (const void *)36);

    glBindVertexArray(0);

    free(verts);
    free(inds);

    a->textures = (GLuint *)calloc(hdr.n_textures > 0 ? hdr.n_textures : 1, sizeof(GLuint));
    for (uint32_t t = 0; t < hdr.n_textures; t++)
    {
        uint32_t th[4]; /* w, h, fmt, byte_len */
        if (fread(th, sizeof(uint32_t), 4, fp) != 4) break;
        uint8_t *px = (uint8_t *)malloc(th[3]);
        if (!px || fread(px, 1, th[3], fp) != th[3])
        {
            free(px);
            break;
        }
        glGenTextures(1, &a->textures[t]);
        glBindTexture(GL_TEXTURE_2D, a->textures[t]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (GLsizei)th[0], (GLsizei)th[1], 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, px);
        /* Note: non-power-of-two textures (e.g. 500x350, 42x16) with CLAMP_TO_EDGE
         * work cleanly in WebGL2 with GL_LINEAR; use GL_LINEAR to avoid NPOT mipmap
         * issues or REPEAT wrap errors on WebGL2! */
        GLint wrapS = (GLint)(th[2] & 0xFFFFu);
        GLint wrapT = (GLint)((th[2] >> 16) & 0xFFFFu);
        if (wrapS != GL_CLAMP_TO_EDGE && wrapS != GL_REPEAT && wrapS != GL_MIRRORED_REPEAT)
            wrapS = GL_CLAMP_TO_EDGE;
        if (wrapT != GL_CLAMP_TO_EDGE && wrapT != GL_REPEAT && wrapT != GL_MIRRORED_REPEAT)
            wrapT = GL_CLAMP_TO_EDGE;
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapT);
        free(px);
    }

    glBindVertexArray((GLuint)prevVao);
    glBindBuffer(GL_ARRAY_BUFFER, (GLuint)prevVbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, (GLuint)prevEbo);
    glBindTexture(GL_TEXTURE_2D, (GLuint)prevTex);

    fclose(fp);

    a->n_bones     = hdr.n_bones;
    a->n_textures  = hdr.n_textures;
    a->n_submeshes = hdr.n_submeshes;
    a->n_vertices  = hdr.n_vertices;
    a->n_indices   = hdr.n_indices;
    a->submeshes   = subs;
    a->loaded      = 1;

    MGS_LOG("[HD] loaded %s (id=0x%04x, bones=%u, verts=%u, tris=%u, submeshes=%u, tex=%u)",
            path, (unsigned)model_id, hdr.n_bones, hdr.n_vertices, hdr.n_indices / 3,
            hdr.n_submeshes, hdr.n_textures);
    return a;
}

void mgs_hd_collect_channel(DG_CHANL *chanl)
{
    s_draw_count = 0;
    if (!s_hd_enabled || !chanl) return;

    s_clip_dist = (chanl->clip_distance > 0) ? (float)chanl->clip_distance : 320.0f;

    DG_OBJS **queue = chanl->queue;
    for (int i = 0; i < chanl->objs_index; i++)
    {
        DG_OBJS *objs = queue[i];
        if (!objs || objs->bound_mode == 0 || (objs->flag & DG_FLAG_INVISIBLE))
            continue;

        uint16_t mid = lookup_kmd_id(objs->def);
        if (!mid) continue;

        HdAsset *asset = get_or_load_asset(mid);
        if (!asset) continue;

        if (s_draw_count >= HD_MAX_DRAWS) continue;

        HdDrawCmd *cmd = &s_draws[s_draw_count++];
        memset(cmd, 0, sizeof(*cmd));
        cmd->asset   = asset;
        cmd->n_bones = objs->n_models;
        if (cmd->n_bones > HD_MAX_BONES) cmd->n_bones = HD_MAX_BONES;

        /* Real-time Forward-Kinematics bone retargeting:
         * Preserve Twin Snakes's exact anatomical proportions and bone lengths while
         * driving every joint with MGS1's exact camera-space rotation R_screen[b].
         * inv_bind[b][12..14] holds -J_tts[b] (the shifted Twin Snakes bind-pose joint). */
        float fk_mat[HD_MAX_BONES][16];
        for (int b = 0; b < cmd->n_bones; b++)
        {
            float m_scr[16];
            psx_matrix_to_mat4(m_scr, &objs->objs[b].screen);
            if (b < (int)asset->n_bones && objs->rots && objs->objs[b].model)
            {
                float jx = -asset->inv_bind[b][12];
                float jy = -asset->inv_bind[b][13];
                float jz = -asset->inv_bind[b][14];
                int par = objs->objs[b].model->parent;
                if (b == 0 || par < 0 || par >= b)
                {
                    m_scr[12] += m_scr[0] * jx + m_scr[4] * jy + m_scr[8]  * jz;
                    m_scr[13] += m_scr[1] * jx + m_scr[5] * jy + m_scr[9]  * jz;
                    m_scr[14] += m_scr[2] * jx + m_scr[6] * jy + m_scr[10] * jz;
                }
                else
                {
                    float px = -asset->inv_bind[par][12];
                    float py = -asset->inv_bind[par][13];
                    float pz = -asset->inv_bind[par][14];
                    float dx = jx - px;
                    float dy = jy - py;
                    float dz = jz - pz;
                    const float *pm = fk_mat[par];
                    m_scr[12] = pm[12] + pm[0] * dx + pm[4] * dy + pm[8]  * dz;
                    m_scr[13] = pm[13] + pm[1] * dx + pm[5] * dy + pm[9]  * dz;
                    m_scr[14] = pm[14] + pm[2] * dx + pm[6] * dy + pm[10] * dz;
                }
                memcpy(fk_mat[b], m_scr, sizeof(m_scr));
                mat4_mul(cmd->bone_screen[b], m_scr, asset->inv_bind[b]);
            }
            else
            {
                memcpy(fk_mat[b], m_scr, sizeof(m_scr));
                if (b < (int)asset->n_bones)
                    mat4_mul(cmd->bone_screen[b], m_scr, asset->inv_bind[b]);
                else
                    memcpy(cmd->bone_screen[b], m_scr, sizeof(m_scr));
            }
            psx_matrix_to_mat3(cmd->bone_world[b], &objs->objs[b].world);
        }
        /* Fill any remaining bones with bone 0 so shader never reads zeros */
        for (int b = cmd->n_bones; b < HD_MAX_BONES; b++)
        {
            memcpy(cmd->bone_screen[b], cmd->bone_screen[0], sizeof(float) * 16);
            memcpy(cmd->bone_world[b], cmd->bone_world[0], sizeof(float) * 9);
        }

        /* Extract MGS1 GTE light directions, colors, and ambient */
        if (objs->light)
        {
            const MATRIX *ldir = &objs->light[0];
            const MATRIX *lcol = &objs->light[1];
            const float   inv  = 1.0f / 4096.0f;
            for (int l = 0; l < 3; l++)
            {
                cmd->light_dir[l][0] = ldir->m[l][0] * inv;
                cmd->light_dir[l][1] = ldir->m[l][1] * inv;
                cmd->light_dir[l][2] = ldir->m[l][2] * inv;
                /* PSX color matrix: column l is light l's RGB, ×2 modulate */
                cmd->light_col[l][0] = (lcol->m[0][l] * inv) * 1.35f;
                cmd->light_col[l][1] = (lcol->m[1][l] * inv) * 1.35f;
                cmd->light_col[l][2] = (lcol->m[2][l] * inv) * 1.35f;
            }
            if (objs->flag & DG_FLAG_AMBIENT)
            {
                cmd->ambient[0] = (float)ldir->t[0] / 128.0f;
                cmd->ambient[1] = (float)ldir->t[1] / 128.0f;
                cmd->ambient[2] = (float)ldir->t[2] / 128.0f;
            }
            else
            {
                cmd->ambient[0] = (float)DG_Ambient.vx / 128.0f;
                cmd->ambient[1] = (float)DG_Ambient.vy / 128.0f;
                cmd->ambient[2] = (float)DG_Ambient.vz / 128.0f;
            }
        }
        else
        {
            cmd->ambient[0] = cmd->ambient[1] = cmd->ambient[2] = 0.85f;
        }

        /* Stealth camo / semi-transparency check */
        int is_stealth = ((objs->flag & DG_FLAG_ENVMAP) != 0) ||
                         (objs->objs[0].model && (objs->objs[0].model->flags & DG_MODEL_TRANS));
        cmd->alpha   = is_stealth ? 0.22f : 1.0f;
        cmd->thermal = ((GM_GameStatus & 0x8) && (objs->flag & DG_FLAG_IRTEXTURE)) ? 1 : 0;

        /* Suppress PSX polygon emission for this overridden object only.
         * DG_ScreenChanl already filled objs->objs[j].world for gameplay! */
        objs->bound_mode = 0;
    }
}

int mgs_hd_has_draws(void)
{
    return (s_hd_enabled && s_draw_count > 0) ? 1 : 0;
}

void mgs_hd_begin_world_pass(void)
{
    s_world_depth_active = 0;
    if (!s_hd_enabled || s_draw_count <= 0 || !g_PsxUsePgxp)
        return;

    GLint prevFbo = 0;
    GLboolean prevDepthMask = GL_TRUE;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &prevFbo);
    glGetBooleanv(GL_DEPTH_WRITEMASK, &prevDepthMask);

    glBindFramebuffer(GL_FRAMEBUFFER, GR_ScreenFBO());
    glDepthMask(GL_TRUE);
    glClear(GL_DEPTH_BUFFER_BIT);

    glDepthMask(prevDepthMask);
    glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)prevFbo);

    g_cfg_pgxpZBuffer = 1;
    s_world_depth_active = 1;
}

void mgs_hd_end_world_pass(void)
{
    if (s_world_depth_active)
    {
        g_cfg_pgxpZBuffer = 0;
    }
}

void mgs_hd_render_pass(void)
{
    if (!s_hd_enabled || s_draw_count <= 0) return;
    if (!ensure_gl_init()) return;

    /* Save all GL state touched so PsyCross's internal caches stay 100% valid */
    GLint prevProg = 0, prevVao = 0, prevFbo = 0, prevActTex = 0, prevTex0 = 0;
    GLint prevVp[4] = {0, 0, 0, 0};
    GLint prevBlendSrcRgb = 0, prevBlendDstRgb = 0, prevBlendSrcA = 0, prevBlendDstA = 0;
    GLboolean prevDepth = glIsEnabled(GL_DEPTH_TEST);
    GLboolean prevCull  = glIsEnabled(GL_CULL_FACE);
    GLboolean prevSciss = glIsEnabled(GL_SCISSOR_TEST);
    GLboolean prevBlend = glIsEnabled(GL_BLEND);
    GLboolean prevDepthMask = GL_TRUE;

    glGetIntegerv(GL_CURRENT_PROGRAM, &prevProg);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &prevVao);
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &prevFbo);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &prevActTex);
    glActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &prevTex0);
    glGetIntegerv(GL_VIEWPORT, prevVp);
    glGetBooleanv(GL_DEPTH_WRITEMASK, &prevDepthMask);
    glGetIntegerv(GL_BLEND_SRC_RGB, &prevBlendSrcRgb);
    glGetIntegerv(GL_BLEND_DST_RGB, &prevBlendDstRgb);
    glGetIntegerv(GL_BLEND_SRC_ALPHA, &prevBlendSrcA);
    glGetIntegerv(GL_BLEND_DST_ALPHA, &prevBlendDstA);

    GLuint targetFbo = GR_ScreenFBO();
    glBindFramebuffer(GL_FRAMEBUFFER, targetFbo);

    glDisable(GL_SCISSOR_TEST);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_TRUE);
    if (!s_world_depth_active)
    {
        glClear(GL_DEPTH_BUFFER_BIT);
    }

    glUseProgram(s_prog);
    glUniform1i(s_u_tex, 0);

    float oL = g_PsxWorldOrthoValid ? g_PsxWorldOrtho[0] : 0.0f;
    float oR = g_PsxWorldOrthoValid ? g_PsxWorldOrtho[1] : 320.0f;
    float oT = g_PsxWorldOrthoValid ? g_PsxWorldOrtho[2] : 0.0f;
    float oB = g_PsxWorldOrthoValid ? g_PsxWorldOrtho[3] : 224.0f;
    float szMax = s_world_depth_active ? PGXP_GetSzMax() : 65536.0f;

    glUniform4f(s_u_proj_p, s_clip_dist, oL, oR, oT);
    glUniform4f(s_u_proj_b, oB, 160.0f, 112.0f, szMax);

    for (int d = 0; d < s_draw_count; d++)
    {
        HdDrawCmd *cmd = &s_draws[d];
        HdAsset   *a   = cmd->asset;

        glBindVertexArray(a->vao);
        glUniformMatrix4fv(s_u_bone_scr, HD_MAX_BONES, GL_FALSE, &cmd->bone_screen[0][0]);
        glUniformMatrix3fv(s_u_bone_wld, HD_MAX_BONES, GL_FALSE, &cmd->bone_world[0][0]);
        glUniform3fv(s_u_ldir, 3, &cmd->light_dir[0][0]);
        glUniform3fv(s_u_lcol, 3, &cmd->light_col[0][0]);
        glUniform3fv(s_u_amb, 1, cmd->ambient);

        if (cmd->alpha < 0.99f)
        {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }
        else
        {
            glDisable(GL_BLEND);
        }

        for (uint32_t s = 0; s < a->n_submeshes; s++)
        {
            const MhdSubmesh *sm = &a->submeshes[s];
            int is_sub_blend = (sm->flags & 4u) != 0;
            int need_blend = is_sub_blend || (cmd->alpha < 0.99f);
            if (need_blend)
            {
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                glDepthMask(is_sub_blend ? GL_FALSE : GL_TRUE);
            }
            else
            {
                glDisable(GL_BLEND);
                glDepthMask(GL_TRUE);
            }

            GLuint tex = (sm->tex_index < a->n_textures && a->textures[sm->tex_index])
                         ? a->textures[sm->tex_index]
                         : s_white_tex;
            glBindTexture(GL_TEXTURE_2D, tex);

            if (sm->flags & 2u)
                glDisable(GL_CULL_FACE);
            else
            {
                glEnable(GL_CULL_FACE);
                glCullFace(GL_BACK);
                glFrontFace(GL_CCW);
            }

            glUniform4f(s_u_params, cmd->alpha,
                        (sm->flags & 1u) ? 1.0f : 0.0f,
                        cmd->thermal ? 1.0f : 0.0f,
                        is_sub_blend ? 1.0f : 0.0f);

            glDrawElements(GL_TRIANGLES, (GLsizei)sm->index_count, GL_UNSIGNED_INT,
                           (const void *)(uintptr_t)(sm->index_offset * sizeof(uint32_t)));
        }
        glDepthMask(GL_TRUE);
    }

    /* Restore all GL state */
    glBindVertexArray((GLuint)prevVao);
    glUseProgram((GLuint)prevProg);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, (GLuint)prevTex0);
    glActiveTexture((GLenum)prevActTex);
    glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)prevFbo);
    glViewport(prevVp[0], prevVp[1], prevVp[2], prevVp[3]);
    glDepthMask(prevDepthMask);
    if (prevDepth) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
    if (prevCull)  glEnable(GL_CULL_FACE);  else glDisable(GL_CULL_FACE);
    if (prevSciss) glEnable(GL_SCISSOR_TEST); else glDisable(GL_SCISSOR_TEST);
    if (prevBlend) glEnable(GL_BLEND); else glDisable(GL_BLEND);
    glBlendFuncSeparate((GLenum)prevBlendSrcRgb, (GLenum)prevBlendDstRgb,
                        (GLenum)prevBlendSrcA, (GLenum)prevBlendDstA);

    s_draw_count = 0;
    s_world_depth_active = 0;
}
