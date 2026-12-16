#!/usr/bin/env python3
"""
export_tts_hd.py - Offline converter from Twin Snakes glTF models to mgs1port
sidecar .mhd (MHD1) binary packs, including 21->16 skeleton retargeting onto
MGS1 snake.kmd (0x992d).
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
    (-90.0, -255.0, -10.0),   # 10: R thigh
    (-90.0, -566.0, 27.0),    # 11: R shin
    (-90.0, -1074.0, -20.0),  # 12: R foot
    (90.0, -253.0, -11.0),    # 13: L thigh
    (90.0, -565.0, 28.0),     # 14: L shin
    (90.0, -1073.0, -19.0),   # 15: L foot
]

MGS1_GUARD_REST_WORLD = [
    (0.0, 0.0, 0.0),          #  0: pelvis
    (0.0, 0.0, 0.0),          #  1: torso
    (-215.0, 335.0, -19.0),   #  2: R upper arm
    (-215.0, 45.0, -26.0),    #  3: R forearm
    (-215.0, -194.0, 1.0),    #  4: R hand
    (0.0, 390.0, -35.0),      #  5: neck
    (0.0, 460.0, -21.0),      #  6: head
    (215.0, 335.0, -19.0),    #  7: L upper arm
    (215.0, 45.0, -26.0),     #  8: L forearm
    (215.0, -194.0, 1.0),     #  9: L hand
    (-90.0, -120.0, -39.0),   # 10: R thigh
    (-90.0, -509.0, -19.0),   # 11: R shin
    (-90.0, -1019.0, -69.0),  # 12: R foot
    (90.0, -120.0, -39.0),    # 13: L thigh
    (90.0, -510.0, -19.0),    # 14: L shin
    (90.0, -1020.0, -69.0),   # 15: L foot
]

SKELETON_PRESETS = {
    "snake": (MGS1_SNAKE_REST_WORLD, 960.0, -120.0),
    "guard": (MGS1_GUARD_REST_WORLD, 1000.0, -45.0),
}

# Retarget map from Twin Snakes Snake (00a5346d, 21 joints, rotated 180 deg Y)
# to MGS1 snake.kmd (16 bones). Each entry is a list of (mgs1_bone, weight).
TTS_TO_MGS1_SNAKE = {
    0:  [(0, 1.0)],
    1:  [(0, 0.5), (1, 0.5)],
    2:  [(1, 1.0)],
    3:  [(1, 0.65), (7, 0.35)],  # L clavicle
    4:  [(7, 1.0)],              # L upper arm
    5:  [(8, 1.0)],              # L forearm
    6:  [(9, 1.0)],              # L hand
    7:  [(1, 0.65), (2, 0.35)],  # R clavicle
    8:  [(2, 1.0)],              # R upper arm
    9:  [(3, 1.0)],              # R forearm
    10: [(4, 1.0)],              # R hand
    11: [(5, 1.0)],              # neck
    12: [(6, 1.0)],              # head
    13: [(13, 1.0)],             # L thigh
    14: [(14, 1.0)],             # L shin
    15: [(15, 1.0)],             # L ankle
    16: [(15, 1.0)],             # L toe
    17: [(10, 1.0)],             # R thigh
    18: [(11, 1.0)],             # R shin
    19: [(12, 1.0)],             # R ankle
    20: [(12, 1.0)],             # R toe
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


def export_model(gltf_path, out_path, model_id, rest_world=None, scale=960.0, y_shift=-120.0, rotate_y180=True):
    if rest_world is None:
        rest_world = MGS1_SNAKE_REST_WORLD
    base_dir = os.path.dirname(os.path.abspath(gltf_path))
    with open(gltf_path, "r", encoding="utf-8") as f:
        gltf = json.load(f)
    buffers = load_buffers(gltf, base_dir)

    # Load all images as RGBA8
    textures_rgba = []
    for img_info in gltf.get("images", []):
        uri = img_info["uri"]
        img_path = os.path.normpath(os.path.join(base_dir, uri))
        im = Image.open(img_path).convert("RGBA")
        textures_rgba.append((im.width, im.height, im.tobytes()))

    # Map texture index -> image index
    tex_to_img = [t.get("source", 0) for t in gltf.get("textures", [])]

    all_verts = []
    all_inds = []
    submeshes = []

    mats = gltf.get("materials", [])
    n_bones = len(rest_world)

    for mesh in gltf.get("meshes", []):
        for prim in mesh.get("primitives", []):
            attrs = prim["attributes"]
            positions = read_accessor(gltf, buffers, attrs["POSITION"])
            normals = (
                read_accessor(gltf, buffers, attrs["NORMAL"])
                if "NORMAL" in attrs
                else [(0.0, 1.0, 0.0)] * len(positions)
            )
            uvs = (
                read_accessor(gltf, buffers, attrs["TEXCOORD_0"])
                if "TEXCOORD_0" in attrs
                else [(0.0, 0.0)] * len(positions)
            )
            has_skin = "JOINTS_0" in attrs and "WEIGHTS_0" in attrs
            joints = read_accessor(gltf, buffers, attrs["JOINTS_0"]) if has_skin else [(0, 0, 0, 0)] * len(positions)
            weights = read_accessor(gltf, buffers, attrs["WEIGHTS_0"]) if has_skin else [(1.0, 0.0, 0.0, 0.0)] * len(positions)

            if "indices" in prim:
                indices = read_accessor(gltf, buffers, prim["indices"])
            else:
                indices = list(range(len(positions)))

            mat_idx = prim.get("material", 0)
            tex_idx = 0
            flags = 0
            if 0 <= mat_idx < len(mats):
                mat = mats[mat_idx]
                pbr = mat.get("pbrMetallicRoughness", {})
                if "baseColorTexture" in pbr:
                    t_i = pbr["baseColorTexture"]["index"]
                    if 0 <= t_i < len(tex_to_img):
                        tex_idx = tex_to_img[t_i]
                if mat.get("alphaMode") == "MASK":
                    flags |= 1
                if mat.get("doubleSided", False):
                    flags |= 2

            base_v = len(all_verts)
            ind_off = len(all_inds)

            for p, n, uv, j4, w4 in zip(positions, normals, uvs, joints, weights):
                px, py, pz = float(p[0]), float(p[1]), float(p[2])
                nx, ny, nz = float(n[0]), float(n[1]), float(n[2])
                if rotate_y180:
                    px, pz = -px, -pz
                    nx, nz = -nx, -nz
                px = px * scale
                py = py * scale + y_shift
                pz = pz * scale
                nlen = math.sqrt(nx * nx + ny * ny + nz * nz)
                if nlen > 1e-6:
                    nx /= nlen; ny /= nlen; nz /= nlen
                else:
                    nx, ny, nz = 0.0, 1.0, 0.0
                mj, mw = remap_skin(j4, w4, TTS_TO_MGS1_SNAKE, n_bones)
                all_verts.append((px, py, pz, nx, ny, nz, float(uv[0]), float(uv[1]), mj, mw))

            for idx in indices:
                all_inds.append(base_v + int(idx))

            submeshes.append((ind_off, len(indices), tex_idx, flags))

    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    with open(out_path, "wb") as out:
        # Header (32 bytes)
        out.write(struct.pack(
            "<4s7I",
            b"MHD1",
            1,
            model_id,
            n_bones,
            len(textures_rgba),
            len(submeshes),
            len(all_verts),
            len(all_inds),
        ))
        # Inverse bind matrices: pure translation T(-rest_world[b]), column-major
        for rx, ry, rz in rest_world:
            mat = [
                1.0, 0.0, 0.0, 0.0,
                0.0, 1.0, 0.0, 0.0,
                0.0, 0.0, 1.0, 0.0,
                -rx, -ry, -rz, 1.0,
            ]
            out.write(struct.pack("<16f", *mat))
        # Vertices (52 bytes each: 8f + 4B + 4f)
        for px, py, pz, nx, ny, nz, u, v, mj, mw in all_verts:
            out.write(struct.pack(
                "<8f4B4f",
                px, py, pz, nx, ny, nz, u, v,
                mj[0], mj[1], mj[2], mj[3],
                mw[0], mw[1], mw[2], mw[3],
            ))
        # Indices (uint32)
        out.write(struct.pack(f"<{len(all_inds)}I", *all_inds))
        # Submeshes (16 bytes each)
        for ioff, icnt, tidx, flg in submeshes:
            out.write(struct.pack("<4I", ioff, icnt, tidx, flg))
        # Textures
        for w, h, raw in textures_rgba:
            out.write(struct.pack("<4I", w, h, 0, len(raw)))
            out.write(raw)

    print(f"Wrote {out_path} ({os.path.getsize(out_path)} bytes): "
          f"bones={n_bones} verts={len(all_verts)} tris={len(all_inds)//3} "
          f"submeshes={len(submeshes)} textures={len(textures_rgba)}")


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
