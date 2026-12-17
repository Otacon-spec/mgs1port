cmake_minimum_required(VERSION 3.16)
project(MetalGearSolidPC C CXX)

# PC port of the MGS Integral decompilation, modelled on sh1pc
# (https://github.com/SlickAmogus/sh1pc, commit 96df88929 onwards).
# The PSX build in build/ is untouched; everything here is additive and the
# game sources only see MGS_PC_PORT inside #ifdef blocks.

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# The decomp is MIPS-faithful C: type punning and signed wraparound.
add_compile_options(-fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks)

option(MGS_ASAN "AddressSanitizer" OFF)
option(MGS_HD_MODELS "Enable opt-in sidecar HD model renderer (-hd-models)" ON)
if(MGS_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

# =============================================================================
# PsyCross (built before game defines so they don't leak into it)
# =============================================================================
add_definitions(-DUSE_PGXP=0)
# Enable PsyCross framebuffer feedback store on desktop OpenGL; on WebGL2
# GR_StoreFrameBuffer triggers GL_INVALID_FRAMEBUFFER_OPERATION (0x0506).
if(EMSCRIPTEN)
    add_definitions(-DPSYX_SKIP_FRAMEBUFFER_STORE)
endif()
# PSX-exact primitive layout (see include/psx/libgpu.h)
add_definitions(-DUSE_EXTENDED_PRIM_POINTERS=0)
set(PSYCROSS_DIR "${CMAKE_SOURCE_DIR}/PsyCross")

if(EMSCRIPTEN)
    # wasm32 is the first target: ILP32 keeps every PSX struct layout, and the
    # 4 GB linear memory lets the PSX RAM live at its real KSEG0 address
    # (see src/psx_memory.c). PsyCross' own CMake expects desktop SDL2/OpenAL,
    # so build its sources here against the Emscripten ports.
    # Trim PsyCross's static PGXP/GPU tables into build-dir copies so the wasm32
    # BSS (and the game's ordering tables) stay below 16 MB for 24-bit OT links,
    # without dirtying the pc_port/PsyCross submodule (see pc_port/patches/psycross-wasm32-bss.patch).
    set(PSYCROSS_PATCHED "${CMAKE_BINARY_DIR}/psycross_patched")
    file(MAKE_DIRECTORY "${PSYCROSS_PATCHED}/include/PsyX" "${PSYCROSS_PATCHED}/src/gpu" "${PSYCROSS_PATCHED}/src/gte" "${PSYCROSS_PATCHED}/src/audio" "${PSYCROSS_PATCHED}/src/render")
    file(READ "${PSYCROSS_DIR}/include/PsyX/PsyX_render.h" _px_hdr)
    string(REPLACE "#define MAX_VERTEX_BUFFER_SIZE\t(1 << 18)" "#define MAX_VERTEX_BUFFER_SIZE\t(1 << 15)" _px_hdr "${_px_hdr}")
    # WebGL2 (OGLES 3.0) supports GL_RG8 natively and rejects GL_LUMINANCE_ALPHA
    # as an FBO color attachment; use GL_RG / GL_RG8 so GR_StoreFrameBufferPsx
    # can render packed RGB555 feedback into VRAM (Stealth Camo, underwater view,
    # blur, focus, Codec background).
    string(REPLACE "#\tdefine VRAM_FORMAT            GL_LUMINANCE_ALPHA\n#\tdefine VRAM_INTERNAL_FORMAT   GL_LUMINANCE_ALPHA" "#\tdefine VRAM_FORMAT            GL_RG\n#\tdefine VRAM_INTERNAL_FORMAT   GL_RG8" _px_hdr "${_px_hdr}")
    file(WRITE "${PSYCROSS_PATCHED}/include/PsyX/PsyX_render.h" "${_px_hdr}")
    file(READ "${PSYCROSS_DIR}/src/gpu/PsyX_GPU.cpp" _px_gpu)
    string(REPLACE "#define SHADOW_BITS 21" "#define SHADOW_BITS 16" _px_gpu "${_px_gpu}")
    string(REPLACE "static ShadowEntry s_shadow[SHADOW_SIZE];" "static ShadowEntry* s_shadow_ptr(void) { static ShadowEntry* p; if (!p) p = (ShadowEntry*)calloc(SHADOW_SIZE, sizeof(ShadowEntry)); return p; }\n#define s_shadow (s_shadow_ptr())" _px_gpu "${_px_gpu}")
    string(REPLACE "#define AFFINE_BITS 15" "#define AFFINE_BITS 13" _px_gpu "${_px_gpu}")
    string(REPLACE "#define PPLIT_BITS 15" "#define PPLIT_BITS 12" _px_gpu "${_px_gpu}")
    string(REPLACE "#define WELD_BITS 17" "#define WELD_BITS 13" _px_gpu "${_px_gpu}")
    string(REPLACE "#define SZ_TABLE_BITS 18" "#define SZ_TABLE_BITS 14" _px_gpu "${_px_gpu}")
    string(REPLACE "#define MAX_DRAW_SPLITS\t 16384" "#define MAX_DRAW_SPLITS\t 2048" _px_gpu "${_px_gpu}")
    string(REPLACE "#define PSYX_FAR_QUAD_MAX (1 << 18)" "#define PSYX_FAR_QUAD_MAX (1 << 8)" _px_gpu "${_px_gpu}")
    # DR_STP is not emulated; the codec sends one every frame and each was logged
    string(REPLACE "eprintf(\"Mask setting: %08x\\n\", code);" "(void)0;" _px_gpu "${_px_gpu}")
    # MGS uses a horizontal double buffer (0..319 and 320..639), whereas Silent Hill
    # uses a vertical one. Prevent PsyCross from mistaking buffer 1's radar DR_AREA
    # (x=555, w=69, h=52) for an offscreen VRAM scratchpad (dfe=0), and widen the
    # 16bpp display-buffer feedback band from x < 320 to x < 640 (y == 0) so both
    # display buffers arm GR_NoteFeedbackSamplerPrim (Stealth Camo, underwater
    # refraction, motion blur, focus, Codec background).
    string(REPLACE "if (activeDrawEnv.clip.x >= 320 &&" "if (activeDrawEnv.clip.x >= 640 &&" _px_gpu "${_px_gpu}")
    string(REPLACE "else if (activeDrawEnv.clip.x >= 320 &&" "else if (activeDrawEnv.clip.x >= 640 &&" _px_gpu "${_px_gpu}")
    string(REPLACE "((tpage & 0xF) * 64) < 320" "((tpage & 0xF) * 64) < 640 && ((tpage >> 4) & 1) == 0" _px_gpu "${_px_gpu}")
    string(REPLACE "((activeDrawEnv.tpage & 0xF) * 64) < 320" "((activeDrawEnv.tpage & 0xF) * 64) < 640 && ((activeDrawEnv.tpage >> 4) & 1) == 0" _px_gpu "${_px_gpu}")
    # Let 16bpp display-buffer feedback POLY_GT4s (Stealth Camo optical refraction
    # in kogaku2.c) sample the HD render-resolution feedback capture (g_fbPackTex)
    # directly via GR_FeedbackSampleTexture (UV mode 2, Y-flipped) just like SPRT.
    # Also disable g_PsxMixedShader inside AddSplit when overrideTexture != 0 so
    # feedback POLY_GT4s are not coerced back to g_vramTexture!
    string(REPLACE
        "const int mixed = (g_PsxMixedShader && g_PsxMixedShaderOk && (!textured || texFormat <= TF_16_BIT)) ? 1 : 0;"
        "const int mixed = (g_PsxMixedShader && g_PsxMixedShaderOk && !(textured && overrideTexture != 0) && (!textured || texFormat <= TF_16_BIT)) ? 1 : 0;"
        _px_gpu "${_px_gpu}")
    string(REPLACE
        "WM_CYC(2, ApplyHiresOverride(poly->tpage, poly->clut));"
        "WM_CYC(2, ApplyHiresOverride(poly->tpage, poly->clut)); if (s_curPrimIsFeedback && overrideTexture == 0) { const int _tp = poly->tpage; const int _px = (_tp & 0xF) * 64; const int _py = ((_tp >> 4) & 1) * 256; int _m = 0, _ox = 0, _oy = 0, _nw = 0, _nh = 0; const unsigned int _ft = GR_FeedbackSampleTexture(0, _px, _py, 0, 0, -9999, -9999, 64, 224, &_m, &_ox, &_oy, &_nw, &_nh); if (_ft != 0 && _m != 0) { overrideTexture = (TextureID)_ft; overrideNormalTexture = 0; overrideOrmTexture = 0; overrideTextureWidth = _nw; overrideTextureHeight = _nh; overrideTextureOffsetX = _ox; overrideTextureOffsetY = _oy; overrideTextureHiresW = 0; overrideTextureHiresH = 0; overrideFeedbackScreen = _m | (semiTrans ? 4 : 0); } else { return 12; } }"
        _px_gpu "${_px_gpu}")
    file(WRITE "${PSYCROSS_PATCHED}/src/gpu/PsyX_GPU.cpp" "${_px_gpu}")
    file(READ "${PSYCROSS_DIR}/src/gte/PsyX_GTE.cpp" _px_gte)
    string(REPLACE "#define TWIN_BITS 14" "#define TWIN_BITS 12" _px_gte "${_px_gte}")
    file(WRITE "${PSYCROSS_PATCHED}/src/gte/PsyX_GTE.cpp" "${_px_gte}")
    # Single-threaded wasm shares the JS main thread between WebGL2 rendering
    # and SDL2's ScriptProcessorNode audio callback: deliver one SPU IRQ per
    # 448-sample slice (10.16 ms) right inside the render callback, BEFORE
    # mixing the next slice, so MGS's sound driver (sequencer + SE + stream
    # refill) runs at exact 44.1 kHz hardware cadence with zero burst jitter.
    file(READ "${PSYCROSS_DIR}/src/audio/PsyX_audio_sdl.cpp" _px_aud_sdl)
    string(REPLACE
        "namespace psyx::audio\n{"
        "extern \"C\" void mgs_pc_spu_irq_tick(uint32_t slice_frames);\n\nnamespace psyx::audio\n{"
        _px_aud_sdl "${_px_aud_sdl}")
    string(REPLACE
        "uint32_t rendered = renderCallback_(\n\t\t\t\trenderUser_, reinterpret_cast<int16_t*>(stream), frames);"
        "uint32_t rendered = 0;\n\t\t\twhile (rendered < frames)\n\t\t\t{\n\t\t\t\tconst uint32_t chunk = std::min<uint32_t>(448u, frames - rendered);\n\t\t\t\tmgs_pc_spu_irq_tick(chunk);\n\t\t\t\tconst uint32_t got = renderCallback_(renderUser_, reinterpret_cast<int16_t*>(stream) + rendered * 2u, chunk);\n\t\t\t\trendered += got;\n\t\t\t\tif (got < chunk) break;\n\t\t\t}"
        _px_aud_sdl "${_px_aud_sdl}")
    file(WRITE "${PSYCROSS_PATCHED}/src/audio/PsyX_audio_sdl.cpp" "${_px_aud_sdl}")
    file(READ "${PSYCROSS_DIR}/src/audio/PsyX_audio.cpp" _px_aud)
    string(REPLACE "config->target_latency_ms = 20;" "config->target_latency_ms = 45;" _px_aud "${_px_aud}")
    string(REPLACE "config.target_latency_ms = 20;" "config.target_latency_ms = 45;" _px_aud "${_px_aud}")
    string(REPLACE "config->ring_capacity_frames = 8192;" "config->ring_capacity_frames = 16384;" _px_aud "${_px_aud}")
    file(WRITE "${PSYCROSS_PATCHED}/src/audio/PsyX_audio.cpp" "${_px_aud}")

    # Map GR_SetupClipMode scissor rects through the active ortho & viewport
    # (g_PsxWorldOrtho / s_vpCache), normalizing horizontal double-buffer X
    # (rect->x >= 320 ? rect->x - 320 : rect->x) because MGS draws to buffer 0
    # while displaying buffer 1 (so rect->x - disp.x would be negative or +555).
    # Also enable GR_SceneAlwaysOffscreen() on WebGL2 so the scene renders into a
    # single-sample internal FBO (blitting from a multisampled WebGL2 canvas FBO 0
    # fails silently).
    file(READ "${PSYCROSS_DIR}/src/render/PsyX_render.cpp" _px_ren)
    string(REPLACE
        "return g_grActiveBackend == PSYX_BACKEND_GL && !g_grIsGLES;"
        "return 1;"
        _px_ren "${_px_ren}")
    # GR_CaptureFrameToTex blits unflipped (row 0 = screen bottom), while PSX UVs
    # have v=0 at screen top: flip Y in the UV-sampled feedback branch (u_fbScreen == 2).
    # Also note that MakeTexcoordQuad sets bright=2 (so the vertex shader already
    # multiplies v_color.rgb by 2.0: r=128/255 -> v_color.r=256/255); scale by 64.0
    # instead of 127.5 so modulation 128 stays 1.0x (identity) rather than 2.0x!
    string(REPLACE
        ": (v_texcoord.xy + u_texOffset) * texelSize;"
        ": vec2((v_texcoord.x + u_texOffset.x) * texelSize.x, 1.0 - (v_texcoord.y + u_texOffset.y) * texelSize.y);"
        _px_ren "${_px_ren}")
    string(REPLACE
        "vec3 fbM = floor(v_color.rgb * 127.5 + 0.5);"
        "vec3 fbM = floor(v_color.rgb * 63.75 + 0.5);"
        _px_ren "${_px_ren}")
    string(REPLACE
        "GR_Scissor((GLint)crx, (GLint)(flipOffset - cry), (GLint)crw, (GLint)crh);"
        "{ extern float g_PsxWorldOrtho[4]; extern int g_PsxWorldOrthoValid; if (g_PsxWorldOrthoValid && g_PsxWorldOrtho[1] > g_PsxWorldOrtho[0] && g_PsxWorldOrtho[3] > g_PsxWorldOrtho[2] && s_vpCache[2] > 0 && s_vpCache[3] > 0) { const float _sx = (float)s_vpCache[2] / (g_PsxWorldOrtho[1] - g_PsxWorldOrtho[0]); const float _sy = (float)s_vpCache[3] / (g_PsxWorldOrtho[3] - g_PsxWorldOrtho[2]); const float _px = (float)((rect->x >= 320 && rect->x < 640) ? (rect->x - 320) : rect->x); const float _py = (float)(rect->y - activeDispEnv.disp.y); const float _gx = (float)s_vpCache[0] + (_px - g_PsxWorldOrtho[0]) * _sx; const float _gw = (float)rect->w * _sx; const float _gy = (float)s_vpCache[1] + (float)s_vpCache[3] - (_py + (float)rect->h - g_PsxWorldOrtho[2]) * _sy; const float _gh = (float)rect->h * _sy; GR_Scissor((GLint)(_gx + 0.5f), (GLint)(_gy + 0.5f), (GLint)(_gw + 0.5f), (GLint)(_gh + 0.5f)); } else { GR_Scissor((GLint)crx, (GLint)(flipOffset - cry), (GLint)crw, (GLint)crh); } }"
        _px_ren "${_px_ren}")
    file(WRITE "${PSYCROSS_PATCHED}/src/render/PsyX_render.cpp" "${_px_ren}")

    # On PSX GTE hardware, COP2 data registers 8..11 (IR0..IR3) are 16-bit signed
    # and register 7 (OTZ) is 16-bit unsigned, while PsyCross stores them in 32-bit
    # int fields (psxCP2Data). Sign-extend IR0..IR3 and zero-extend OTZ in MTC2/MTC2_S
    # so `lhu + mtc2` patterns (e.g. searchli.c's gte_ld_intpol_sv1_xz) match PS1.
    file(READ "${PSYCROSS_DIR}/src/psx/inline_c.c" _px_inl)
    string(REPLACE
        "void MTC2(unsigned int value, int reg) {\n\tswitch (reg) {\n\tcase 15:"
        "void MTC2(unsigned int value, int reg) {\n\tswitch (reg) {\n\tcase 7:\n\t\tvalue = (unsigned int)(unsigned short)value;\n\t\tbreak;\n\tcase 8:\n\tcase 9:\n\tcase 10:\n\tcase 11:\n\t\tvalue = (unsigned int)(int)(short)value;\n\t\tbreak;\n\tcase 15:"
        _px_inl "${_px_inl}")
    string(REPLACE
        "void MTC2_S(int value, int reg) {\n\tswitch (reg) {\n\tcase 15:"
        "void MTC2_S(int value, int reg) {\n\tswitch (reg) {\n\tcase 7:\n\t\tvalue = (int)(unsigned short)value;\n\t\tbreak;\n\tcase 8:\n\tcase 9:\n\tcase 10:\n\tcase 11:\n\t\tvalue = (int)(short)value;\n\t\tbreak;\n\tcase 15:"
        _px_inl "${_px_inl}")
    file(WRITE "${PSYCROSS_PATCHED}/src/psx/inline_c.c" "${_px_inl}")

    file(GLOB_RECURSE PSYCROSS_SRCS "${PSYCROSS_DIR}/src/*.c" "${PSYCROSS_DIR}/src/*.cpp")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "/tests/")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "PsyX_SPUAL\\.cpp$")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "/src/render/glad\\.c$")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "/src/gpu/PsyX_GPU\\.cpp$")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "/src/gte/PsyX_GTE\\.cpp$")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "/src/audio/PsyX_audio\\.cpp$")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "/src/audio/PsyX_audio_sdl\\.cpp$")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "/src/render/PsyX_render\\.cpp$")
    list(FILTER PSYCROSS_SRCS EXCLUDE REGEX "/src/psx/inline_c\\.c$")
    list(APPEND PSYCROSS_SRCS "${PSYCROSS_PATCHED}/src/gpu/PsyX_GPU.cpp" "${PSYCROSS_PATCHED}/src/gte/PsyX_GTE.cpp" "${PSYCROSS_PATCHED}/src/audio/PsyX_audio.cpp" "${PSYCROSS_PATCHED}/src/audio/PsyX_audio_sdl.cpp" "${PSYCROSS_PATCHED}/src/render/PsyX_render.cpp" "${PSYCROSS_PATCHED}/src/psx/inline_c.c")
    add_library(psycross_static STATIC ${PSYCROSS_SRCS})
    target_include_directories(psycross_static BEFORE PUBLIC "${CMAKE_SOURCE_DIR}/include/psycross_first" "${PSYCROSS_PATCHED}/include")
    target_include_directories(psycross_static PUBLIC "${PSYCROSS_DIR}/include" "${PSYCROSS_DIR}/include/PsyX")
    target_include_directories(psycross_static PRIVATE "${PSYCROSS_DIR}/include/psx" "${PSYCROSS_DIR}/src" "${PSYCROSS_DIR}/src/gpu" "${PSYCROSS_DIR}/src/gte" "${PSYCROSS_DIR}/src/audio" "${PSYCROSS_DIR}/src/render")
    set(MGS_EM_FLAGS "-sUSE_SDL=2")
    target_compile_options(psycross_static PRIVATE ${MGS_EM_FLAGS} -w)
    set_source_files_properties(${PSYCROSS_SRCS} PROPERTIES COMPILE_DEFINITIONS "static_assert=_Static_assert")
    # Emscripten's OpenAL lacks the multichannel AL_EXT_MCFORMATS enums and
    # <string.h> does not pull in strcasecmp.
    target_compile_definitions(psycross_static PRIVATE
        AL_FORMAT_QUAD16=0x1205 AL_FORMAT_51CHN16=0x120B AL_FORMAT_71CHN16=0x1211
        # PsyCross only offers GLES2 shaders on Emscripten; its GLES3 path
        # (selected by the __RPI__ branch) maps onto WebGL2.
        __RPI__=1)
    target_compile_options(psycross_static PRIVATE -include ${CMAKE_SOURCE_DIR}/include/em_psycross_compat.h)
else()
    add_subdirectory(${PSYCROSS_DIR} ${CMAKE_BINARY_DIR}/psycross)
    find_package(SDL2 REQUIRED)
endif()

# =============================================================================
# Game sources (main executable, no stage overlays yet)
# =============================================================================
set(DECOMP_DIR "${CMAKE_SOURCE_DIR}/../source")

# Exactly the objects of the retail main executable (SLPM_862.47), derived
# from build/linker_command_file.txt by tools/gen_main_sources.py.
set(MGS_ROOT "${CMAKE_SOURCE_DIR}/..")
include("${CMAKE_SOURCE_DIR}/cmake/main_sources.cmake")
set(GAME_SOURCES ${MGS_MAIN_SOURCES})
# Sources listed in pc_port/excluded_sources.txt (one regex per line) are
# replaced by PC implementations.
if(EXISTS "${CMAKE_SOURCE_DIR}/excluded_sources.txt")
    file(STRINGS "${CMAKE_SOURCE_DIR}/excluded_sources.txt" _excl REGEX "^[^#]")
    foreach(_re ${_excl})
        list(FILTER GAME_SOURCES EXCLUDE REGEX "${_re}")
    endforeach()
endif()

file(GLOB_RECURSE PC_PORT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.c"
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

# Compile settings shared by every target built from decomp sources.
function(mgs_game_settings tgt)
    target_compile_definitions(${tgt} PRIVATE MGS_PC_PORT INTEGRAL "static_assert=_Static_assert")
    if(MGS_HD_MODELS)
        target_compile_definitions(${tgt} PRIVATE MGS_PC_HD_MODELS)
    endif()
    target_include_directories(${tgt} PRIVATE
        "${CMAKE_SOURCE_DIR}/include"          # PC overrides, searched first
        "${DECOMP_DIR}"
        "${DECOMP_DIR}/include"
        "${DECOMP_DIR}/mts"
        "${PSYCROSS_DIR}/include/psx"
        "${PSYCROSS_DIR}/include")
    target_compile_options(${tgt} PRIVATE
        -w -Wno-implicit-function-declaration -Wno-int-conversion
        -Wno-incompatible-pointer-types -Wno-return-mismatch
        -funsigned-char -fcommon -ferror-limit=0
        # Not-yet-typed data is a run of adjacent "int dword_xxx = ...;" that
        # the code indexes as one object: keep zero-valued ones in .data, in
        # source order (the link keeps unreferenced ones, --no-gc-sections;
        # wasm always gives each symbol its own section).
        -fno-zero-initialized-in-bss)
    if(EMSCRIPTEN)
        target_compile_options(${tgt} PRIVATE -sUSE_SDL=2)
    endif()
endfunction()

add_executable(mgs ${PC_PORT_SOURCES} ${GAME_SOURCES})
mgs_game_settings(mgs)

# Every game TU sees the PC prelude first (types, asm shims, logging).
set_source_files_properties(${GAME_SOURCES} PROPERTIES
    COMPILE_OPTIONS "-include;${CMAKE_SOURCE_DIR}/include/pc_prelude.h;-include;${CMAKE_SOURCE_DIR}/gen/sigfix.h")

# Calls whose declared prototype differs from the definition go through
# generated thunks (tools/gen_sigfix.py); wasm traps on them otherwise.
include("${CMAKE_SOURCE_DIR}/gen/sigfix.cmake")
target_sources(mgs PRIVATE "${CMAKE_SOURCE_DIR}/gen/sigfix_thunks.c")

# -----------------------------------------------------------------------------
# Stage overlays (sh1pc builds one DLL per map; on wasm they are linked in).
# Overlays reuse symbol names (every stage defines _StageCharacterEntries, and
# shared sources are linked into many overlays), so each overlay is compiled
# with a generated header renaming its global definitions to <ov>__<name>.
#   1. ovl_probe: every overlay source once, never linked -> symbol tables
#   2. tools/gen_overlay_renames.py writes gen/ovl_<ov>.h + overlay_registry.c
#   3. one object library per overlay, linked into mgs
# -----------------------------------------------------------------------------
include("${CMAKE_SOURCE_DIR}/cmake/overlay_sources.cmake")
add_library(ovl_probe OBJECT EXCLUDE_FROM_ALL ${MGS_OVL_UNIQUE_SOURCES})
mgs_game_settings(ovl_probe)
target_compile_options(ovl_probe PRIVATE -include "${CMAKE_SOURCE_DIR}/include/pc_prelude.h")

set(MGS_GEN_DIR "${CMAKE_SOURCE_DIR}/gen")
if(EXISTS "${MGS_GEN_DIR}/overlay_registry.c")
    target_sources(mgs PRIVATE "${MGS_GEN_DIR}/overlay_registry.c" "${MGS_GEN_DIR}/chara_fixups.c" "${MGS_GEN_DIR}/data_fixups.c")
    foreach(ov ${MGS_OVERLAYS})
        if(EXISTS "${MGS_GEN_DIR}/ovl_${ov}.h")
            add_library(ovl_${ov} OBJECT ${MGS_OVL_${ov}_SOURCES})
            mgs_game_settings(ovl_${ov})
            target_compile_options(ovl_${ov} PRIVATE
                "SHELL:-include ${CMAKE_SOURCE_DIR}/include/pc_prelude.h"
                "SHELL:-include ${MGS_GEN_DIR}/ovl_${ov}.h"
                "SHELL:-include ${MGS_GEN_DIR}/sigfix.h")
            target_compile_definitions(ovl_${ov} PRIVATE MGS_OVL_TOKEN=${ov})
            target_sources(mgs PRIVATE $<TARGET_OBJECTS:ovl_${ov}>)
        endif()
    endforeach()
endif()

if(EMSCRIPTEN)
    target_link_libraries(mgs PRIVATE psycross_static)
    set(MGS_WASM_LINK
        -sUSE_SDL=2 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sFULL_ES3=1 -sEMULATE_FUNCTION_POINTER_CASTS=1 -lopenal
        -sASYNCIFY=1 -sASYNCIFY_STACK_SIZE=1048576
        -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=268435456 -sMAXIMUM_MEMORY=4294967296
        -sSTACK_SIZE=4194304 -sGLOBAL_BASE=2097152 -Wl,--error-limit=0 -Wl,--no-gc-sections -lidbfs.js -sERROR_ON_UNDEFINED_SYMBOLS=0 -sWARN_ON_UNDEFINED_SYMBOLS=1 -sEXIT_RUNTIME=0 -sFORCE_FILESYSTEM=1
        -sEXPORTED_RUNTIME_METHODS=FS,callMain,ccall -sMODULARIZE=0
        "--shell-file=${CMAKE_SOURCE_DIR}/web/shell.html")
    target_link_options(mgs PRIVATE ${MGS_WASM_LINK})
    set_target_properties(mgs PROPERTIES SUFFIX ".html")
else()
    target_link_libraries(mgs PRIVATE psycross_static SDL2::SDL2)
endif()
if(EMSCRIPTEN)
elseif(APPLE)
    find_package(OpenGL REQUIRED)
    target_link_libraries(mgs PRIVATE OpenGL::GL)
elseif(UNIX)
    find_package(OpenGL REQUIRED)
    target_link_libraries(mgs PRIVATE OpenGL::GL m)
elseif(WIN32)
    target_link_libraries(mgs PRIVATE opengl32 winmm)
endif()

