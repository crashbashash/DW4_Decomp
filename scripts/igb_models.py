#!/usr/bin/env python3
"""igb_models.py: the models in an .igb file (docs/engine/model-format.md), as a list or as .obj files.

    igb_models.py NDMW.AFS:621                        a line for each geometry attribute
    igb_models.py NDMW.AFS:621 --out-dir geom/        every model as an .obj file
    igb_models.py NDMW.AFS:621 --id 13842 --out-dir . the model of one vertex array
    igb_models.py NDMW.AFS --check                    in every file, streams and primitives fit the vertex counts
"""
import argparse
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import igb  # noqa: E402

TRIANGLES, TRIANGLE_STRIPS = 3, 4
POSITIONS, NORMALS, COLOURS, TEXCOORDS = 0, 1, 2, 11       # slots of igVertexArray._vdata

Model = collections.namedtuple("Model", "attr array name kind primitives lengths indices vertices streams")


def shape_names(f):
    """{geometry attribute id: the name of the igGeometry it hangs on}"""
    out = {}
    for shape in f.of("igGeometry"):
        if shape.name:
            for attr in f.refs(f.get(shape, "_attributes")):
                if attr is not None and attr.cls == "igGeometryAttr1_5":
                    out[attr.id] = shape.name
    return out


def models(f):
    names = shape_names(f)
    for attr in f.of("igGeometryAttr1_5"):
        array = f.get(attr, "_vertexArray")
        if array is None:
            continue
        lengths = f.get(attr, "_stripLengths")
        indices, slots = f.get(attr, "_indexArray"), f.get(array, "_vdata")
        yield Model(attr, array, names.get(attr.id, ""), attr.fields["_primType"], attr.fields["_numPrims"],
                    f.words(f.get(lengths, "_lengthData")) if lengths is not None else (),
                    f.words(f.get(indices, "_indexData"), "H") if indices is not None else (), array.fields["_numVerts"],
                    [f.ref(n) for n in f.words(slots)] if slots is not None else [])


def stream(f, model, slot, width):
    """A stream of floats, `width` a vertex; [] when the model has none."""
    block = model.streams[slot] if slot < len(model.streams) else None
    return [] if block is None else list(struct.iter_unpack("<%df" % width, f.bytes(block)))


def triangles(model):
    """The triangles as numbers of vertices."""
    corners = model.indices or range(model.vertices)
    if model.kind == TRIANGLES:
        return [corners[i:i + 3] for i in range(0, 3 * model.primitives, 3)]
    out, first = [], 0
    for length in model.lengths:
        # every second triangle of a strip has its first two corners exchanged, so all face the same way
        out += [(corners[first + k + (k & 1)], corners[first + k + 1 - (k & 1)], corners[first + k + 2])
                for k in range(length - 2)]
        first += length
    return out


def problem(f, model):
    """What does not fit in a model, or None."""
    corners = len(model.indices) or model.vertices
    if model.indices and max(model.indices) >= model.vertices:
        return "an index of %d" % max(model.indices)
    if model.kind == TRIANGLE_STRIPS and (sum(model.lengths) != corners or len(model.lengths) != model.primitives):
        return "%d strips of %d vertices" % (len(model.lengths), sum(model.lengths))
    if model.kind == TRIANGLES and 3 * model.primitives != corners:
        return "%d triangles" % model.primitives
    form = model.array.fields["_vertexFormat"]
    weights, indices = form >> 4 & 15, form >> 8 & 15
    want = {POSITIONS: 12 if form & 1 else 0, NORMALS: 12 if form & 2 else 0, COLOURS: 4 if form & 4 else 0,
            TEXCOORDS: 8 if form >> 16 & 15 else 0}
    for slot, width in want.items():
        block = model.streams[slot]
        if (block.size if block else 0) != width * model.vertices:
            return "slot %d has %d bytes, format 0x%x" % (slot, block.size if block else 0, form)
    for field, size in (("_blendWeights", 4 * weights), ("_blendIndices", indices)):
        block = f.get(model.array, field)
        if (block.size if block else 0) != size * model.vertices:
            return "%s has %d bytes, format 0x%x" % (field, block.size if block else 0, form)
    return None


def write_obj(f, model, path):
    coords = stream(f, model, TEXCOORDS, 2)
    corner = "%d/%d" if coords else "%d"
    with open(path, "w") as out:
        out.writelines("v %.6f %.6f %.6f\n" % v for v in stream(f, model, POSITIONS, 3))
        out.writelines("vt %.6f %.6f\n" % t for t in coords)
        for t in triangles(model):
            out.write("f " + " ".join(corner % ((i + 1,) * (2 if coords else 1)) for i in t) + "\n")


def check(archive):
    count = bad = indexed = 0
    formats = collections.Counter()
    for i in range(igb.entry_count(archive)):
        data = igb.load("%s:%d" % (archive, i))
        if not igb.is_igb(data):
            continue
        f = igb.File(data)
        for m in models(f):
            count += 1
            formats[m.array.fields["_vertexFormat"]] += 1
            indexed += bool(m.indices)
            what = problem(f, m)
            if what:
                bad += 1
                print("entry %d, vertex array %d with %d vertices: %s" % (i, m.array.id, m.vertices, what))
    print("%s: %d models, %d of them with indices, %d with something that does not fit"
          % (os.path.basename(archive), count, indexed, bad))
    for form, n in formats.most_common():
        print("  format 0x%-6x %7d" % (form, n))
    return bad == 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file", help="a file, or archive:entry")
    ap.add_argument("--id", type=int, help="only the model of this vertex array")
    ap.add_argument("--out-dir")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    if a.check:
        return 0 if check(a.file) else 1
    f = igb.read(a.file)
    for m in models(f):
        if a.id is not None and m.array.id != a.id:
            continue
        if a.out_dir:
            name = "".join(c if c.isalnum() or c in "._-" else "_" for c in m.name) or str(m.array.id)
            write_obj(f, m, os.path.join(a.out_dir, "model_%s.obj" % name))
        else:
            print("array %-6d %-28s %s %5d vertices %5d triangles, streams %s"
                  % (m.array.id, m.name, "strips" if m.kind == TRIANGLE_STRIPS else "list  ", m.vertices,
                     len(triangles(m)), " ".join(str(k) for k, s in enumerate(m.streams) if s)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
