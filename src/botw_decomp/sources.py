"""Where each reference's source lives: one-function reconstructions or multi-function unit files."""
from pathlib import Path
import re

UNIT_SOURCE = re.compile(r"src/(?!botw_decomp/)(?:[A-Za-z0-9_]+/)*[A-Za-z0-9_]+\.cpp\Z")
FUNCTION = re.compile(r"fn_[0-9a-f]{8}\Z")
IDENTIFIER = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")
TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*[\s\S]*?\*/'
                   r'|^[ \t]*#[^\n]*|[A-Za-z_][A-Za-z0-9_]*|::|\S', re.M)


def legacy_source(key: str) -> str:
    return f"reconstructions/{key}.cpp"


def is_unit_source(path: str) -> bool:
    return bool(UNIT_SOURCE.fullmatch(path))


def valid_source(key: str, path: str) -> bool:
    return path == legacy_source(key) or is_unit_source(path)


def _opens_scope(tokens: list[str], index: int) -> bool:
    """True for namespace and linkage-specification braces, whose contents stay at file scope."""
    before = index - 1
    if before >= 1 and tokens[before].startswith('"') and tokens[before - 1] == "extern":
        return True
    while before >= 2 and tokens[before - 1] == "::":
        before -= 2
    if before >= 0 and tokens[before] == "namespace":
        return True
    return before >= 1 and bool(IDENTIFIER.fullmatch(tokens[before])) and tokens[before - 1] == "namespace"


def defined_functions(text: str) -> set[str]:
    """`fn_` names defined at namespace scope.

    Definitions produced by macros are not seen; verification rejects any compiled
    `fn_` definition this scan misses, so tools that use it without a compiler agree.
    """
    text = re.sub(r"\\\r?\n", "", text)
    tokens = [token for token in TOKEN.findall(text) if not token.lstrip().startswith(("//", "/*", "#"))]
    found, scopes, depth = set(), [], 0
    for index, token in enumerate(tokens):
        if token in "([":
            depth += 1
        elif token in ")]":
            depth -= 1
        elif token == "{":
            scopes.append(_opens_scope(tokens, index))
        elif token == "}":
            if scopes:
                scopes.pop()
        elif (FUNCTION.fullmatch(token) and depth == 0 and all(scopes)
              and index + 1 < len(tokens) and tokens[index + 1] == "("):
            level, end = 0, None
            for position in range(index + 1, len(tokens)):
                level += tokens[position] == "("
                level -= tokens[position] == ")"
                if not level:
                    end = position
                    break
            if end is not None and end + 1 < len(tokens) and tokens[end + 1] == "{":
                found.add(token)
    return found


def read_definitions(path: Path) -> set[str]:
    return defined_functions(path.read_text(encoding="utf-8")) if path.is_file() else set()


def binds_symbol(row: dict) -> bool:
    """True when the row binds a mangled C++ symbol instead of its own `fn_` id."""
    return row.get("symbol", row["id"]) != row["id"]


MANGLED_PARTS = re.compile(r"([A-Za-z_][A-Za-z0-9_]*?)__((?:[CSV]*F|Q[2-9]_|[1-9])[A-Za-z0-9_]*)\Z")
PROJECT_INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"(botw/[A-Za-z0-9_/.-]+\.h)"', re.M)
MAX_HEADERS = 256


def bound_name(symbol: str) -> str | None:
    """The name a unit's text must mention for a mangled symbol: the method, or the class of a ctor/dtor."""
    match = MANGLED_PARTS.fullmatch(symbol)
    if not match:
        return None
    name, rest = match.groups()
    if name not in ("__ct", "__dt"):
        return name
    count = 1
    if rest.startswith("Q"):
        count, rest = int(rest[1]), rest[3:]
    for _ in range(count):
        digits = re.match(r"[1-9][0-9]*", rest)
        if not digits:
            return None
        length = int(digits[0])
        name, rest = rest[len(digits[0]):len(digits[0]) + length], rest[len(digits[0]) + length:]
    return name if IDENTIFIER.fullmatch(name) else None


def header_reader(include: Path):
    """Reads project headers below include/ for the mention check; missing or irregular files read as None."""
    def read(name: str) -> str | None:
        path = include / name
        if ".." in name.split("/") or path.is_symlink() or not path.is_file():
            return None
        return path.read_text(encoding="utf-8", errors="replace")
    return read


def _code_words(text: str, read_header) -> set[str]:
    """Identifiers outside comments and string literals in a file and the project headers it includes."""
    words, pending, seen = set(), [text], set()
    while pending:
        current = pending.pop()
        for token in TOKEN.findall(current):
            if IDENTIFIER.fullmatch(token):
                words.add(token)
        for name in PROJECT_INCLUDE.findall(current) if read_header else ():
            if name not in seen and len(seen) < MAX_HEADERS:
                seen.add(name)
                header = read_header(name)
                if header is not None:
                    pending.append(header)
    return words


def unit_definitions(unit: str, text: str | None, rows, read_header=None) -> set[str]:
    """Row ids a unit file defines: its explicit `fn_` definitions, plus rows bound to a mangled symbol
    whose method (or, for a constructor or destructor, class) the file or its project headers name.

    The mention is a cheap claim, not proof: verification compiles the unit and reports a bound row
    the object does not define as unimplemented.
    """
    if text is None:
        return set()
    bound = [row for row in rows if row.get("source") == unit and binds_symbol(row)]
    words = _code_words(text, read_header) if bound else set()
    return defined_functions(text) | {row["id"] for row in bound if bound_name(row["symbol"]) in words}


def published(root: Path, rows: dict[str, dict]) -> set[str]:
    """References whose source defines them: a one-function file that exists, or a definition in a unit file."""
    result, groups = set(), {}
    for key, row in rows.items():
        source = row["source"]
        if is_unit_source(source):
            groups.setdefault(source, []).append(row)
        elif (root / source).is_file():
            result.add(key)
    read_header = header_reader(root / "include")
    for source, group in groups.items():
        path = root / source
        text = path.read_text(encoding="utf-8") if path.is_file() else None
        result |= unit_definitions(source, text, group, read_header) & {row["id"] for row in group}
    return result


def defines(root: Path, row: dict) -> bool:
    return bool(published(root, {row["id"]: row}))
