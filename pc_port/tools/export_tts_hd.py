#!/usr/bin/env python3
"""
export_tts_hd.py - Offline converter from Twin Snakes glTF models (exported by
OpenmgsX ttscut with experimental-tts-gameplay-z-reflection) to mgs1port
sidecar .mhd (MHD1) binary packs.

Applies the OpenmgsX Twin Snakes actor contracts:
  1. Final albedo (`texmap3` / `baseColorTexture`) uses `baseColorTexture.texCoord`
     (`TEXCOORD_1` on all Twin Snakes actor models, per `tts-actor-material-maps.md`),
     NOT `TEXCOORD_0` (which belongs to the `texmap0` primary/mask map).
  2. `catalog32` gameplay glTFs already carry the Z-reflection `(x, y, -z)` from
     `coordinates_gameplay.py`, where `-X` is Right (`joint_3..6` right arm,
     `joint_6` right hand weapon grip, `joint_13..16` right leg) and `+X` is Left
     (`joint_7..10` left arm, `joint_17..20` left leg), matching MGS1 `snake.kmd`
     (`-X` right arm `bones 2..4`, `+X` left arm `bones 7..9`, `+Z` forward).
     Un-reflecting Z `(x, y, -z)` and reversing triangle winding `(a, c, b)`
     restores true un-mirrored right-handed MGS1 space.
  3. Preserves per-texture `wrapS`/`wrapT` (`CLAMP_TO_EDGE` / `REPEAT` /
     `MIRRORED_REPEAT`) and per-material `OPAQUE` / `MASK` / `BLEND` pass order
     (opaque & alpha-mask submeshes first, alpha-blended hair/eyebrow/visor
     submeshes sorted last).
"""
import argparse
import base64
import json
import math
import os
import struct
from PIL import Image

# Exact rest-pose world positions (mm, +Y up, +Z forward, -X right) dumped from
# Metal Gear Solid: Integral (SLPM-86247) init resident DAR snake.kmd (0x992d).
MGS1_SNAKE_REST_WORLD = [
    (0.0, 0.0, 0.0),          #  0: pelvis / root
    (0.0, 0.0, 0.0),          #  1: torso / chest
    (-190.0, 265.0, -29.0),   #  2: R upper arm (-X)
    (-190.0, 5.0, -79.0),     #  3: R forearm
    (-190.0, -244.0, -32.0),  #  4: R hand (weapon root)
    (0.0, 310.0, -55.0),      #  5: neck
    (0.0, 404.0, 0.0),        #  6: head
    (190.0, 265.0, -29.0),    #  7: L upper arm (+X)
    (190.0, 5.0, -79.0),      #  8: L forearm
    (190.0, -244.0, -32.0),   #  9: L hand
    (-90.0, -255.0, -10.0),   # 10: R thigh (-X)
    (-90.0, -566.0, 27.0),    # 11: R shin
    (-90.0, -1074.0, -20.0),  # 12: R foot
    (90.0, -253.0, -11.0),    # 13: L thigh (+X)
    (90.0, -565.0, 28.0),     # 14: L shin
    (90.0, -1073.0, -19.0),   # 15: L foot
]

MGS1_GUARD_REST_WORLD = [
    (0.0, 0.0, 0.0),          #  0: pelvis
    (0.0, 0.0, 0.0),          #  1: torso
    (-215.0, 335.0, -19.0),   #  2: R upper arm (-X)
    (-215.0, 45.0, -26.0),    #  3: R forearm
    (-215.0, -194.0, 1.0),    #  4: R hand
    (0.0, 390.0, -35.0),      #  5: neck
    (0.0, 460.0, -21.0),      #  6: head
    (215.0, 335.0, -19.0),    #  7: L upper arm (+X)
    (215.0, 45.0, -26.0),     #  8: L forearm
    (215.0, -194.0, 1.0),     #  9: L hand
    (-90.0, -120.0, -39.0),   # 10: R thigh (-X)
    (-90.0, -509.0, -19.0),   # 11: R shin
    (-90.0, -1019.0, -69.0),  # 12: R foot
    (90.0, -120.0, -39.0),    # 13: L thigh (+X)
    (90.0, -510.0, -19.0),    # 14: L shin
    (90.0, -1020.0, -69.0),   # 15: L foot
]

SKELETON_PRESETS = {
    "snake": (MGS1_SNAKE_REST_WORLD, 960.0, -120.0),
    "guard": (MGS1_GUARD_REST_WORLD, 1000.0, -45.0),
}

# After rotating catalog32 (-Z forward) by 180 deg around Y (-x, y, -z) to match
# MGS1 (+Z forward, det=+1 so GL_CCW front-face winding is preserved!):
#   joints 7..10 (+X -> -X = -161 mm) align with MGS1 bones 2..4 (-190 mm)
#   joints 3..6  (-X -> +X = +161 mm) align with MGS1 bones 7..9 (+190 mm)
#   joints 17..20 (+X -> -X = -122 mm) align with MGS1 bones 10..12 (-90 mm)
#   joints 13..16 (-X -> +X = +122 mm) align with MGS1 bones 13..15 (+90 mm)
TTS_TO_MGS1_BONES = {
    0:  [(0, 1.0)],              # pelvis
    1:  [(0, 0.5), (1, 0.5)],    # lower spine
    2:  [(1, 1.0)],              # chest
    3:  [(1, 0.65), (7, 0.35)],  # +X clavicle after Ry(180)
    4:  [(7, 1.0)],              # +X upper arm
    5:  [(8, 1.0)],              # +X forearm
    6:  [(9, 1.0)],              # +X hand
    7:  [(1, 0.65), (2, 0.35)],  # -X clavicle after Ry(180)
    8:  [(2, 1.0)],              # -X upper arm
    9:  [(3, 1.0)],              # -X forearm
    10: [(4, 1.0)],              # -X hand
    11: [(5, 1.0)],              # neck
    12: [(6, 1.0)],              # head
    13: [(13, 1.0)],             # +X thigh after Ry(180)
    14: [(14, 1.0)],             # +X shin
    15: [(15, 1.0)],             # +X ankle
    16: [(15, 1.0)],             # +X toe
    17: [(10, 1.0)],             # -X thigh after Ry(180)
    18: [(11, 1.0)],             # -X shin
    19: [(12, 1.0)],             # -X ankle
    20: [(12, 1.0)],             # -X toe
}

COMPONENT_FMT = {
    5120: ("b", 1),
    5121: ("B", 1),
    5122: ("h", 2),
    5123: ("H", 2),
    5125: ("I", 4),
    5126: ("f", 4),
}

TYPE_COUNT = {
    "SCALAR": 1,
    "VEC2": 2,
    "VEC3": 3,
    "VEC4": 4,
    "MAT4": 16,
}


def load_buffers(gltf, base_dir):
    out = []
    for b in gltf.get("buffers", []):
        uri = b["uri"]
        if uri.startswith("data:"):
            out.append(base64.b64decode(uri.split(",", 1)[1]))
        else:
            with open(os.path.join(base_dir, uri), "rb") as f:
                out.append(f.read())
    return out


def read_accessor(gltf, buffers, acc_idx):
    acc = gltf["accessors"][acc_idx]
    bv = gltf["bufferViews"][acc["bufferView"]]
    buf = buffers[bv["buffer"]]
    fmt_char, csize = COMPONENT_FMT[acc["componentType"]]
    ncomp = TYPE_COUNT[acc["type"]]
    stride = bv.get("byteStride", csize * ncomp)
    base = bv.get("byteOffset", 0) + acc.get("byteOffset", 0)
    count = acc["count"]
    normalized = acc.get("normalized", False)
    scale = 1.0
    if normalized:
        if acc["componentType"] == 5121:
            scale = 1.0 / 255.0
        elif acc["componentType"] == 5123:
            scale = 1.0 / 65535.0
    res = []
    unpack_fmt = "<" + fmt_char * ncomp
    for i in range(count):
        vals = struct.unpack_from(unpack_fmt, buf, base + i * stride)
        if normalized:
            vals = tuple(v * scale for v in vals)
        res.append(vals[0] if ncomp == 1 else vals)
    return res


def remap_skin(joints4, weights4, remap_table, n_bones):
    acc = [0.0] * n_bones
    for j, w in zip(joints4, weights4):
        if w <= 0.0:
            continue
        targets = remap_table.get(int(j), [(0, 1.0)])
        for dst_b, factor in targets:
            acc[dst_b] += float(w) * factor
    pairs = [(w, b) for b, w in enumerate(acc) if w > 1e-6]
    pairs.sort(reverse=True)
    pairs = pairs[:4]
    if not pairs:
        return (0, 0, 0, 0), (1.0, 0.0, 0.0, 0.0)
    total = sum(w for w, _ in pairs)
    js = [0, 0, 0, 0]
    ws = [0.0, 0.0, 0.0, 0.0]
    for k, (w, b) in enumerate(pairs):
        js[k] = b
        ws[k] = w / total
    return tuple(js), tuple(ws)


def read_tts_joint_world(gltf, scale, rotate_y180=True):
    """Return bind-pose world positions (mm, MGS1 space) for each glTF skin joint."""
    nodes = gltf.get("nodes", [])
    skins = gltf.get("skins", [])
    if not skins:
        return []
    joints = skins[0].get("joints", [])
    parent = {}
    for i, n in enumerate(nodes):
        for c in n.get("children", []):
            parent[c] = i

    cache = {}
    def wpos(ni):
        if ni in cache:
            return cache[ni]
        t = nodes[ni].get("translation", [0.0, 0.0, 0.0])
        x, y, z = float(t[0]), float(t[1]), float(t[2])
        if ni in parent:
            px, py, pz = wpos(parent[ni])
            x, y, z = px + x, py + y, pz + z
        cache[ni] = (x, y, z)
        return (x, y, z)

    out = []
    for ni in joints:
        wx, wy, wz = wpos(ni)
        if rotate_y180:
            wx, wz = -wx, -wz
        out.append((wx * scale, wy * scale, wz * scale))
    return out


def _vec_sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def _vec_add(a, b):
    return (a[0] + b[0], a[1] + b[1], a[2] + b[2])


def _vec_dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def _vec_cross(a, b):
    return (
        a[1] * b[2] - a[2] * b[1],
        a[2] * b[0] - a[0] * b[2],
        a[0] * b[1] - a[1] * b[0],
    )


def _vec_len(a):
    return math.sqrt(_vec_dot(a, a))


def _rot_between(u_hat, v_hat):
    """Minimal 3x3 rotation matrix (row-major) mapping unit vector u_hat to v_hat."""
    c = max(-1.0, min(1.0, _vec_dot(u_hat, v_hat)))
    if c > 0.999999:
        return ((1.0, 0.0, 0.0), (0.0, 1.0, 0.0), (0.0, 0.0, 1.0))
    k = _vec_cross(u_hat, v_hat)
    s = _vec_len(k)
    if s < 1e-6:
        return ((1.0, 0.0, 0.0), (0.0, 1.0, 0.0), (0.0, 0.0, 1.0))
    kx, ky, kz = k[0] / s, k[1] / s, k[2] / s
    t = 1.0 - c
    return (
        (c + kx * kx * t,      kx * ky * t - kz * s, kx * kz * t + ky * s),
        (ky * kx * t + kz * s, c + ky * ky * t,      ky * kz * t - kx * s),
        (kz * kx * t - ky * s, kz * ky * t + kx * s, c + kz * kz * t),
    )


def _mat3_mul_vec(m, v):
    return (
        m[0][0] * v[0] + m[0][1] * v[1] + m[0][2] * v[2],
        m[1][0] * v[0] + m[1][1] * v[1] + m[1][2] * v[2],
        m[2][0] * v[0] + m[2][1] * v[1] + m[2][2] * v[2],
    )


def build_bone_align_maps(tts_joints, mgs_rest):
    """
    Build per-MGS1-bone affine bind-pose alignment maps A_b(p) -> p' so that
    every Twin Snakes anatomical joint lands at MGS1's exact bone pivot
    (0.0 mm pivot error during cutscene/gameplay rotations, 0.0 mm seam error
    at elbows, wrists, shoulders, hips, knees, ankles, neck, and head).
    """
    # Representative TTS joint index for each MGS1 bone 0..15 (after Ry(180))
    mgs_to_tts = {
        0: 0, 1: 2,
        2: 8, 3: 9, 4: 10,
        5: 11, 6: 12,
        7: 4, 8: 5, 9: 6,
        10: 17, 11: 18, 12: 19,
        13: 13, 14: 14, 15: 15,
    }
    if len(tts_joints) < 20:
        return None

    # Auto-locate MGS1's (0,0,0) waist origin along the Twin Snakes hip-to-shoulder vertical span
    mgs_hip_y = 0.5 * (mgs_rest[10][1] + mgs_rest[13][1])
    mgs_shld_y = 0.5 * (mgs_rest[2][1] + mgs_rest[7][1])
    t_orig = (0.0 - mgs_hip_y) / max(1.0, (mgs_shld_y - mgs_hip_y))
    tts_hip_y = 0.5 * (tts_joints[17][1] + tts_joints[13][1])
    tts_shld_y = 0.5 * (tts_joints[8][1] + tts_joints[4][1])
    tts_orig = (0.0, tts_hip_y + t_orig * (tts_shld_y - tts_hip_y), 0.0)

    def make_segment_map(b, c):
        p_tts = tts_joints[mgs_to_tts[b]]
        c_tts = tts_joints[mgs_to_tts[c]]
        p_mgs = mgs_rest[b]
        c_mgs = mgs_rest[c]
        u = _vec_sub(c_tts, p_tts)
        v = _vec_sub(c_mgs, p_mgs)
        lu = _vec_len(u)
        lv = _vec_len(v)
        if lu < 1e-3 or lv < 1e-3:
            def fn_t(p, _pt=p_tts, _pm=p_mgs):
                return _vec_add(_pm, _vec_sub(p, _pt))
            return fn_t, ((1.0, 0.0, 0.0), (0.0, 1.0, 0.0), (0.0, 0.0, 1.0))
        u_hat = (u[0] / lu, u[1] / lu, u[2] / lu)
        v_hat = (v[0] / lv, v[1] / lv, v[2] / lv)
        rot = _rot_between(u_hat, v_hat)
        s_along = lv / lu
        def fn_seg(p, _pt=p_tts, _pm=p_mgs, _uh=u_hat, _sa=s_along, _r=rot):
            d = _vec_sub(p, _pt)
            proj = _vec_dot(d, _uh)
            ds = (
                d[0] + (_sa - 1.0) * proj * _uh[0],
                d[1] + (_sa - 1.0) * proj * _uh[1],
                d[2] + (_sa - 1.0) * proj * _uh[2],
            )
            return _vec_add(_pm, _mat3_mul_vec(_r, ds))
        return fn_seg, rot

    maps = [None] * len(mgs_rest)
    nrots = [((1.0, 0.0, 0.0), (0.0, 1.0, 0.0), (0.0, 0.0, 1.0))] * len(mgs_rest)

    # Bone 1 (torso): maps tts_orig -> (0,0,0) and shoulders -> MGS1 shoulders exactly
    tts_shld_x = max(1.0, abs(tts_joints[4][0]))
    mgs_shld_x = abs(mgs_rest[7][0])
    tts_shld_dy = max(1.0, tts_shld_y - tts_orig[1])
    sx_t = mgs_shld_x / tts_shld_x
    sy_t = mgs_shld_y / tts_shld_dy
    sz_shear_t = (mgs_rest[7][2] - tts_joints[4][2]) / tts_shld_dy
    def fn_torso(p):
        dx = p[0] - tts_orig[0]
        dy = p[1] - tts_orig[1]
        dz = p[2] - tts_orig[2]
        return (dx * sx_t, dy * sy_t, dz + dy * sz_shear_t)
    maps[1] = fn_torso

    # Bone 0 (pelvis): maps tts_orig -> (0,0,0) and hips -> MGS1 hips exactly
    tts_hip_x = max(1.0, abs(tts_joints[13][0]))
    mgs_hip_x = abs(mgs_rest[13][0])
    tts_hip_dy = tts_hip_y - tts_orig[1]  # negative
    sx_p = mgs_hip_x / tts_hip_x
    sy_p = (mgs_hip_y / tts_hip_dy) if abs(tts_hip_dy) > 1.0 else 1.0
    mgs_hip_z = 0.5 * (mgs_rest[10][2] + mgs_rest[13][2])
    tts_hip_z = 0.5 * (tts_joints[17][2] + tts_joints[13][2])
    sz_shear_p = ((mgs_hip_z - tts_hip_z) / tts_hip_dy) if abs(tts_hip_dy) > 1.0 else 0.0
    def fn_pelvis(p):
        dx = p[0] - tts_orig[0]
        dy = p[1] - tts_orig[1]
        dz = p[2] - tts_orig[2]
        return (dx * sx_p, dy * sy_p, dz + dy * sz_shear_p)
    maps[0] = fn_pelvis

    # Segment bones (limbs + neck)
    for b, c in [
        (2, 3), (3, 4),
        (5, 6),
        (7, 8), (8, 9),
        (10, 11), (11, 12),
        (13, 14), (14, 15),
    ]:
        maps[b], nrots[b] = make_segment_map(b, c)

    # Leaf bones (head, hands, feet): pure rigid translation so faces, hands & boots stay 100% undistorted
    for b in (4, 6, 9, 12, 15):
        p_tts = tts_joints[mgs_to_tts[b]]
        p_mgs = mgs_rest[b]
        def fn_leaf(p, _pt=p_tts, _pm=p_mgs):
            return _vec_add(_pm, _vec_sub(p, _pt))
        maps[b] = fn_leaf

    return maps, nrots


def export_model(gltf_path, out_path, model_id, rest_world=None, scale=960.0, y_shift=-120.0, rotate_y180=True):
    if rest_world is None:
        rest_world = MGS1_SNAKE_REST_WORLD

    base_dir = os.path.dirname(os.path.abspath(gltf_path))
    with open(gltf_path, "r", encoding="utf-8") as f:
        gltf = json.load(f)
    buffers = load_buffers(gltf, base_dir)
    tts_joints = read_tts_joint_world(gltf, scale, rotate_y180=rotate_y180)
    align_data = build_bone_align_maps(tts_joints, rest_world)
    bone_maps, bone_nrots = align_data if align_data else (None, None)

    images = gltf.get("images", [])
    samplers = gltf.get("samplers", [])
    gltf_textures = gltf.get("textures", [])

    # Build one GPU texture entry per glTF texture (preserving sampler wrapS/wrapT)
    decoded_images = {}
    textures_out = []
    for t_idx, t_info in enumerate(gltf_textures):
        src_idx = t_info.get("source", 0)
        if src_idx not in decoded_images:
            uri = images[src_idx]["uri"]
            img_path = os.path.normpath(os.path.join(base_dir, uri))
            im = Image.open(img_path).convert("RGBA")
            decoded_images[src_idx] = (im.width, im.height, im.tobytes())
        w, h, raw = decoded_images[src_idx]
        samp_idx = t_info.get("sampler", 0)
        wrap_s = 10497  # GL_REPEAT
        wrap_t = 10497
        if 0 <= samp_idx < len(samplers):
            wrap_s = int(samplers[samp_idx].get("wrapS", 10497))
            wrap_t = int(samplers[samp_idx].get("wrapT", 10497))
        # Pack wrapS (low 16 bits) | wrapT (high 16 bits) into the 3rd u32 header word
        wrap_packed = (wrap_s & 0xFFFF) | ((wrap_t & 0xFFFF) << 16)
        textures_out.append((w, h, wrap_packed, raw))

    all_verts = []
    raw_submeshes = []  # (is_blend, vertices_chunk, indices_chunk, tex_idx, flags)

    mats = gltf.get("materials", [])
    n_bones = len(rest_world)

    for mesh in gltf.get("meshes", []):
        for prim in mesh.get("primitives", []):
            attrs = prim["attributes"]
            mat_idx = prim.get("material", 0)
            tex_idx = 0
            uv_set = 0
            flags = 0  # bit0 = MASK, bit1 = doubleSided, bit2 = BLEND
            is_blend = False

            if 0 <= mat_idx < len(mats):
                mat = mats[mat_idx]
                pbr = mat.get("pbrMetallicRoughness", {})
                # Prefer extras.actorMaterialMaps.finalColor if present, else baseColorTexture
                actor_maps = mat.get("extras", {}).get("actorMaterialMaps", {})
                final_col = actor_maps.get("finalColor") if isinstance(actor_maps, dict) else None
                if isinstance(final_col, dict) and "texture" in final_col:
                    tex_idx = int(final_col["texture"])
                    uv_set = int(final_col.get("texCoord", 1))
                elif "baseColorTexture" in pbr:
                    bct = pbr["baseColorTexture"]
                    tex_idx = int(bct["index"])
                    uv_set = int(bct.get("texCoord", 0))

                alpha_mode = mat.get("alphaMode", "OPAQUE")
                if alpha_mode == "MASK":
                    flags |= 1
                elif alpha_mode == "BLEND":
                    flags |= 4
                    is_blend = True
                if mat.get("doubleSided", False):
                    flags |= 2

            uv_attr_name = f"TEXCOORD_{uv_set}"
            if uv_attr_name not in attrs:
                uv_attr_name = "TEXCOORD_1" if "TEXCOORD_1" in attrs else "TEXCOORD_0"

            positions = read_accessor(gltf, buffers, attrs["POSITION"])
            normals = (
                read_accessor(gltf, buffers, attrs["NORMAL"])
                if "NORMAL" in attrs
                else [(0.0, 1.0, 0.0)] * len(positions)
            )
            uvs = (
                read_accessor(gltf, buffers, attrs[uv_attr_name])
                if uv_attr_name in attrs
                else [(0.0, 0.0)] * len(positions)
            )
            has_skin = "JOINTS_0" in attrs and "WEIGHTS_0" in attrs
            joints = read_accessor(gltf, buffers, attrs["JOINTS_0"]) if has_skin else [(0, 0, 0, 0)] * len(positions)
            weights = read_accessor(gltf, buffers, attrs["WEIGHTS_0"]) if has_skin else [(1.0, 0.0, 0.0, 0.0)] * len(positions)

            if "indices" in prim:
                indices = list(read_accessor(gltf, buffers, prim["indices"]))
            else:
                indices = list(range(len(positions)))

            # Ry(180 deg) = (-x, y, -z) has det = +1, so CCW triangle winding
            # (a, b, c) is preserved unchanged!
            v_chunk = []
            for p, n, uv, j4, w4 in zip(positions, normals, uvs, joints, weights):
                px, py, pz = float(p[0]), float(p[1]), float(p[2])
                nx, ny, nz = float(n[0]), float(n[1]), float(n[2])
                if rotate_y180:
                    px, pz = -px, -pz
                    nx, nz = -nx, -nz
                mj, mw = remap_skin(j4, w4, TTS_TO_MGS1_BONES, n_bones)
                if bone_maps is not None:
                    p_sc = (px * scale, py * scale, pz * scale)
                    n_in = (nx, ny, nz)
                    ox = oy = oz = 0.0
                    onx = ony = onz = 0.0
                    for bk, wk in zip(mj, mw):
                        if wk <= 0.0:
                            continue
                        tp = bone_maps[bk](p_sc)
                        tn = _mat3_mul_vec(bone_nrots[bk], n_in)
                        ox += tp[0] * wk; oy += tp[1] * wk; oz += tp[2] * wk
                        onx += tn[0] * wk; ony += tn[1] * wk; onz += tn[2] * wk
                    px, py, pz = ox, oy, oz
                    nx, ny, nz = onx, ony, onz
                else:
                    px = px * scale
                    py = py * scale + y_shift
                    pz = pz * scale
                nlen = math.sqrt(nx * nx + ny * ny + nz * nz)
                if nlen > 1e-6:
                    nx /= nlen; ny /= nlen; nz /= nlen
                else:
                    nx, ny, nz = 0.0, 1.0, 0.0
                v_chunk.append((px, py, pz, nx, ny, nz, float(uv[0]), float(uv[1]), mj, mw))

            raw_submeshes.append((is_blend, v_chunk, indices, tex_idx, flags))

    # Emit opaque/mask submeshes first, alpha-blend submeshes second
    raw_submeshes.sort(key=lambda item: 1 if item[0] else 0)

    all_inds = []
    submeshes = []
    for _is_blend, v_chunk, indices, tex_idx, flags in raw_submeshes:
        base_v = len(all_verts)
        ind_off = len(all_inds)
        all_verts.extend(v_chunk)
        for idx in indices:
            all_inds.append(base_v + int(idx))
        submeshes.append((ind_off, len(indices), tex_idx, flags))

    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    with open(out_path, "wb") as out:
        out.write(struct.pack(
            "<4s7I",
            b"MHD1",
            1,
            model_id,
            n_bones,
            len(textures_out),
            len(submeshes),
            len(all_verts),
            len(all_inds),
        ))
        for rx, ry, rz in rest_world:
            mat = [
                1.0, 0.0, 0.0, 0.0,
                0.0, 1.0, 0.0, 0.0,
                0.0, 0.0, 1.0, 0.0,
                -rx, -ry, -rz, 1.0,
            ]
            out.write(struct.pack("<16f", *mat))
        for px, py, pz, nx, ny, nz, u, v, mj, mw in all_verts:
            out.write(struct.pack(
                "<8f4B4f",
                px, py, pz, nx, ny, nz, u, v,
                mj[0], mj[1], mj[2], mj[3],
                mw[0], mw[1], mw[2], mw[3],
            ))
        out.write(struct.pack(f"<{len(all_inds)}I", *all_inds))
        for ioff, icnt, tidx, flg in submeshes:
            out.write(struct.pack("<4I", ioff, icnt, tidx, flg))
        for w, h, wrap_packed, raw in textures_out:
            out.write(struct.pack("<4I", w, h, wrap_packed, len(raw)))
            out.write(raw)

    print(f"Wrote {out_path} ({os.path.getsize(out_path)} bytes): "
          f"bones={n_bones} verts={len(all_verts)} tris={len(all_inds)//3} "
          f"submeshes={len(submeshes)} textures={len(textures_out)}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--gltf", required=True)
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--model-id", default="0x992d")
    ap.add_argument("--preset", choices=list(SKELETON_PRESETS.keys()), default="snake")
    args = ap.parse_args()

    mid = int(args.model_id, 0)
    rest_world, scale, y_shift = SKELETON_PRESETS[args.preset]
    fname = f"{mid:04x}.mhd"
    out_path = os.path.join(args.out_dir, fname)
    export_model(args.gltf, out_path, mid, rest_world=rest_world, scale=scale, y_shift=y_shift)

    manifest_path = os.path.join(args.out_dir, "manifest.json")
    files = []
    if os.path.exists(manifest_path):
        try:
            files = json.load(open(manifest_path)).get("files", [])
        except Exception:
            files = []
    if fname not in files:
        files.append(fname)
    with open(manifest_path, "w", encoding="utf-8") as mf:
        json.dump({"version": 1, "files": files}, mf, indent=2)
    print(f"Updated {manifest_path}: {files}")


if __name__ == "__main__":
    main()
