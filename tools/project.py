"""project.py — per-version build helpers behind the Makefile.

Each game version keeps its config.yml and build.sha1 in config/<GAMEID>/ and its private retail
executable in orig/<GAMEID>/. The environment variable DW4_VERSION, which the Makefile sets from GAMEID,
says which version a program works on: the first of VERSIONS without it. The other tools take from here

  tables_dir(), table(name)   a table of the version with addresses in it (symbols.txt, units.tsv, ...). Those of the USA
                version are the ones kept by hand, in config/SLUS-20836/; another version's are the complete
                set tools/versiontables.py writes from them into build/<GAMEID>/config/
  data(name)    what the tools recorded about the version: data/ or build/<GAMEID>/data/
  asm_dir()     the assembly split: asm/ or build/<GAMEID>/asm/
  build(name)   other output (link/, link.ld, cache, gate-stamp): build/ or build/<GAMEID>/
  ELF, IMAGE, SECTIONS   the retail executable, its load image and the section starts of config.yml

Every path is relative to the root (ROOT joins it), so messages and generated files name no machine.

  executable  check orig/<GAMEID>/<boot file>, or extract it from a disc image beside it
  toolchain   check that the compilers and binutils are there and run, and say how to get what is missing
  address     print the address of a source file's first function, by its row in units.tsv
  image       write the merged load image of a relink to build/<GAMEID>/main.bin and compare it
              with build.sha1
  objdiff     write objdiff.json and build/<GAMEID>/objdiff.mk, the rules for one objdiff unit per
              function: the base object is its definition compiled under its unit profile
              (config/<GAMEID>/units.tsv) exactly as tools/check.py extracts it, the target object
              its retail instructions with the relocations restored (tools/target_asm.py)
  cc          compile one base object (a rule of objdiff.mk)

config.yml is a flat `key: value` file with the nested blocks `image:` and `sections:`; the reader below
accepts exactly that subset, so no YAML package is needed. verify.py and others import this module, so it
imports none of them at its top.
"""
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

VERSIONS = ["SLUS-20836", "SLES-53405", "SLPS-25453"]      # USA, Europe, Japan
DEFAULT_VERSION = VERSIONS[0]
VERSION = os.environ.get("DW4_VERSION") or DEFAULT_VERSION
if VERSION not in VERSIONS:
    sys.exit("DW4_VERSION: no version %r; one of %s" % (VERSION, ", ".join(VERSIONS)))
DEFAULT_COMPILER = "local/mwcps2/3.0-011126/mwccps2.exe"
DEFAULT_FLAGS = "-O3 -Iinclude"
WIBO = "local/wibo"


# the tables config.yml of the first version names, by its keys; another version's are the generated ones
TABLES = {"symbols": "symbols.txt", "splits": "units.tsv", "exceptions": "exceptions.txt",
          "extent_overrides": "extent-overrides.tsv", "layout": "layout.txt", "jumptables": "jumptables.txt",
          "names": "names", "unit_objects": "unit-objects.json"}


def tables_dir(version=VERSION):
    """The folder of a version's tables with addresses in them."""
    return "config/%s" % version if version == DEFAULT_VERSION else "build/%s/config" % version


def table(name, version=VERSION):
    """The path of one of them."""
    return "%s/%s" % (tables_dir(version), name)


def data(name, version=VERSION):
    """The path of a recorded result about a version."""
    return "data/%s" % name if version == DEFAULT_VERSION else "build/%s/data/%s" % (version, name)


def asm_dir(version=VERSION):
    """The folder of a version's assembly split."""
    return "asm" if version == DEFAULT_VERSION else "build/%s/asm" % version


def build(name, version=VERSION):
    """The path of other build output of a version."""
    return "build/%s" % name if version == DEFAULT_VERSION else "build/%s/%s" % (version, name)


def read_config(version):
    """config/<GAMEID>/config.yml -> dict (flat keys; `image` and `sections` are nested dicts)."""
    path = os.path.join(ROOT, "config", version, "config.yml")
    out, block = {key: table(name, version) for key, name in TABLES.items()}, None
    out["asm"] = asm_dir(version)
    for raw in open(path):
        line = raw.split(" #", 1)[0].rstrip() if not raw.lstrip().startswith("#") else ""
        if not line.strip():
            continue
        key, _, value = line.strip().partition(":")
        value = value.strip()
        if raw.startswith("  ") and block is not None:
            out[block][key] = value
        elif not value:
            block = key
            out[block] = {}
        else:
            block = None
            out[key] = value
    return out


def numbers(block):
    """A nested block of config.yml with its values as integers."""
    return {key: int(value, 0) for key, value in block.items()}


CONFIG = read_config(VERSION)
ELF = CONFIG["object"]
IMAGE = numbers(CONFIG["image"])            # start, file_offset, size
SECTIONS = numbers(CONFIG["sections"])      # where each part of the retail link starts


def sha1_file(path):
    with open(path, "rb") as fh:
        return hashlib.sha1(fh.read()).hexdigest()


def write_image(version, linked):
    """Write the merged load image of `linked` (the relink) to build/<GAMEID>/main.bin and
    compare it with config/<GAMEID>/build.sha1, the way the template checks its DOL."""
    import linkcheck
    cfg = read_config(version)
    start, size = int(cfg["image"]["start"], 0), int(cfg["image"]["size"], 0)
    vma, data = linkcheck.section_bytes(linked)
    if vma != start or len(data) < size:
        raise SystemExit(f"{linked}: .text at 0x{vma:x}, {len(data)} bytes; expected 0x{start:x}, {size}")
    out = os.path.join(ROOT, "build", version, "main.bin")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "wb") as fh:
        fh.write(data[:size])
    want, path = open(os.path.join(ROOT, "config", version, "build.sha1")).read().split()[:2]
    got = sha1_file(out)
    print(f"{path}: {'OK' if got == want else 'FAILED'}")
    return 0 if got == want else 1


def _units(cfg):
    """[(source path, [(name, va)])] for the version's source tree, in address order."""
    import units
    import verify
    symbols = os.path.join(ROOT, cfg["symbols"])
    by_name, _ = verify.load_symbols(symbols)
    by_file = {}
    for name, path in units.scan(os.path.join(ROOT, cfg["source"]), symbols,
                                 os.path.join(ROOT, cfg["unit_objects"])).items():
        if name in by_name:
            by_file.setdefault(os.path.relpath(path, ROOT), []).append((name, by_name[name][0]))
    return sorted(((path, sorted(fns, key=lambda f: f[1])) for path, fns in by_file.items()),
                  key=lambda item: item[1][0][1])


def compile_unit(version, name, source, out, extra_flags="", quiet=False):
    """Compile one function the way tools/check.py does: its definition extracted from `source`
    (units.standalone; an emitted member builds its owner) under its unit profile. `extra_flags` are
    appended to the profile's flags (tools/listing.py adds `-g` for MWCC's debug records); `quiet`
    swallows the compiler's messages."""
    import cc
    import unitobjects
    import units
    import unitprofiles
    import verify
    cfg = read_config(version)
    symbols = os.path.join(ROOT, cfg["symbols"])
    # an emitted member builds its owner, under the owner's profile
    owner = unitobjects.source_owner(name, symbols, os.path.join(ROOT, cfg["unit_objects"]))
    va = verify.load_symbols(symbols)[0][owner][0]
    res = unitprofiles.resolve(va, DEFAULT_FLAGS, DEFAULT_COMPILER,
                               units=os.path.join(ROOT, cfg["splits"]) if "splits" in cfg else None,
                               symbols=symbols)
    path, tmp = units.standalone(os.path.join(ROOT, source), name, symbols,
                                 os.path.join(ROOT, cfg["unit_objects"]))
    try:
        profile = unitprofiles.for_source(res.profile, path, DEFAULT_FLAGS, DEFAULT_COMPILER)
        os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
        env = dict(os.environ, MWCIncludes=os.path.join(ROOT, "src"))
        # Compile into a private directory, then move: wibo resolves paths case-insensitively,
        # so beModelCtrlAIMAP_X.o and beModelCtrlAIMap_X.o in one folder would overwrite each other.
        with tempfile.TemporaryDirectory(prefix="dw4_cc_") as tmpdir:
            stage = os.path.join(tmpdir, "unit.o")
            argv = cc.compile_argv(os.path.join(ROOT, WIBO), profile.compiler,
                                   (unitprofiles.command_flags(profile) + " " + extra_flags).strip(), path, stage)
            code = subprocess.run(argv, env=env, cwd=ROOT,
                                  capture_output=quiet).returncode
            if code == 0 and not os.path.exists(stage):
                print(f"cc: {name}: the compiler wrote no object", file=sys.stderr)
                code = 1
            if code == 0:
                shutil.move(stage, out)
        return code
    finally:
        if tmp:
            os.remove(tmp)


def version_name(cfg):
    return f"{cfg['name']}, {DEFAULT_VERSION}"


def extract_executable(cfg, iso_path, path):
    """Copy SYSTEM.CNF and the boot executable out of a disc image into the executable's folder.
    Another dump of the same release can differ elsewhere on the disc, so the identity that
    matters is the executable's own SHA-1 in config.yml."""
    from extract_iso import Iso, IsoError
    shown = os.path.relpath(iso_path, ROOT)
    try:
        iso = Iso(iso_path)
    except (IsoError, OSError) as why:
        raise SystemExit(f"{shown}: cannot read this disc image: {why}\n"
                         f"  The build needs the {cfg['name']} disc as one .iso file of 2,048-byte sectors. Dump or copy it "
                         "again, or remove the file if it is not the disc.")
    try:
        entries = dict(iso.walk())
        boot = next((n for n in entries if re.fullmatch(r"S[A-Z]{3}_\d{3}\.\d\d", n)), None)
        if cfg["boot_file"] not in entries and boot:
            raise SystemExit(f"{shown}: this disc is {boot.replace('_', '-').replace('.', '')}, another game or region. "
                             f"The source builds {version_name(cfg)}; put that disc image in its place.")
        files = {}
        for name in ("SYSTEM.CNF", cfg["boot_file"]):
            if name not in entries:
                raise SystemExit(f"{shown}: the disc has no {name}; this is not {version_name(cfg)}")
            entry = entries[name]
            files[name] = iso.read(entry["lba"], (entry["size"] + 2047) // 2048)[:entry["size"]]
    finally:
        iso.f.close()
    if cfg["boot_file"].encode() not in files["SYSTEM.CNF"]:
        raise SystemExit(f"{shown}: the disc's SYSTEM.CNF does not start {cfg['boot_file']}; this is not {version_name(cfg)}")
    if hashlib.sha1(files[cfg["boot_file"]]).hexdigest() != cfg["hash"]:
        raise SystemExit(f"{shown}: the disc's {cfg['boot_file']} is not the retail one (SHA-1 differs). A patched, "
                         "translated or modded disc does not work; use an unchanged dump.")
    cnf = os.path.join(os.path.dirname(path), "SYSTEM.CNF")
    if os.path.exists(cnf) and open(cnf, "rb").read() != files["SYSTEM.CNF"]:
        raise SystemExit(f"{cnf}: differs from the disc's boot configuration")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    for out, data in ((cnf, files["SYSTEM.CNF"]), (path, files[cfg["boot_file"]])):
        with open(out, "wb") as fh:
            fh.write(data)


def ensure_executable(version, elf=None):
    """Make sure the retail executable exists: extract it from a disc image placed in
    orig/<GAMEID>/ (any *.iso) when it is missing. Its SHA-1 is checked against config.yml; the
    disc image may be deleted afterwards."""
    cfg = read_config(version)
    path = os.path.join(ROOT, elf or cfg["object"])
    if os.path.exists(path):
        if sha1_file(path) != cfg["hash"]:
            raise SystemExit(f"{elf or cfg['object']}: not the retail {cfg['boot_file']} of {version_name(cfg)} (SHA-1 "
                             "differs). Delete it and run make again with an unchanged disc image in the same folder.")
        return
    folder = os.path.dirname(path)
    discs = sorted(f for f in os.listdir(folder) if f.lower().endswith(".iso")) if os.path.isdir(folder) else []
    others = sorted(f for f in os.listdir(folder) if f.lower().endswith((".bin", ".cue", ".img", ".mdf", ".chd", ".cso", ".zip", ".7z"))) \
        if os.path.isdir(folder) else []
    if not discs and others:
        raise SystemExit(f"orig/{version}/{others[0]}: only an .iso disc image can be read; convert or unpack it to .iso and run make again")
    if not discs:
        raise SystemExit(f"{cfg['object']} is missing: put your {cfg['name']} disc image (.iso) in "
                         f"orig/{version}/ and run make again (see docs/build-system.md)")
    print(f"make: extracting {cfg['boot_file']} from {os.path.relpath(os.path.join(folder, discs[0]), ROOT)}")
    extract_executable(cfg, os.path.join(folder, discs[0]), path)


def file_address(version, source):
    """(address, file) the checking tools take for `source`: the start of its row in units.tsv and the file compiled. A
    fragment (.inc) or header is checked through the one file that includes it."""
    from collections import Counter

    import changedunits
    import unitprofiles
    cfg = read_config(version)
    path = os.path.relpath(os.path.abspath(source), ROOT)
    if not os.path.isfile(os.path.join(ROOT, path)):
        raise SystemExit(f"{source}: no such file (write its path from the repository's root, like src/game/beMovie.cpp)")
    units = dict(_units(cfg))
    if path not in units:
        owners = sorted(changedunits.affected(sorted(units), {path}))
        if len(owners) != 1:
            raise SystemExit(f"{path}: " + (f"{len(owners)} files include it ({', '.join(owners[:4])}{', ...' if len(owners) > 4 else ''}); "
                             "check one of them, or all with python3 tools/check.py --changed-since main"
                             if owners else "no source file of the game includes it"))
        path = owners[0]
    table = unitprofiles.load(os.path.join(ROOT, cfg["splits"]))
    rows = Counter(u.lo for _name, va in units[path] if (u := unitprofiles.unit_for(va, table)))
    return (rows.most_common(1)[0][0] if rows else units[path][0][1]), path


def check_toolchain():
    """Fail with what to do when a program the build runs is missing or does not start. Looks at no hashes: the build
    checks those itself (config/<GAMEID>/units.tsv)."""
    import download_tools
    lost = [f"mipsel-linux-gnu-{t}" for t in ("as", "ld", "objcopy", "objdump", "readelf") if not shutil.which(f"mipsel-linux-gnu-{t}")]
    if lost:
        raise SystemExit(f"{', '.join(lost)} not found: install the mipsel-linux-gnu binutils "
                         "(README.md, Quick start, step 1)")
    paths = [os.environ.get("DW4_WIBO", WIBO)] + [path for path, _sha in download_tools.pinned().values()]
    lost = [p for p in paths if not os.path.exists(os.path.join(ROOT, p))]
    if lost:
        raise SystemExit(f"{lost[0]} is missing{f' and {len(lost) - 1} more' if len(lost) > 1 else ''}: the compilers are not "
                         "installed. Run python3 tools/download_tools.py (README.md, Quick start, step 2)")
    gcc = next(p for p in paths if p.endswith("ee-gcc"))
    try:
        subprocess.run([os.path.join(ROOT, gcc), "--version"], capture_output=True, check=True)
    except (OSError, subprocess.CalledProcessError) as why:
        raise SystemExit(f"{gcc} does not start ({getattr(why, 'strerror', None) or why}): it is a 32-bit program and needs the 32-bit C library "
                         "(README.md, Quick start, step 1)")


def write_objdiff(version):
    """Write objdiff.json and build/<GAMEID>/objdiff.mk for `version`."""
    cfg = read_config(version)
    build = f"build/{version}"
    obj = f"{build}/obj"
    for folder in ("base", "target", "target/asm"):
        os.makedirs(os.path.join(ROOT, obj, folder), exist_ok=True)
    rules, units, objects = [], [], []

    def target_rules(name, target_s, target, base=None):
        flag = f" --base {base}" if base else ""
        after = f" {base}" if base else ""
        rules.append(f"{target_s}: asm/{name}.s tools/target_asm.py {cfg['symbols']}{after}\n"
                     f"\t@python3 tools/target_asm.py $@ {name}{flag}\n")
        rules.append(f"{target}: {target_s}\n\t@mipsel-linux-gnu-as -march=r5900 -EL -o $@ $<\n")

    sources = _units(cfg)
    verified = _categories()
    for source, fns in sources:
        for name, _va in fns:
            if verified.get(name) == "asm-body":
                continue
            base = f"{obj}/base/{name}.o"
            target_s, target = f"{obj}/target/{name}.s", f"{obj}/target/{name}.o"
            rules.append(f"{base}: {source} tools/project.py\n"
                         f"\t@python3 tools/project.py cc --version {version} {name} {source} $@\n")
            target_rules(name, target_s, target, base)
            objects += [base, target]
            units.append({"name": f"{os.path.splitext(source)[0]}/{name}" if len(fns) > 1
                          else os.path.splitext(source)[0],
                          "target_path": target, "base_path": base,
                          "metadata": {"source_path": source, "complete": verified.get(name) == "match"}})
    # functions with no source yet, and asm bodies, which compile to the target by construction and
    # would read as matched: target-only units, shown as unmatched
    import verify
    by_name, _ = verify.load_symbols(os.path.join(ROOT, cfg["symbols"]))
    have = {name for _source, fns in sources for name, _va in fns if verified.get(name) != "asm-body"}
    for name, (va, _size) in sorted(by_name.items(), key=lambda kv: kv[1][0]):
        if name in have:
            continue
        target_s, target = f"{obj}/target/asm/{name}.s", f"{obj}/target/asm/{name}.o"
        target_rules(name, target_s, target)
        objects.append(target)
        units.append({"name": f"asm/{name}", "target_path": target, "metadata": {"complete": False}})
    with open(os.path.join(ROOT, build, "objdiff.mk"), "w") as fh:
        fh.write(f"# GENERATED by tools/project.py objdiff --version {version}; do not edit.\n")
        fh.write("objects:" + "".join(f" \\\n  {o}" for o in objects) + "\n\n")
        fh.write("".join(rules))
    project = {"$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
               "custom_make": "make", "custom_args": ["objdiff"], "build_target": False,
               "build_base": True, "watch_patterns": ["*.c", "*.cpp", "*.h", "*.inc"],
               "units": units}
    with open(os.path.join(ROOT, "objdiff.json"), "w") as fh:
        json.dump(project, fh, indent=1)
        fh.write("\n")
    print(f"objdiff: {version} ({cfg['name']}): {len(units)} units")


def _categories():
    """{name: category} from the last complete `make check` (data/check-categories.tsv)."""
    out = {}
    path = os.path.join(ROOT, data("check-categories.tsv"))
    if os.path.exists(path):
        for line in open(path):
            if line.startswith("#"):
                continue
            parts = line.rstrip("\n").split("\t")
            if len(parts) >= 3:
                out[parts[1]] = parts[2]
    return out


def main(argv):
    if argv[:1] == ["cc"]:
        version = argv[argv.index("--version") + 1]
        name, source, out = argv[3:6]
        return compile_unit(version, name, source, out)
    if argv[:1] == ["image"]:
        version = argv[argv.index("--version") + 1]
        return write_image(version, argv[-1])
    if argv[:1] == ["executable"]:
        version = argv[argv.index("--version") + 1]
        return ensure_executable(version, argv[argv.index("--elf") + 1] if "--elf" in argv else None)
    if argv[:1] == ["toolchain"]:
        return check_toolchain()
    if argv[:1] == ["address"]:
        print("0x%08x %s" % file_address(argv[argv.index("--version") + 1], argv[-1]))
        return 0
    if argv[:1] == ["objdiff"]:
        return write_objdiff(argv[argv.index("--version") + 1])
    raise SystemExit("usage: project.py image --version GAMEID LINKED | cc --version GAMEID NAME SOURCE OUT"
                     " | executable --version GAMEID [--elf PATH] | objdiff --version GAMEID | toolchain"
                     " | address --version GAMEID SOURCE")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
