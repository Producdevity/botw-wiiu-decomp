"""Load public reference metadata and private workstation settings."""
import json
from pathlib import Path
import re

from bisect import bisect_right

from .code_relocations import PROFILES, code_contract
from .data_relocations import VTABLE, contract
from .import_relocations import import_contract
from .sources import is_unit_source, valid_source

ROOT = Path(__file__).resolve().parents[2]
FUNCTION_ID = re.compile(r"fn_[0-9a-f]{8}\Z")
# A GHS (EDG/Cfront-style) mangled function name, e.g. isFailed__Q4_4ksys3act2ai10ActionBaseCFv.
MANGLED = re.compile(r"(?!__vtbl__)[A-Za-z_][A-Za-z0-9_]*?__(?:[CSV]*F|Q[2-9]_|[1-9])[A-Za-z0-9_]*\Z")
MAX_SYMBOL = 1024
HASH = re.compile(r"[0-9a-f]{64}\Z")
SOURCE_PRIMITIVES = (
    "void", "bool", "char", "signed char", "unsigned char", "short",
    "unsigned short", "int", "unsigned int", "long", "unsigned long",
    "long long", "unsigned long long", "float", "double", "long double",
)
SOURCE_TYPE = re.compile(
    r"(?:(?:const |volatile |const volatile )?(?:"
    + "|".join(re.escape(name) for name in SOURCE_PRIMITIVES)
    + r"|struct [A-Za-z_][A-Za-z0-9_]*) \*|"
    + "|".join(re.escape(name) for name in SOURCE_PRIMITIVES)
    + r")\Z"
)


def validate_source_contract(value):
    if (not isinstance(value, dict)
            or set(value) != {"return_type", "parameter_types", "variadic"}
            or type(value["variadic"]) is not bool
            or not isinstance(value["parameter_types"], list)
            or len(value["parameter_types"]) > 32):
        raise ValueError("invalid source_contract schema")
    for position, spelling in enumerate([value["return_type"], *value["parameter_types"]]):
        if (not isinstance(spelling, str) or len(spelling) > 128
                or not SOURCE_TYPE.fullmatch(spelling)
                or (position and spelling == "void")):
            raise ValueError("invalid or unsupported source_contract type")


def is_mangled(name) -> bool:
    return isinstance(name, str) and len(name) <= MAX_SYMBOL and bool(MANGLED.fullmatch(name))


def is_vtable(name) -> bool:
    return isinstance(name, str) and len(name) <= MAX_SYMBOL and bool(VTABLE.fullmatch(name))


def validate_vtables(row: dict) -> dict[str, dict]:
    """Each `__vtbl__` data binding carries the original table's size, hash and slot bindings."""
    entries = row.get("vtables", {})
    names = {name for name in row.get("data_bindings", {}) if is_vtable(name)}
    if not isinstance(entries, dict) or set(entries) != names or ("vtables" in row and not entries):
        raise ValueError("vtable data bindings need exactly one vtables entry each")
    for entry in entries.values():
        if (not isinstance(entry, dict) or not set(entry) <= {"size", "sha256", "bindings"}
                or {"size", "sha256"} - set(entry) or type(entry["size"]) is not int
                or not 0 < entry["size"] <= 0x10000 or entry["size"] % 4
                or not isinstance(entry["sha256"], str) or not HASH.fullmatch(entry["sha256"])
                or not isinstance(entry.get("bindings", {}), dict)):
            raise ValueError("invalid vtables entry")
        for name, value in entry.get("bindings", {}).items():
            if (not isinstance(value, str) or not re.fullmatch(r"0x[0-9a-f]{8}", value) or int(value, 16) % 4
                    or (name != f"fn_{int(value, 16):08x}" and not is_mangled(name))):
                raise ValueError("invalid vtable slot binding")
    return entries


def read_json(path: Path):
    return json.loads(path.read_text(encoding="utf-8"))


MANIFEST_DIRECTORY = "config/functions"
SHARD_BITS = 20
SHARD_NAME = re.compile(r"[0-9a-f]{8}\.json\Z")


def shard_name(address: int) -> str:
    """Rows live in the shard for the 1 MiB address range that holds their start."""
    return f"{address >> SHARD_BITS << SHARD_BITS:08x}.json"


def manifest_files(root: Path = ROOT) -> list[Path]:
    directory = root / MANIFEST_DIRECTORY
    if directory.is_symlink() or not directory.is_dir():
        raise ValueError(f"missing function manifest directory: {MANIFEST_DIRECTORY}")
    paths = sorted(directory.iterdir())
    for path in paths:
        if not SHARD_NAME.fullmatch(path.name) or path.is_symlink() or not path.is_file():
            raise ValueError(f"unexpected function manifest entry: {path.name}")
    if not paths:
        raise ValueError("empty function manifest")
    return paths


def assemble_manifest(shards: list[tuple[str, dict]]) -> dict:
    header, rows = None, []
    for name, shard in sorted(shards, key=lambda item: item[0]):
        if (not SHARD_NAME.fullmatch(name) or not isinstance(shard, dict)
                or not isinstance(shard.get("functions"), list) or not shard["functions"]):
            raise ValueError(f"invalid function manifest shard: {name}")
        current = {key: value for key, value in shard.items() if key != "functions"}
        if header is None:
            header = current
        elif current != header:
            raise ValueError(f"function manifest shard header differs: {name}")
        for row in shard["functions"]:
            if not isinstance(row, dict) or shard_name(int(row["address"], 16)) != name:
                raise ValueError(f"function row is outside its manifest shard: {name}")
        rows.extend(shard["functions"])
    if header is None:
        raise ValueError("empty function manifest")
    return {**header, "functions": rows}


def read_manifest(root: Path = ROOT) -> dict:
    return assemble_manifest([(path.name, read_json(path)) for path in manifest_files(root)])


def manifest_shards(manifest: dict) -> dict[str, str]:
    """One function per line keeps diffs and merges row-sized."""
    header = {key: value for key, value in manifest.items() if key != "functions"}
    grouped: dict[str, list[dict]] = {}
    for row in sorted(manifest["functions"], key=lambda item: int(item["address"], 16)):
        grouped.setdefault(shard_name(int(row["address"], 16)), []).append(row)
    prefix = json.dumps(header, sort_keys=True)[:-1] + ', "functions": [\n'
    result = {}
    for name, rows in sorted(grouped.items()):
        lines = [json.dumps(row, sort_keys=True, separators=(", ", ": ")) for row in rows]
        result[name] = prefix + ",\n".join(lines) + "\n]}\n"
    return result


def write_manifest(root: Path, manifest: dict) -> None:
    shards = manifest_shards(manifest)
    directory = root / MANIFEST_DIRECTORY
    directory.mkdir(parents=True, exist_ok=True)
    for name, text in shards.items():
        json.loads(text)
    for path in directory.iterdir():
        if SHARD_NAME.fullmatch(path.name) and path.name not in shards:
            path.unlink()
    for name, text in shards.items():
        (directory / name).write_text(text, encoding="utf-8")


def functions(root: Path = ROOT) -> dict[str, dict]:
    manifest = read_manifest(root)
    if manifest.get("schema_version") != 1:
        raise ValueError("unsupported function manifest schema")
    result = {}
    ranges = []
    for row in manifest["functions"]:
        key = row["id"]
        if not FUNCTION_ID.fullmatch(key) or key in result:
            raise ValueError("invalid or duplicate function identifier")
        address, size = int(row["address"], 16), row["size"]
        if key != f"fn_{address:08x}" or address % 4 or not isinstance(size, int) or size <= 0 or size % 4:
            raise ValueError(f"invalid address or size: {key}")
        if address + size > 0x100000000 or not HASH.fullmatch(row["sha256"]):
            raise ValueError(f"invalid range or hash: {key}")
        if not valid_source(key, row["source"]) or (
                row["symbol"] != key and not (is_mangled(row["symbol"]) and is_unit_source(row["source"]))):
            raise ValueError(f"invalid source/symbol convention: {key}")
        if row["symbol"] != key and "source_contract" in row:
            raise ValueError(f"source contracts only describe C-linkage symbols: {key}")
        if row["status"] not in ("matched", "unmatched"):
            raise ValueError(f"invalid status: {key}")
        if "source_contract" in row:
            validate_source_contract(row["source_contract"])
        if row.get("compiler_profile", "clang-ppc") not in (
                "clang-ppc", "ghs-5.3.22-speed", "ghs-5.3.22-general",
                "ghs-5.3.22-space", "ghs-5.3.22-auto",
                "ghs-5.3.22-speed-notailrecursion-nopipeline",
                "ghs-5.3.22-speed-nounroll", "ghs-5.3.22-speed-noconstprop",
                "ghs-5.3.22-speed-debug",
                "ghs-5.3.22-speed-nopeephole", "ghs-5.3.22-speed-single-exit",
                "ghs-5.3.22-speed-no-uvfd-info", "ghs-5.3.22-speed-no-two-predecessor-merge",
                "ghs-5.3.22-speed-nounroll-debug"):
            raise ValueError(f"invalid compiler profile: {key}")
        for name, value in row.get("bindings", {}).items():
            number = int(value, 16)
            if number % 4 or (name != f"fn_{number:08x}" and not is_mangled(name)):
                raise ValueError(f"invalid external binding: {key}")
        profile = row.get("original_profile", "unrelocated")
        if not isinstance(profile, str) or profile not in PROFILES:
            raise ValueError(f"invalid original profile: {key}")
        has_data = "data" in PROFILES[profile]
        has_imports = "import" in PROFILES[profile]
        has_code = "code" in PROFILES[profile]
        data_bindings = row.get("data_bindings", {})
        if not isinstance(data_bindings, dict) or (data_bindings and not has_data):
            raise ValueError(f"invalid data bindings: {key}")
        for name, value in data_bindings.items():
            if (not isinstance(name, str) or not isinstance(value, str) or
                    not re.fullmatch(r"0x[0-9a-f]{8}", value) or
                    (name != f"data_{int(value, 16):08x}" and not (is_vtable(name) and int(value, 16) % 4 == 0))):
                raise ValueError(f"invalid data binding: {key}")
        try:
            validate_vtables(row)
        except ValueError as error:
            raise ValueError(f"{error}: {key}") from None
        relocations = row.get("data_relocations", [])
        if ("data_bindings" in row or "data_relocations" in row) and not has_data:
            raise ValueError(f"data contract requires the data-address profile: {key}")
        if has_data and not relocations:
            raise ValueError(f"missing data relocation contract: {key}")
        data_fields = contract(size, {name: int(value, 16) for name, value in data_bindings.items()},
                               relocations)
        imports = row.get("import_relocations", [])
        if "import_relocations" in row and not has_imports:
            raise ValueError(f"import relocations require the import profile: {key}")
        if has_imports and not imports:
            raise ValueError(f"missing import relocation contract: {key}")
        bindings = {name: int(value, 16) for name, value in row.get("bindings", {}).items()}
        import_fields = import_contract(size, bindings, imports)
        code_relocations = row.get("code_relocations", [])
        if "code_relocations" in row and not has_code:
            raise ValueError(f"code relocations require a code-address profile: {key}")
        if has_code and not code_relocations:
            raise ValueError(f"missing code relocation contract: {key}")
        code_fields = code_contract(size, bindings, code_relocations)
        occupied = set()
        for offset, width in [*((offset, 4) for offset, *_ in import_fields),
                              *((offset, 4 if kind == 1 else 2) for offset, kind, *_ in (*data_fields, *code_fields))]:
            field = set(range(offset, offset + width))
            if occupied & field:
                raise ValueError(f"overlapping data, code and import relocation contracts: {key}")
            occupied |= field
        result[key] = row
        ranges.append((address, address + size))
    ranges.sort()
    if any(a[1] > b[0] for a, b in zip(ranges, ranges[1:])):
        raise ValueError("overlapping function ranges")
    unit_symbols, unit_vtables = {}, {}
    for key, row in result.items():
        if row["symbol"] != key:
            if unit_symbols.setdefault((row["source"], row["symbol"]), key) != key:
                raise ValueError(f"two rows of one unit bind the same symbol: {key}")
        for name, value in row.get("data_bindings", {}).items():
            if is_vtable(name):
                entry = json.dumps([value, row["vtables"][name]], sort_keys=True)
                if unit_vtables.setdefault((row["source"], name), entry) != entry:
                    raise ValueError(f"conflicting vtable bindings in one unit: {key}")
    starts = [start for start, _ in ranges]
    for key, row in result.items():
        for item in row.get("code_relocations", []):
            destination = int(item["symbol"][3:], 16)
            index = bisect_right(starts, destination) - 1
            if index >= 0 and ranges[index][0] < destination < ranges[index][1]:
                raise ValueError(f"code-address destination lies inside a reference body: {key}")
    for row in result.values():
        compilation_members(row, result)
    return result


def compilation_members(row: dict, rows: dict[str, dict]) -> list[dict]:
    selected, pending = {}, [row]
    while pending:
        member = pending.pop()
        key = member["id"]
        if key in selected:
            continue
        selected[key] = member
        if len(selected) > 8:
            raise ValueError("supporting compilation exceeds eight functions")
        dependencies = member.get("compile_with", [])
        if dependencies and (is_unit_source(member["source"]) or
                             any(is_unit_source(rows[name]["source"]) for name in dependencies if name in rows)):
            raise ValueError(f"compile_with is only for one-function sources; a unit file is one compilation: {key}")
        if (not isinstance(dependencies, list) or
                any(not isinstance(name, str) or not FUNCTION_ID.fullmatch(name) or
                    name == key or name not in rows for name in dependencies) or
                len(set(dependencies)) != len(dependencies)):
            raise ValueError(f"invalid supporting compilation references: {key}")
        pending.extend(rows[name] for name in dependencies)
    return [selected[key] for key in sorted(selected)]


def local_config(root: Path = ROOT) -> dict:
    path = root / ".local/config.json"
    if not path.is_file():
        raise ValueError("run setup --rpx /path/to/U-King.rpx first")
    return read_json(path)


def write_json(path: Path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, indent=2, sort_keys=True) + "\n", encoding="utf-8")
