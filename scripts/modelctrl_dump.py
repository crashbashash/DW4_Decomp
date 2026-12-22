#!/usr/bin/env python3
"""modelctrl_dump.py: a model's sequences, actions and joint animation, from the .igb file that holds it
(docs/engine/model-controller.md, docs/engine/model-actions.md).

    modelctrl_dump.py AREA.AFS:620 j_startback
"""
import argparse
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import igb  # noqa: E402
import igb_models  # noqa: E402


def command(o):
    """A command with the values that are set."""
    values = ["%s=%s" % (k, v) for k, v in o.fields.items()
              if k != "_name" and o.types[k] not in ("igObjectRef", "igMemoryRef") and v not in ("", -1)]
    return " ".join([o.cls.replace("beModelCtrl", "").replace("beAction2", ""), o.name] + values)


def show_sequences(f, info):
    print("sequences")
    for data in f.refs(f.get(info, "_dataList")):
        for sequence in f.refs(f.get(data, "_dataList")) if data.cls == "beModelCtrlInfoDataSeq" else ():
            print("  %s" % sequence.name)
            for c in f.refs(f.get(sequence, "_comList")):
                print("    %s" % command(c))


def show_actions(f, info):
    print("actions")
    lists = [f.ref(v) for k, v in info.fields.items() if info.types[k] == "igObjectRef"]
    for action in f.refs(next(o for o in lists if o is not None and o.cls == "beAction2DataList")):
        print("  %s" % action.name)
        for c in f.refs(f.get(action, "_comList")):
            print("    %s" % command(c))


def nodes(f, root):
    """The nodes under a node, itself first, each once."""
    out, todo = {}, [root]
    while todo:
        node = todo.pop()
        if node is None or node.id in out:
            continue
        out[node.id] = node
        children = next((f.ref(v) for k, v in node.fields.items()
                         if v != -1 and node.types[k] == "igObjectRef" and f.ref(v).cls == "igNodeList"), None)
        todo += reversed(f.refs(children))
    return list(out.values())


def show_scene(f, scene):
    graph = nodes(f, f.get(scene, "_sceneGraph"))
    print("scene: %s" % ", ".join("%d %s" % (n, c) for c, n in collections.Counter(o.cls for o in graph).most_common()))
    drawn = collections.Counter()
    for m in igb_models.models(f):
        drawn[m.name] += len(igb_models.triangles(m))
    for o in graph:
        if o.cls == "igGeometry":
            print("  mesh %-24s %d triangles" % (o.name, drawn[o.name]))
    print("joints")
    for o in graph:
        track = f.get(o, "_transformInput")
        if track is None or track.cls != "igTransformSequence1_5":
            continue
        times = f.get(track, "_timeListLong")
        print("  %s, track %d, times %s ns" % (o.name, track.id, f.words(f.get(times, "_data"), "q") if times else ()))
        for field, form in (("_xlateList", "3f"), ("_quatList", "4f"), ("_scaleList", "3f")):
            keys = f.get(track, field)
            if keys is not None:
                n, values = int(form[0]), f.words(f.get(keys, "_data"), "f")
                print("    %-10s %s" % (field[1:-4], "  ".join("(%s)" % " ".join("%.4g" % v for v in values[i:i + n])
                                                               for i in range(0, len(values), n))))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file", help="a file, or archive:entry")
    ap.add_argument("name", help="the model")
    a = ap.parse_args()
    f = igb.read(a.file)
    for cls, show in (("beModelCtrlInfo", show_sequences), ("beAction2Info", show_actions), ("igSceneInfo", show_scene)):
        for o in f.of(cls, a.name):
            show(f, o)
    return 0


if __name__ == "__main__":
    sys.exit(main())
