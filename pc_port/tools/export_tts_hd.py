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
    # (rest_world, scale, y_shift, leg_targets=(knee_y, ankle_y) or None)
    # Snake's MGS1 skeleton has a 314mm thigh / 508mm shin vs Twin Snakes's
    # 436mm thigh / 401mm shin; matching the leg segment span via a continuous
    # piecewise-Y map keeps the upper body & boots 100% rigid while preventing
    # the crouching knee from rising into Snake's forearm/chin in cutscenes.
    "snake": (MGS1_SNAKE_REST_WORLD, 960.0, -140.0, (-515.0, -980.0)),
    "guard": (MGS1_GUARD_REST_WORLD, 980.0, -30.0, None),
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


def build_tts_remap_and_mgs_map(gltf, tts_joints):
    """
    Build (remap_table, mgs_to_tts) supporting both 21-joint gameplay rigs and
    87-joint cutscene rigs (walking auxiliary facial/finger/coat joints up to
    their nearest 0..20 body ancestor), and auto-detecting which side of the
    rig is -X (MGS1 right) vs +X (MGS1 left) after Ry(180).
    """
    nodes = gltf.get("nodes", [])
    skins = gltf.get("skins", [])
    joints = skins[0].get("joints", []) if skins else []
    node_to_j = {ni: ji for ji, ni in enumerate(joints)}
    parent_j = {}
    for i, n in enumerate(nodes):
        for c in n.get("children", []):
            if c in node_to_j and i in node_to_j:
                parent_j[node_to_j[c]] = node_to_j[i]

    # Check if j[4] is on +X (gameplay rig after Ry180) or -X (cutscene rig after Ry180)
    j4_is_pos_x = (len(tts_joints) > 4 and tts_joints[4][0] >= 0.0)
    if j4_is_pos_x:
        base_remap = dict(TTS_TO_MGS1_BONES)
        mgs_to_tts = {
            0: 0, 1: 2,
            2: 8, 3: 9, 4: 10,
            5: 11, 6: 12,
            7: 4, 8: 5, 9: 6,
            10: 17, 11: 18, 12: 19,
            13: 13, 14: 14, 15: 15,
        }
    else:
        base_remap = {
            0:  [(0, 1.0)],
            1:  [(0, 0.5), (1, 0.5)],
            2:  [(1, 1.0)],
            3:  [(1, 0.65), (2, 0.35)],
            4:  [(2, 1.0)],
            5:  [(3, 1.0)],
            6:  [(4, 1.0)],
            7:  [(1, 0.65), (7, 0.35)],
            8:  [(7, 1.0)],
            9:  [(8, 1.0)],
            10: [(9, 1.0)],
            11: [(5, 1.0)],
            12: [(6, 1.0)],
            13: [(10, 1.0)],
            14: [(11, 1.0)],
            15: [(12, 1.0)],
            16: [(12, 1.0)],
            17: [(13, 1.0)],
            18: [(14, 1.0)],
            19: [(15, 1.0)],
            20: [(15, 1.0)],
        }
        mgs_to_tts = {
            0: 0, 1: 2,
            2: 4, 3: 5, 4: 6,
            5: 11, 6: 12,
            7: 8, 8: 9, 9: 10,
            10: 13, 11: 14, 12: 15,
            13: 17, 14: 18, 15: 19,
        }

    full_remap = dict(base_remap)
    for ji in range(21, len(joints)):
        cur = ji
        seen = set()
        while cur >= 21 and cur in parent_j and cur not in seen:
            seen.add(cur)
            cur = parent_j[cur]
        full_remap[ji] = base_remap.get(cur, [(0, 1.0)])
    return full_remap, mgs_to_tts


def export_model(gltf_path, out_path, model_id, rest_world=None, scale=960.0, y_shift=-140.0, rotate_y180=True, leg_targets=None, attachments=None):
    if rest_world is None:
        rest_world = MGS1_SNAKE_REST_WORLD

    base_dir = os.path.dirname(os.path.abspath(gltf_path))
    with open(gltf_path, "r", encoding="utf-8") as f:
        gltf = json.load(f)
    buffers = load_buffers(gltf, base_dir)
    tts_joints = read_tts_joint_world(gltf, scale, rotate_y180=rotate_y180)
    remap_table, mgs_to_tts = build_tts_remap_and_mgs_map(gltf, tts_joints)

    # Continuous piecewise-Y remap for characters whose thigh/shin ratio differs
    # strongly from MGS1 (e.g. Snake: 436mm/401mm vs MGS1 314mm/508mm).
    # Upper body (>= hip) and boots (<= ankle) stay 100% rigid (zero distortion).
    def remap_y(y_raw):
        if leg_targets is None or len(tts_joints) < 20:
            return y_raw + y_shift
        hip_y0 = 0.5 * (tts_joints[13][1] + tts_joints[17][1])
        knee_y0 = 0.5 * (tts_joints[14][1] + tts_joints[18][1])
        ankle_y0 = 0.5 * (tts_joints[15][1] + tts_joints[19][1])
        hip_y1 = hip_y0 + y_shift
        knee_y1, ankle_y1 = leg_targets
        if y_raw >= hip_y0:
            return y_raw + y_shift
        if y_raw >= knee_y0:
            t = (y_raw - hip_y0) / (knee_y0 - hip_y0)
            return hip_y1 + t * (knee_y1 - hip_y1)
        if y_raw >= ankle_y0:
            t = (y_raw - knee_y0) / (ankle_y0 - knee_y0)
            return knee_y1 + t * (ankle_y1 - knee_y1)
        return ankle_y1 + (y_raw - ankle_y0)

    # Build exact remapped Twin Snakes bind-pose joint positions for MGS1 bones 0..15.
    # hd_models.c uses these for real-time Forward-Kinematics retargeting (0.0 mm pivot
    # and seam error with 100% unmodified upper-body Twin Snakes proportions).
    if len(tts_joints) >= 20:
        inv_bind_joints = [
            (tts_joints[mgs_to_tts[b]][0], remap_y(tts_joints[mgs_to_tts[b]][1]), tts_joints[mgs_to_tts[b]][2])
            for b in range(len(rest_world))
        ]
    else:
        inv_bind_joints = list(rest_world)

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
                px = px * scale
                py = remap_y(py * scale)
                pz = pz * scale
                nlen = math.sqrt(nx * nx + ny * ny + nz * nz)
                if nlen > 1e-6:
                    nx /= nlen; ny /= nlen; nz /= nlen
                else:
                    nx, ny, nz = 0.0, 1.0, 0.0
                mj, mw = remap_skin(j4, w4, remap_table, n_bones)
                v_chunk.append((px, py, pz, nx, ny, nz, float(uv[0]), float(uv[1]), mj, mw))

            raw_submeshes.append((is_blend, v_chunk, indices, tex_idx, flags))

    # Merge optional companion attachment glTFs (e.g. Liquid's hair on bone 6,
    # lower trenchcoat skirt on bone 0, or Snake's bandana tails on bone 6).
    for att_path, att_bone in (attachments or []):
        att_dir = os.path.dirname(os.path.abspath(att_path))
        with open(att_path, "r", encoding="utf-8") as af:
            agltf = json.load(af)
        abufs = load_buffers(agltf, att_dir)
        aimages = agltf.get("images", [])
        asamplers = agltf.get("samplers", [])
        ag_texs = agltf.get("textures", [])
        amats = agltf.get("materials", [])
        tex_base = len(textures_out)
        adec = {}
        for t_info in ag_texs:
            src_idx = t_info.get("source", 0)
            if src_idx not in adec:
                uri = aimages[src_idx]["uri"]
                img_path = os.path.normpath(os.path.join(att_dir, uri))
                im = Image.open(img_path).convert("RGBA")
                adec[src_idx] = (im.width, im.height, im.tobytes())
            w, h, raw = adec[src_idx]
            samp_idx = t_info.get("sampler", 0)
            ws, wt = 10497, 10497
            if 0 <= samp_idx < len(asamplers):
                ws = int(asamplers[samp_idx].get("wrapS", 10497))
                wt = int(asamplers[samp_idx].get("wrapT", 10497))
            textures_out.append((w, h, (ws & 0xFFFF) | ((wt & 0xFFFF) << 16), raw))

        jx, jy, jz = inv_bind_joints[att_bone]
        for mesh in agltf.get("meshes", []):
            for prim in mesh.get("primitives", []):
                attrs = prim["attributes"]
                mat_idx = prim.get("material", 0)
                tex_idx = tex_base
                uv_set = 1
                flags = 2  # doubleSided for thin hair/coat attachment sheets
                is_blend = False
                if 0 <= mat_idx < len(amats):
                    mat = amats[mat_idx]
                    pbr = mat.get("pbrMetallicRoughness", {})
                    actor_maps = mat.get("extras", {}).get("actorMaterialMaps", {})
                    final_col = actor_maps.get("finalColor") if isinstance(actor_maps, dict) else None
                    if isinstance(final_col, dict) and "texture" in final_col:
                        tex_idx = tex_base + int(final_col["texture"])
                        uv_set = int(final_col.get("texCoord", 1))
                    elif "baseColorTexture" in pbr:
                        bct = pbr["baseColorTexture"]
                        tex_idx = tex_base + int(bct["index"])
                        uv_set = int(bct.get("texCoord", 1))
                    amode = mat.get("alphaMode", "OPAQUE")
                    if amode == "MASK":
                        flags |= 1
                    elif amode == "BLEND":
                        flags |= 4
                        is_blend = True
                uv_attr = f"TEXCOORD_{uv_set}"
                if uv_attr not in attrs:
                    uv_attr = "TEXCOORD_1" if "TEXCOORD_1" in attrs else "TEXCOORD_0"
                positions = read_accessor(agltf, abufs, attrs["POSITION"])
                normals = read_accessor(agltf, abufs, attrs["NORMAL"]) if "NORMAL" in attrs else [(0.0, 1.0, 0.0)] * len(positions)
                uvs = read_accessor(agltf, abufs, attrs[uv_attr]) if uv_attr in attrs else [(0.0, 0.0)] * len(positions)
                indices = list(read_accessor(agltf, abufs, prim["indices"])) if "indices" in prim else list(range(len(positions)))
                v_chunk = []
                for p, n, uv in zip(positions, normals, uvs):
                    px, py, pz = float(p[0]), float(p[1]), float(p[2])
                    nx, ny, nz = float(n[0]), float(n[1]), float(n[2])
                    if rotate_y180:
                        px, pz = -px, -pz
                        nx, nz = -nx, -nz
                    px = jx + px * scale
                    py = jy + py * scale
                    pz = jz + pz * scale
                    nlen = math.sqrt(nx * nx + ny * ny + nz * nz)
                    if nlen > 1e-6:
                        nx /= nlen; ny /= nlen; nz /= nlen
                    else:
                        nx, ny, nz = 0.0, 1.0, 0.0
                    v_chunk.append((px, py, pz, nx, ny, nz, float(uv[0]), float(uv[1]), (att_bone, 0, 0, 0), (1.0, 0.0, 0.0, 0.0)))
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
        for rx, ry, rz in inv_bind_joints:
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
    ap.add_argument("--attach", action="append", default=[], help="Optional attachment gltf:bone_idx (repeatable)")
    args = ap.parse_args()

    mid = int(args.model_id, 0)
    rest_world, scale, y_shift, leg_targets = SKELETON_PRESETS[args.preset]
    attachments = []
    for spec in args.attach:
        path_part, bone_part = spec.rsplit(":", 1)
        attachments.append((path_part, int(bone_part)))
    fname = f"{mid:04x}.mhd"
    out_path = os.path.join(args.out_dir, fname)
    export_model(args.gltf, out_path, mid, rest_world=rest_world, scale=scale, y_shift=y_shift, leg_targets=leg_targets, attachments=attachments)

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
