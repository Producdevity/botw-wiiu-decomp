#!/usr/bin/env python3
"""Source-style gates for pull requests; the rules are in docs/style.md.

The candidate checkout (staged or committed files) is compared with a trusted one:
`--trusted DIR`, or `--base REV` for a git revision such as origin/master.
"New-style files" are every changed .cpp or .h under src/ (outside src/botw_decomp/)
and every added .cpp or .h under reconstructions/ or include/. Existing files are
never reformatted: in a modified file only the added lines are judged, and in an
added src/ file, top-level blocks moved unchanged from a file the same change deletes
are judged like existing code.

1. clang-format with the trusted .clang-format, at the pinned version.
2. No C-style casts: the file is compiled with the project flags and
   -Werror=old-style-cast. Only diagnostics located in the file itself count.
3. No placeholder names in src/ files (token check, see placeholder_findings).
4. At most MAX_IDENTICAL changed reconstructions or unit files may be identical once
   addresses and ids are normalised, unless they were all already identical to each other
   before the change and every one got shorter.
"""

from __future__ import annotations

import argparse
import bisect
from concurrent.futures import ThreadPoolExecutor
import difflib
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "src"))

from botw_decomp import compiler

CLANG_FORMAT_VERSION = "23.1.4"
MAX_IDENTICAL = 10
MAX_REPORTED_PER_FILE = 5
GATES = {1: "format", 2: "cast", 3: "name", 4: "duplicate"}

UNIT_FILE = re.compile(r"src/(?!botw_decomp/)(?:[A-Za-z0-9_]+/)*[A-Za-z0-9_]+\.(?:cpp|h)\Z")
PLACEHOLDER = re.compile(r"(?:Type|level|arg)[0-9]+|var_r[0-9]+")
PLACEHOLDER_TYPES = {"Object", "Storage", "ObjectFields"}
PADDING_NAME = re.compile(
    r"_*(?:[Pp]ad|[Pp]adding|[Ss]torage|[Uu]nused|[Rr]eserved|[Ff]iller|[Gg]ap|[Uu]nk|[Uu]nknown)"
    r"(?:[0-9]\w*|_\w*|[A-Z]\w*)?\Z")
UNKNOWN_FIELD = re.compile(r"unknown_[0-9a-f]+\Z")
RECORD_KEYWORDS = {"struct", "class", "union"}
NOT_A_MEMBER = RECORD_KEYWORDS | {"enum", "using", "typename", "namespace", "friend"}
LITERAL = re.compile(r'("(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*[\s\S]*?\*/)')
TOKEN = re.compile(r"[A-Za-z_][A-Za-z0-9_]*|::|\S")
ADDRESS = re.compile(r"\b0[xX][0-9a-fA-F]+\b|\b[A-Za-z][A-Za-z0-9_]*_[0-9a-f]{8}\b")
CLANG_FORMAT_ERROR = re.compile(r"^(.+?):([0-9]+):[0-9]+: error: code should be clang-formatted", re.M)
OLD_STYLE_CAST = re.compile(r"^(.+?):([0-9]+):[0-9]+: error: use of old-style cast", re.M)
STATEMENT_END = re.compile(r"[ \t]*;")
FATAL_ERROR = re.compile(r"^.+?:[0-9]+:[0-9]+: fatal error: .*$", re.M)


class StyleError(ValueError):
    pass


@dataclass(frozen=True)
class Failure:
    gate: int
    path: str
    line: int | None
    message: str

    def __str__(self) -> str:
        where = f"{self.path}:{self.line}" if self.line else self.path
        return f"{where}: style gate {self.gate} ({GATES[self.gate]}): {self.message}"


@dataclass(frozen=True)
class Change:
    path: str
    status: str
    added: frozenset[int] | None

    @property
    def in_src(self) -> bool:
        return bool(UNIT_FILE.fullmatch(self.path))

    @property
    def new_style(self) -> bool:
        if self.in_src:
            return True
        return self.status == "A" and self.path.startswith(("reconstructions/", "include/"))

    def judges(self, line: int | None) -> bool:
        return self.added is None or line in self.added


def blobs(root: Path) -> dict[str, str]:
    result = subprocess.run(["git", "-C", str(root), "ls-files", "--stage", "-z", "--", "src", "reconstructions",
                             "include"], capture_output=True, check=True, timeout=60)
    files = {}
    for entry in result.stdout.split(b"\0"):
        if entry:
            metadata, name = entry.split(b"\t", 1)
            files[name.decode("utf-8")] = metadata.split()[1].decode("ascii")
    return files


def read_text(root: Path, name: str) -> str | None:
    path = root / name
    if path.is_symlink() or not path.is_file():
        return None
    return path.read_text(encoding="utf-8")


def added_lines(old: str, new: str) -> frozenset[int]:
    matcher = difflib.SequenceMatcher(None, old.splitlines(), new.splitlines(), autojunk=False)
    return frozenset(line for tag, _, _, start, end in matcher.get_opcodes() if tag in ("insert", "replace")
                     for line in range(start + 1, end + 1))


def top_level_blocks(text: str) -> list[tuple[int, int, str]]:
    """Declarations, definitions and preprocessor lines at file scope as (first line, last line, key).

    The key ignores comments and whitespace, so reformatting keeps it."""
    found = []
    index, length, start, depth = 0, len(text), 0, 0

    def flush(end: int) -> None:
        nonlocal start
        piece = text[start:end]
        key = "".join(part if LITERAL.fullmatch(part) else re.sub(r"\s+", "", part)
                      for part in LITERAL.split(piece) if not part.startswith(("//", "/*")))
        if key:
            offset = start + len(piece) - len(piece.lstrip())
            found.append((text.count("\n", 0, offset) + 1, text.count("\n", 0, end - 1) + 1, key))
        start = end

    while index < length:
        char = text[index]
        if depth == 0 and char == "#" and not text[start:index].strip():
            end = index
            while True:
                end = text.find("\n", end)
                if end < 0:
                    end = length
                    break
                if text[end - 1] != "\\":
                    break
                end += 1
            flush(index)
            index = end
            flush(index)
            continue
        literal = LITERAL.match(text, index)
        if literal:
            index = literal.end()
            continue
        if char in "{(":
            depth += 1
        elif char in "})":
            depth -= 1
            if depth == 0 and char == "}":
                following = STATEMENT_END.match(text, index + 1)
                if following:
                    index = following.end() - 1
                    continue
                index += 1
                flush(index)
                continue
        elif char == ";" and depth == 0:
            index += 1
            flush(index)
            continue
        index += 1
    flush(length)
    return found


def unmoved_lines(text: str, moved: set[str]) -> frozenset[int]:
    return frozenset(line for first, last, key in top_level_blocks(text) if key not in moved
                     for line in range(first, last + 1))


def changes(trusted: Path, candidate: Path) -> list[Change]:
    """Changed .cpp and .h files; modified files carry the line numbers they added.

    In src/ files, lines inside blocks moved from deleted reconstructions or units are not added."""
    before, after = blobs(trusted), blobs(candidate)
    moved = {key for name in before if name not in after and name.endswith(".cpp")
             and (name.startswith("reconstructions/") or UNIT_FILE.fullmatch(name))
             for _, _, key in top_level_blocks(read_text(trusted, name) or "")}
    result = []
    for name, blob in sorted(after.items()):
        if before.get(name) == blob or not name.endswith((".cpp", ".h")):
            continue
        if name in before:
            old, new = read_text(trusted, name), read_text(candidate, name)
            added = added_lines(old or "", new or "")
            if added and moved and UNIT_FILE.fullmatch(name):
                added &= unmoved_lines(new or "", moved)
                result.append(Change(name, "M", added))
            elif added:
                result.append(Change(name, "M", added))
        elif moved and UNIT_FILE.fullmatch(name):
            result.append(Change(name, "A", unmoved_lines(read_text(candidate, name) or "", moved)))
        else:
            result.append(Change(name, "A", None))
    return result


def line_ranges(lines: frozenset[int]) -> list[tuple[int, int]]:
    ranges: list[list[int]] = []
    for line in sorted(lines):
        if ranges and ranges[-1][1] == line - 1:
            ranges[-1][1] = line
        else:
            ranges.append([line, line])
    return [(first, last) for first, last in ranges]


def clang_format_version(binary: str) -> str:
    output = subprocess.run([binary, "--version"], capture_output=True, text=True, timeout=30).stdout
    match = re.search(r"version ([0-9]+(?:\.[0-9]+)*)", output)
    return match[1] if match else output.strip()


def locate_clang_format(requested: str) -> str:
    found = shutil.which(requested)
    if not found:
        raise StyleError(f"clang-format {CLANG_FORMAT_VERSION} was not found; install it with "
                         f"python3 -m pip install clang-format=={CLANG_FORMAT_VERSION}")
    version = clang_format_version(found)
    if version != CLANG_FORMAT_VERSION:
        raise StyleError(f"clang-format {CLANG_FORMAT_VERSION} is required, found {version} at {found}; install it "
                         f"with python3 -m pip install clang-format=={CLANG_FORMAT_VERSION}")
    return found


def check_format(binary: str, config: Path, candidate: Path, change: Change) -> list[Failure]:
    command = [binary, f"--style=file:{config}", "--dry-run", "--Werror"]
    if change.added is not None:
        command += [f"--lines={first}:{last}" for first, last in line_ranges(change.added)]
    process = subprocess.run([*command, str(candidate / change.path)], capture_output=True, text=True, timeout=120)
    if not process.returncode:
        return []
    lines = sorted({int(match[2]) for match in CLANG_FORMAT_ERROR.finditer(process.stderr)})
    if not lines:
        raise StyleError(f"clang-format failed on {change.path}: {process.stderr.strip()[-500:]}")
    hint = "run clang-format -i with the repository .clang-format"
    return [Failure(1, change.path, line, f"not clang-formatted; {hint}") for line in lines[:MAX_REPORTED_PER_FILE]]


def check_casts(cxx: str, candidate: Path, change: Change) -> list[Failure]:
    path = (candidate / change.path).resolve()
    command = [cxx, *compiler.FLAGS, "-I", str(candidate.resolve() / "include"), "-Wno-everything",
               "-Werror=old-style-cast", "-ferror-limit=0", "-fsyntax-only", "-x", "c++", str(path)]
    process = subprocess.run(command, capture_output=True, text=True, timeout=120)
    fatal = FATAL_ERROR.search(process.stderr)
    if fatal:
        raise StyleError(f"cannot check casts in {change.path}: {fatal[0].strip()}")
    lines = sorted({int(match[2]) for match in OLD_STYLE_CAST.finditer(process.stderr)
                    if Path(match[1]).resolve() == path})
    lines = [line for line in lines if change.judges(line)]
    return [Failure(2, change.path, line, "C-style cast; use static_cast, reinterpret_cast or const_cast")
            for line in lines[:MAX_REPORTED_PER_FILE]]


def tokenize(text: str) -> list[tuple[str, int]]:
    """Identifiers, `::` and single characters with their line, with comments and literals blanked."""
    blanked = LITERAL.sub(lambda match: re.sub(r"[^\n]", " ", match[0]), text)
    starts = [0] + [match.end() for match in re.finditer(r"\n", blanked)]
    return [(match[0], bisect.bisect_right(starts, match.start())) for match in TOKEN.finditer(blanked)]


def opens_record(header: list[str]) -> bool:
    return (any(token in RECORD_KEYWORDS for token in header)
            and not {"enum", "(", "="} & set(header))


def placeholder_findings(text: str) -> list[tuple[int, str]]:
    """Placeholder identifiers and padding members, as (line, message).

    - identifiers Type<N>, level<N>, arg<N> and var_r<N>;
    - struct, class and union names Object, Storage and ObjectFields;
    - inside a struct, class or union: a member that is an array of bytes
      (unsigned char, uint8_t, u8) or whose name looks like padding (pad, padding, storage,
      unused, reserved, filler, gap, unk, unknown, with an optional suffix) and is not named
      unknown_<hex offset>.
    """
    tokens = tokenize(text)
    names = [token for token, _ in tokens]
    findings = []
    scopes: list[tuple[bool, int]] = []
    header: list[str] = []
    parentheses = 0
    for index, (token, line) in enumerate(tokens):
        following = names[index + 1] if index + 1 < len(names) else ""
        if PLACEHOLDER.fullmatch(token):
            findings.append((line, f"placeholder name '{token}'; name what it is"))
        elif token in RECORD_KEYWORDS and following in PLACEHOLDER_TYPES:
            findings.append((line, f"placeholder type name '{following}'; name what it is"))
        if token == "(":
            parentheses += 1
        elif token == ")":
            parentheses = max(parentheses - 1, 0)
        elif token == "{":
            scopes.append((opens_record(header), parentheses))
            header = []
        elif token == "}":
            if scopes:
                scopes.pop()
            header = []
        elif token == ";":
            header = []
        else:
            header.append(token)
            member = (scopes and scopes[-1] == (True, parentheses) and following in ("[", ";", "=")
                      and re.fullmatch(r"[A-Za-z_]\w*", token) and names[index - 1] not in NOT_A_MEMBER)
            if member:
                bytes_ = following == "[" and (names[index - 1] in ("uint8_t", "u8")
                                              or names[index - 2:index] == ["unsigned", "char"])
                if (bytes_ or PADDING_NAME.fullmatch(token)) and not UNKNOWN_FIELD.fullmatch(token):
                    findings.append((line, f"padding field '{token}' must be named unknown_<hex offset>"))
    return findings


def check_names(text: str, change: Change) -> list[Failure]:
    found = sorted({(line, message) for line, message in placeholder_findings(text) if change.judges(line)})
    return [Failure(3, change.path, line, message) for line, message in found[:MAX_REPORTED_PER_FILE]]


def normalise(text: str) -> str:
    return re.sub(r"\s+", " ", ADDRESS.sub("ID", text)).strip()


def check_duplicates(texts: dict[str, str], before: dict[str, str] | None = None) -> list[Failure]:
    """Fail when more than MAX_IDENTICAL files are the same text apart from addresses and ids.

    A group whose files all existed, were already identical to each other and all got shorter
    is existing duplication being reduced, so it passes.
    """
    before = before or {}
    groups: dict[str, list[str]] = {}
    for path, text in texts.items():
        groups.setdefault(hashlib.sha256(normalise(text).encode()).hexdigest(), []).append(path)

    def existing(paths: list[str]) -> bool:
        return (all(path in before and len(normalise(texts[path])) < len(normalise(before[path])) for path in paths)
                and len({normalise(before[path]) for path in paths}) == 1)

    return [Failure(4, sorted(paths)[0], None,
                    f"{len(paths)} changed files are identical apart from addresses and ids "
                    f"(more than {MAX_IDENTICAL}); write one macro or template and one line per use, see "
                    f"docs/style.md. Examples: {', '.join(sorted(paths)[:3])}")
            for paths in groups.values() if len(paths) > MAX_IDENTICAL and not existing(paths)]


def run(trusted: Path, candidate: Path, cxx: str, clang_format: str = "clang-format") -> list[Failure]:
    config = trusted.resolve() / ".clang-format"
    if not config.is_file():
        raise StyleError("the trusted checkout has no .clang-format")
    changed = changes(trusted, candidate)
    styled = [change for change in changed if change.new_style]
    failures: list[Failure] = []
    judged = [change for change in styled if change.added is None or change.added]
    if judged:
        binary = locate_clang_format(clang_format)
        with ThreadPoolExecutor(max_workers=4) as pool:
            formats = pool.map(lambda change: check_format(binary, config, candidate, change), judged)
            casts = pool.map(lambda change: check_casts(cxx, candidate, change), judged)
            for result in (*formats, *casts):
                failures += result
    for change in judged:
        text = read_text(candidate, change.path)
        if change.in_src and text is not None:
            failures += check_names(text, change)
    bulk = {change.path: text for change in changed
            if change.path.endswith(".cpp") and (change.in_src or change.path.startswith("reconstructions/"))
            and (change.added is None or change.added)
            and (text := read_text(candidate, change.path)) is not None}
    before = {path: text for path in bulk if (text := read_text(trusted, path)) is not None}
    failures += check_duplicates(bulk, before)
    return sorted(failures, key=lambda failure: (failure.path, failure.gate, failure.line or 0))


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--candidate", type=Path, default=Path.cwd(), help="checkout to judge (default: current directory)")
    base = parser.add_mutually_exclusive_group()
    base.add_argument("--trusted", type=Path, default=ROOT, help="checkout of the trusted base (default: this repository)")
    base.add_argument("--base", help="judge the candidate's changes since this git revision, e.g. origin/master")
    parser.add_argument("--compiler", default="clang++-18")
    parser.add_argument("--clang-format", default="clang-format")
    args = parser.parse_args(argv)
    try:
        candidate = args.candidate.resolve(strict=True)
        cxx = compiler.locate(args.compiler)
        if args.base:
            with tempfile.TemporaryDirectory(prefix="botw-style-") as directory:
                trusted = Path(directory) / "base"
                subprocess.run(["git", "-C", str(candidate), "worktree", "add", "-q", "--detach", str(trusted),
                                args.base], check=True, capture_output=True, timeout=600)
                try:
                    failures = run(trusted, candidate, cxx, args.clang_format)
                finally:
                    subprocess.run(["git", "-C", str(candidate), "worktree", "remove", "--force", str(trusted)],
                                   check=False, capture_output=True, timeout=600)
        else:
            failures = run(args.trusted.resolve(strict=True), candidate, cxx, args.clang_format)
    except (ValueError, OSError, subprocess.SubprocessError) as error:
        print(f"style_lint: {error}", file=sys.stderr)
        return 1
    for failure in failures:
        print(failure, file=sys.stderr)
    print(json.dumps({"status": "failed" if failures else "passed", "failures": len(failures)}))
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
