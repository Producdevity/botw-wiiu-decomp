"""Exact function comparison; unsupported dependencies fail closed."""

import hashlib
import re
import struct

from .code_relocations import code_contract
from .data_relocations import contract
from .import_relocations import import_contract
from .elf import (ElfError, ElfObject, Relocation, SHF_ALLOC, SHF_EXECINSTR, SHF_WRITE,
                  SHN_ABS, SHN_COMMON, SHN_UNDEF, SHT_PROGBITS, STT_FUNC, STT_OBJECT,
                  STT_SECTION, Symbol, parse_object)


_WIDTHS = {0: 0, 1: 4, 4: 2, 5: 2, 6: 2, 10: 4, 11: 4, 26: 4}
FUNCTION_NAME = re.compile(r"fn_[0-9a-f]{8}\Z")


def _sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _address(value: int, label: str) -> int:
    if isinstance(value, bool) or not isinstance(value, int) or not 0 <= value <= 0xFFFFFFFF:
        raise ElfError(f"{label} must be an unsigned 32-bit address")
    return value


def _symbol_address(obj: ElfObject, symbol: Symbol, addend: int,
                    selected: Symbol, original_address: int,
                    bindings: dict[str, int], data_bindings: dict[str, int],
                    relocation_type: int, function_scope: dict | None = None,
                    emitted_vtables: dict[int, int] | None = None) -> int:
    if symbol.name in data_bindings:
        if emitted_vtables and symbol.index in emitted_vtables:
            if emitted_vtables[symbol.index] != data_bindings[symbol.name]:
                raise ElfError("emitted vtable binding disagrees with the unit's binding")
        elif (symbol.section_index != SHN_UNDEF or symbol.value != 0 or
                symbol.type not in (0, 1) or symbol.binding not in (1, 2)):
            raise ElfError("data binding requires an undefined object or untyped symbol")
        if relocation_type not in (1, 4, 5, 6):
            raise ElfError("data bindings require absolute address relocations")
        return _address(data_bindings[symbol.name] + addend, f"resolved data address of {symbol.name}")
    if symbol.section_index == SHN_COMMON:
        raise ElfError("common-symbol dependencies are unsupported")
    if symbol.section_index == SHN_ABS:
        if symbol.name not in bindings or bindings[symbol.name] != symbol.value:
            raise ElfError("absolute-symbol address disagrees with trusted binding")
    if symbol.section_index not in (SHN_UNDEF, SHN_ABS):
        section = obj.sections[symbol.section_index]
        if section.type != SHT_PROGBITS or not section.flags & SHF_EXECINSTR:
            raise ElfError(f"unverified local data dependency: {symbol.name or section.name}")
        if (function_scope is not None and symbol.type == STT_FUNC and
                symbol.name in function_scope and symbol.name != selected.name):
            if symbol.name not in bindings or bindings[symbol.name] != function_scope[symbol.name]["address"]:
                raise ElfError("supporting function requires its trusted original binding")
            return _address(bindings[symbol.name] + addend, f"resolved address of {symbol.name}")
        if symbol.section_index == selected.section_index:
            destination = symbol.value + addend
            if selected.value <= destination < selected.value + selected.size:
                return original_address + destination - selected.value
        if symbol.type != STT_FUNC:
            raise ElfError(f"unverified local dependency: {symbol.name or section.name}")
        if symbol.index != selected.index:
            raise ElfError(f"unverified local function: {symbol.name}")
    if not symbol.name or symbol.name not in bindings:
        raise ElfError(f"unresolved dependency: {symbol.name or '<unnamed symbol>'}")
    return _address(bindings[symbol.name] + addend,
                    f"resolved address of {symbol.name}")


def _ghs_file_marker(symbol: Symbol) -> bool:
    # GHS -g brackets each translation unit with empty ..bof./..eof. function symbols.
    return symbol.type == STT_FUNC and symbol.size == 0 and symbol.name.startswith(("..bof.", "..eof."))


def _ghs_local_aliases(definitions: list[Symbol]) -> dict[int, str]:
    """GHS -g gives each local function a global copy named "<name>...<encoded source path>".

    Returns alias symbol index -> local name for copies with the same section, value and size.
    """
    spans = {(symbol.name, symbol.section_index, symbol.value, symbol.size)
             for symbol in definitions if symbol.binding == 0}
    result = {}
    for symbol in definitions:
        name = symbol.name.split("...", 1)[0]
        if symbol.binding == 1 and "..." in symbol.name and (
                name, symbol.section_index, symbol.value, symbol.size) in spans:
            result[symbol.index] = name
    return result


def _vtable_slot(obj: ElfObject, relocation: Relocation, text_index: int, scope: dict,
                 aliases: dict[int, str], slot_bindings: dict[str, int]) -> int:
    """Absolute address of one vtable slot: a function the unit verifies, or a trusted slot binding."""
    symbol = obj.symbols[relocation.symbol_index]
    name = aliases.get(symbol.index, symbol.name)
    if relocation.type != 1 or relocation.addend or not name:
        raise ElfError("vtable slots must be plain absolute function addresses")
    if symbol.section_index == SHN_UNDEF:
        if name in slot_bindings:
            return slot_bindings[name]
        if name in scope:
            return scope[name]["address"]
    elif symbol.section_index == text_index and symbol.type == STT_FUNC and name in scope:
        return scope[name]["address"]
    raise ElfError(f"unverified vtable slot: {name}")


def _bound_vtables(obj: ElfObject, section, vtables: dict[str, dict], accepted: dict[int, int],
                   text_index: int, scope: dict, aliases: dict[int, str]) -> bool:
    """True when a read-only data section holds only vtables the unit binds, each equal to the original.

    Slots resolve to absolute addresses through verified unit functions and the vtable's trusted slot
    bindings; the linked bytes must hash to the manifest's original size and SHA-256.
    """
    if (not vtables or section.type != SHT_PROGBITS or section.flags & (SHF_WRITE | SHF_EXECINSTR)):
        return False
    members = [symbol for symbol in obj.symbols if symbol.section_index == section.index
               and symbol.type != STT_SECTION]
    spans = []
    for symbol in members:
        if (symbol.name not in vtables or symbol.type != STT_OBJECT or symbol.size != vtables[symbol.name]["size"]
                or symbol.value % 4 or symbol.value + symbol.size > section.size):
            return False
        spans.append((symbol.value, symbol.value + symbol.size, symbol))
    spans.sort(key=lambda item: item[0])
    end = 0
    for start, stop, _ in [*spans, (section.size, section.size, None)]:
        if start < end or len(section.data[end:start]) >= 4 or any(section.data[end:start]):
            return False
        end = stop
    linked = bytearray(section.data)
    for relocation in obj.relocations:
        if relocation.target_section != section.index:
            continue
        owner = next((symbol for start, stop, symbol in spans
                      if start <= relocation.offset and relocation.offset + 4 <= stop), None)
        if owner is None or relocation.offset % 4:
            raise ElfError(f"unaccounted relocation in {section.name}")
        entry = vtables[owner.name]
        slot_bindings = {name: int(value, 16) for name, value in entry.get("bindings", {}).items()}
        value = _vtable_slot(obj, relocation, text_index, scope, aliases, slot_bindings)
        linked[relocation.offset:relocation.offset + 4] = value.to_bytes(4, "big")
    for start, stop, symbol in spans:
        if _sha(bytes(linked[start:stop])) != vtables[symbol.name]["sha256"]:
            raise ElfError(f"emitted vtable differs from the original: {symbol.name}")
        accepted[symbol.index] = vtables[symbol.name]["address"]
    return True


def _validate_function_set(obj: ElfObject, scope: dict, vtables: dict[str, dict] | None = None) -> dict[int, int]:
    """A unit scope (sizes None) checks sizes per compared function and tolerates unbound helpers.

    Helpers stay unverified but unreachable: relocations resolve only through trusted bindings. Every
    required scope symbol must be emitted exactly once; a bound row that is not required may be
    missing. Returns the emitted vtables the unit binds, by symbol index.
    """
    unit = all(entry["size"] is None for entry in scope.values())
    definitions = [symbol for symbol in obj.symbols if symbol.type == STT_FUNC and
                   symbol.section_index != SHN_UNDEF and not _ghs_file_marker(symbol)]
    aliases = _ghs_local_aliases(definitions) if unit else {}
    definitions = [symbol for symbol in definitions if symbol.index not in aliases]
    names = [symbol.name for symbol in definitions]
    if unit:
        names = [name for name in names if FUNCTION_NAME.fullmatch(name) or name in scope]
        required = {name for name, entry in scope.items() if entry.get("required", True)}
        if len(names) != len(set(names)) or not required <= set(names) <= set(scope):
            unknown = sorted(set(names) - set(scope))
            missing = sorted(required - set(names))
            raise ElfError("compiled definitions differ from the unit's explicit and bound definitions"
                           + (f"; unassigned or macro-generated: {', '.join(unknown)}" if unknown else "")
                           + (f"; not emitted: {', '.join(missing)}" if missing else ""))
    elif len(definitions) != len(scope) or set(names) != set(scope):
        raise ElfError("defined functions differ from the trusted compilation set")
    sections = {symbol.section_index for symbol in definitions}
    if len(sections) != 1 or not 0 < next(iter(sections)) < len(obj.sections):
        raise ElfError("supporting functions require one executable section")
    section = obj.sections[next(iter(sections))]
    if section.type != SHT_PROGBITS or section.flags & (SHF_ALLOC | SHF_EXECINSTR) != SHF_ALLOC | SHF_EXECINSTR:
        raise ElfError("supporting functions require allocated executable PROGBITS")
    spans = []
    for symbol in definitions:
        if ((not unit and symbol.size != scope[symbol.name]["size"]) or not symbol.size or
                symbol.value % 4 or symbol.size % 4 or symbol.value + symbol.size > section.size):
            raise ElfError(f"supporting function size or range differs: {symbol.name}")
        spans.append((symbol.value, symbol.value + symbol.size))
    spans.sort()
    if any(left[1] > right[0] for left, right in zip(spans, spans[1:])):
        raise ElfError("overlapping supporting function bodies")
    accepted: dict[int, int] = {}
    vtable_sections = set()
    for other in obj.sections:
        if other.index == section.index or not other.flags & SHF_ALLOC or not other.size:
            continue
        if not (unit and _bound_vtables(obj, other, vtables or {}, accepted, section.index, scope, aliases)):
            raise ElfError(f"unverified allocated section: {other.name}")
        vtable_sections.add(other.index)
    for relocation in obj.relocations:
        target = obj.symbols[relocation.symbol_index]
        if (target.section_index in vtable_sections and relocation.target_section not in vtable_sections
                and obj.sections[relocation.target_section].flags & SHF_ALLOC
                and (relocation.target_section != section.index or target.index not in accepted)):
            raise ElfError(f"unaccounted reference to vtable data: {target.name or 'section symbol'}")
    for symbol in obj.symbols:
        if symbol.section_index == SHN_COMMON:
            raise ElfError(f"unverified common data: {symbol.name}")
    end = 0
    for start, stop in [*spans, (section.size, section.size)]:
        block = section.data[end:start]
        if (len(block) >= max(4, section.alignment) or len(block) % 4 or
                any(word not in (0, 0x60000000) for (word,) in struct.iter_unpack(">I", block))):
            raise ElfError("unverified bytes outside supporting functions")
        end = stop
    for relocation in obj.relocations:
        if relocation.target_section != section.index or relocation.type == 0:
            continue
        if relocation.type not in _WIDTHS:
            raise ElfError(f"unsupported relocation type {relocation.type} in supporting functions")
        width = _WIDTHS[relocation.type]
        if not any(start <= relocation.offset and relocation.offset + width <= stop for start, stop in spans):
            raise ElfError("relocation writes outside or across supporting functions")
    return accepted


def _validate_scope(obj: ElfObject, selected: Symbol, function_scope: dict | None = None,
                    vtables: dict[str, dict] | None = None) -> dict[int, int]:
    if function_scope is not None:
        return _validate_function_set(obj, function_scope, vtables)
    section = obj.sections[selected.section_index]
    for other in obj.sections:
        if other.index != section.index and other.flags & SHF_ALLOC and other.size:
            raise ElfError(f"unverified allocated section: {other.name}")
    for symbol in obj.symbols:
        if symbol.section_index == SHN_COMMON:
            raise ElfError(f"unverified common data: {symbol.name}")
        if (symbol.index != selected.index and symbol.type == STT_FUNC and
                symbol.section_index != SHN_UNDEF and not _ghs_file_marker(symbol)):
            raise ElfError(f"unverified additional function: {symbol.name}")
        if symbol.index == selected.index or symbol.section_index != section.index:
            continue
        if symbol.size and (symbol.value < selected.value or
                            symbol.value + symbol.size > selected.value + selected.size):
            raise ElfError(f"symbol extends outside selected function: {symbol.name}")
    padding = (section.data[:selected.value],
               section.data[selected.value + selected.size:])
    for block in padding:
        if len(block) >= max(4, section.alignment) or len(block) % 4:
            raise ElfError("unverified bytes outside selected function")
        if any(word not in (0, 0x60000000) for (word,) in struct.iter_unpack(">I", block)):
            raise ElfError("unverified bytes outside selected function")
    for relocation in obj.relocations:
        if relocation.target_section != section.index or relocation.type == 0:
            continue
        if not selected.value <= relocation.offset < selected.value + selected.size:
            raise ElfError("relocation writes outside selected function")
    return {}


def _apply(code: bytearray, offset: int, relocation: Relocation,
           destination: int, place: int) -> None:
    kind = relocation.type
    width = _WIDTHS[kind]
    if offset % min(width, 4):
        raise ElfError("misaligned relocation")
    if kind == 1:
        struct.pack_into(">I", code, offset, destination)
    elif kind in (4, 5, 6):
        if kind == 4:
            value = destination & 0xFFFF
        elif kind == 5:
            value = destination >> 16
        else:
            value = ((destination + 0x8000) >> 16) & 0xFFFF
        struct.pack_into(">H", code, offset, value)
    elif kind in (10, 11):
        instruction = struct.unpack_from(">I", code, offset)[0]
        opcode = 18 if kind == 10 else 16
        if instruction >> 26 != opcode or instruction & 2:
            raise ElfError("relative branch relocation has an incompatible instruction")
        displacement = destination - place
        bits, mask = (26, 0x03FFFFFC) if kind == 10 else (16, 0xFFFC)
        if displacement % 4 or not -(1 << (bits - 1)) <= displacement < (1 << (bits - 1)):
            raise ElfError("branch relocation is misaligned or out of range")
        struct.pack_into(">I", code, offset,
                         (instruction & ~mask) | (displacement & mask))
    elif kind == 26:
        value = destination - place
        if not -(1 << 31) <= value < (1 << 31):
            raise ElfError("REL32 relocation is out of range")
        struct.pack_into(">I", code, offset, value & 0xFFFFFFFF)


def _resolve_function(object_bytes: bytes, symbol_name: str, expected_size: int,
                      original_address: int,
                      symbol_bindings: dict[str, int],
                      data_bindings: dict[str, int] | None = None,
                      data_relocations: list | None = None,
                      function_scope: dict | None = None,
                      import_relocations: list | None = None,
                      unrelocated: list | None = None,
                      code_relocations: list | None = None,
                      vtables: dict[str, dict] | None = None) -> tuple[dict, bytes | None]:
    result = {"matched": False, "status": "rejected", "reason": ""}
    try:
        if not isinstance(object_bytes, bytes):
            raise ElfError("object input must be bytes")
        result.update(object_sha256=_sha(object_bytes), expected_size=expected_size,
                      symbol=symbol_name)
        if not isinstance(symbol_name, str) or not symbol_name:
            raise ElfError("a nonempty target symbol is required")
        _address(original_address, "original address")
        if (isinstance(expected_size, bool) or not isinstance(expected_size, int) or
                expected_size <= 0 or expected_size % 4 or original_address % 4):
            raise ElfError("PowerPC function address and size must be nonempty and word-aligned")
        if original_address + expected_size > 1 << 32:
            raise ElfError("reference function extends outside the 32-bit address space")
        if not isinstance(symbol_bindings, dict):
            raise ElfError("symbol bindings must be a dictionary")
        for name, address in symbol_bindings.items():
            if not isinstance(name, str) or not name:
                raise ElfError("invalid binding name")
            _address(address, f"binding {name}")
        data_bindings = {} if data_bindings is None else data_bindings
        if not isinstance(data_bindings, dict):
            raise ElfError("data bindings must be a dictionary")
        for name, address in data_bindings.items():
            if not isinstance(name, str) or not name or name in symbol_bindings or name == symbol_name:
                raise ElfError("invalid or conflicting data binding")
            _address(address, f"data binding {name}")
        expected_data = contract(expected_size, data_bindings, [] if data_relocations is None else data_relocations)
        imports = import_contract(expected_size, symbol_bindings,
                                  [] if import_relocations is None else import_relocations)
        import_symbols = {symbol for _, symbol, _, _, _ in imports}
        expected_imports = tuple((offset, symbol, target) for offset, symbol, _, _, target in imports)
        expected_code = code_contract(expected_size, symbol_bindings,
                                      [] if code_relocations is None else code_relocations)
        if symbol_name in symbol_bindings and symbol_bindings[symbol_name] != original_address:
            raise ElfError("target binding disagrees with its original address")
        obj = parse_object(object_bytes)
        candidates = [symbol for symbol in obj.symbols if symbol.name == symbol_name]
        if len(candidates) != 1:
            raise ElfError("target symbol must occur exactly once")
        selected = candidates[0]
        if selected.type != STT_FUNC or not 0 < selected.section_index < len(obj.sections):
            raise ElfError("target must be a defined function symbol")
        section = obj.sections[selected.section_index]
        if (section.type != SHT_PROGBITS or
                section.flags & (SHF_ALLOC | SHF_EXECINSTR) != SHF_ALLOC | SHF_EXECINSTR):
            raise ElfError("target function must be in allocated executable PROGBITS")
        if not selected.size or selected.size % 4 or selected.value % 4:
            raise ElfError("target function has an invalid size or alignment")
        result["actual_size"] = selected.size
        if selected.size != expected_size:
            result.update(status="mismatch", reason="function size differs")
            if unrelocated is not None:
                unrelocated.append(bytes(section.data[selected.value:selected.value + selected.size]))
            return result, None
        emitted_vtables = _validate_scope(obj, selected, function_scope, vtables)
        code = bytearray(section.data[selected.value:selected.value + selected.size])
        occupied = set()
        count = 0
        actual_data = []
        actual_imports = []
        actual_code = []
        for relocation in obj.relocations:
            if relocation.target_section != selected.section_index:
                continue
            if relocation.type not in _WIDTHS:
                raise ElfError(f"unsupported relocation type {relocation.type} in target section")
            width = _WIDTHS[relocation.type]
            if relocation.offset + width > section.size:
                raise ElfError("relocation write extends outside its section")
            end = selected.value + selected.size
            if relocation.offset >= end or relocation.offset + width <= selected.value:
                continue
            if relocation.offset < selected.value or relocation.offset + width > end:
                raise ElfError("relocation crosses a function boundary")
            if not width:
                continue
            offset = relocation.offset - selected.value
            covered = set(range(offset, offset + width))
            if occupied.intersection(covered):
                raise ElfError("overlapping relocation writes")
            occupied.update(covered)
            symbol = obj.symbols[relocation.symbol_index]
            destination = _symbol_address(obj, symbol, relocation.addend, selected,
                                          original_address, symbol_bindings, data_bindings, relocation.type, function_scope,
                                          emitted_vtables)
            if symbol.name in data_bindings:
                actual_data.append((offset, relocation.type, symbol.name, destination))
            elif relocation.type in (1, 4, 5, 6):
                actual_code.append((offset, relocation.type, symbol.name, destination))
            if symbol.name in import_symbols:
                if (relocation.type != 10 or relocation.addend or symbol.section_index != SHN_UNDEF):
                    raise ElfError("compiled import requires an undefined zero-addend REL24")
                actual_imports.append((offset, symbol.name, destination))
            _apply(code, offset, relocation, destination, original_address + offset)
            count += 1
        if tuple(sorted(actual_data)) != expected_data:
            raise ElfError("compiled data relocations disagree with trusted original fields")
        if tuple(sorted(actual_imports)) != expected_imports:
            raise ElfError("compiled import relocations disagree with trusted original fields")
        if tuple(sorted(actual_code)) != expected_code:
            raise ElfError("compiled code-address relocations disagree with trusted original fields")
        actual = bytes(code)
        result.update(actual_sha256=_sha(actual), relocations=count)
        return result, actual
    except (ValueError, struct.error) as exc:
        result.update(matched=False, status="rejected", reason=str(exc))
    return result, None


def compare_function(object_bytes: bytes, symbol_name: str, expected: bytes,
                     original_address: int,
                     symbol_bindings: dict[str, int], *,
                     data_bindings: dict[str, int] | None = None,
                     data_relocations: list | None = None,
                     import_relocations: list | None = None,
                     code_relocations: list | None = None,
                     function_scope: dict | None = None,
                     vtables: dict[str, dict] | None = None,
                     differences: dict[str, tuple[bytes, bytes]] | None = None) -> dict:
    if not isinstance(expected, bytes):
        return {"matched": False, "status": "rejected", "reason": "reference input must be bytes"}
    unrelocated = [] if differences is not None else None
    result, actual = _resolve_function(object_bytes, symbol_name, len(expected),
                                       original_address, symbol_bindings, data_bindings, data_relocations,
                                       function_scope, import_relocations=import_relocations, unrelocated=unrelocated,
                                       code_relocations=code_relocations, vtables=vtables)
    if unrelocated:
        differences[symbol_name] = (expected, unrelocated[0])
    result["expected_sha256"] = _sha(expected)
    if actual is not None:
        if actual == expected:
            result.update(matched=True, status="match", reason="exact relocated function bytes")
        else:
            difference = next(index for index, (a, b) in enumerate(zip(actual, expected)) if a != b)
            result.update(status="mismatch", reason="function bytes differ", first_difference=difference)
            if differences is not None:
                differences[symbol_name] = (expected, actual)
    return result


def compare_function_hash(object_bytes: bytes, symbol_name: str, expected_sha256: str,
                          expected_size: int, original_address: int,
                          symbol_bindings: dict[str, int], *,
                          data_bindings: dict[str, int] | None = None,
                          data_relocations: list | None = None,
                          import_relocations: list | None = None,
                          code_relocations: list | None = None,
                          function_scope: dict | None = None,
                          vtables: dict[str, dict] | None = None) -> dict:
    if (not isinstance(expected_sha256, str) or len(expected_sha256) != 64 or
            any(char not in "0123456789abcdef" for char in expected_sha256)):
        return {"matched": False, "status": "rejected", "reason": "invalid reference SHA-256"}
    result, actual = _resolve_function(object_bytes, symbol_name, expected_size,
                                       original_address, symbol_bindings, data_bindings, data_relocations,
                                       function_scope, import_relocations=import_relocations,
                                       code_relocations=code_relocations, vtables=vtables)
    result["expected_sha256"] = expected_sha256
    if actual is not None:
        if result["actual_sha256"] == expected_sha256:
            result.update(matched=True, status="match", reason="exact relocated function SHA-256")
        else:
            result.update(status="mismatch", reason="function SHA-256 differs")
    return result


def compare_function_set(object_bytes: bytes, references: list[dict], originals: dict[str, bytes] | None = None,
                         *, differences: dict[str, tuple[bytes, bytes]] | None = None) -> dict:
    """Verify every emitted function against a closed, trusted reference set."""
    report = {"matched": False, "status": "rejected", "reason": "", "results": []}
    try:
        if not isinstance(references, list) or not 2 <= len(references) <= 8:
            raise ElfError("a compilation set requires two to eight references")
        scope, ranges = {}, []
        for row in references:
            if not isinstance(row, dict):
                raise ElfError("invalid supporting reference")
            symbol, size, digest = row["symbol"], row["size"], row["sha256"]
            address = _address(int(row["address"], 16), "supporting original address")
            if (not isinstance(symbol, str) or not symbol or symbol in scope or type(size) is not int or
                    size <= 0 or size % 4 or address % 4 or address + size > 1 << 32):
                raise ElfError("invalid or duplicate supporting function range")
            if (not isinstance(digest, str) or len(digest) != 64 or
                    any(c not in "0123456789abcdef" for c in digest)):
                raise ElfError("invalid supporting reference SHA-256")
            scope[symbol] = {"address": address, "size": size}
            ranges.append((address, address + size))
        ranges.sort()
        if any(left[1] > right[0] for left, right in zip(ranges, ranges[1:])):
            raise ElfError("overlapping original supporting function ranges")
        if originals is not None and (not isinstance(originals, dict) or set(originals) != set(scope)):
            raise ElfError("original bytes must cover the entire compilation set")
        results = []
        for row in references:
            symbol = row["symbol"]
            for field in ("bindings", "data_bindings"):
                mapping = row.get(field, {})
                if (not isinstance(mapping, dict) or
                        any(not isinstance(name, str) or not name or not isinstance(value, str)
                            for name, value in mapping.items())):
                    raise ElfError(f"invalid supporting {field}")
            bindings = {name: _address(int(value, 16), "supporting binding") for name, value in row.get("bindings", {}).items()}
            for name, address in bindings.items():
                if name in scope and address != scope[name]["address"]:
                    raise ElfError("conflicting original supporting function binding")
            data = {name: int(value, 16) for name, value in row.get("data_bindings", {}).items()}
            if originals is not None:
                expected = originals[symbol]
                if not isinstance(expected, bytes) or len(expected) != row["size"] or _sha(expected) != row["sha256"]:
                    raise ElfError("original bytes disagree with the supporting reference")
            result, actual = _resolve_function(object_bytes, symbol, row["size"], scope[symbol]["address"],
                                               bindings, data, row.get("data_relocations", []), scope,
                                               row.get("import_relocations"),
                                               code_relocations=row.get("code_relocations"))
            result["expected_sha256"] = row["sha256"]
            if actual is not None:
                matched = actual == originals[symbol] if originals is not None else _sha(actual) == row["sha256"]
                result.update(matched=matched, status="match" if matched else "mismatch",
                              reason="exact supporting function bytes" if matched else "supporting function bytes differ")
                if not matched and originals is not None:
                    expected = originals[symbol]
                    result["first_difference"] = next(i for i, pair in enumerate(zip(expected, actual))
                                                      if pair[0] != pair[1])
                    if differences is not None:
                        differences[symbol] = (expected, actual)
            results.append(result)
        accepted = all(result["matched"] for result in results)
        if not accepted:
            for result in results:
                if result["matched"]:
                    result.update(matched=False, status="rejected", reason="another compilation-set member failed",
                                  individually_matched=True)
        report.update(matched=accepted, status="match" if accepted else "mismatch",
                      reason="all supporting functions match" if accepted else "compilation set did not fully match",
                      results=results)
    except (ValueError, TypeError, KeyError, struct.error) as exc:
        report.update(reason=str(exc))
    return report
