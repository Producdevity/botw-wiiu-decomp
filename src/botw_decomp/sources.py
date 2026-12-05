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


def unit_definitions(unit: str, text: str | None, rows) -> set[str]:
    """Row ids a unit file defines: its explicit `fn_` definitions, plus every row bound to a mangled symbol.

    A mangled binding is the manifest's declaration that the unit defines that symbol; it is not read
    from the text. Verification rejects the unit unless the object defines every bound symbol.
    """
    if text is None:
        return set()
    return defined_functions(text) | {row["id"] for row in rows if row.get("source") == unit and binds_symbol(row)}


def published(root: Path, rows: dict[str, dict]) -> set[str]:
    """References whose source defines them: a one-function file that exists, or a definition in a unit file."""
    result, units = set(), {}
    for key, row in rows.items():
        source = row["source"]
        if not is_unit_source(source):
            if (root / source).is_file():
                result.add(key)
            continue
        if source not in units:
            path = root / source
            units[source] = (read_definitions(path), path.is_file())
        explicit, exists = units[source]
        if key in explicit or (exists and binds_symbol(row)):
            result.add(key)
    return result


def defines(root: Path, row: dict) -> bool:
    return bool(published(root, {row["id"]: row}))
