"""Read a locally supplied Cafe ELF, retaining original section addresses."""
from collections import defaultdict
from dataclasses import dataclass, field
from functools import cached_property
from bisect import bisect_left
import hashlib
from pathlib import Path
import struct
import zlib

from .code_relocations import COMPONENT_ORDER, PROFILES, code_contract
from .data_relocations import DATA_PROFILE, contract
from .import_relocations import IMPORT_PROFILE, MIXED_PROFILE, NAME, import_contract

_RELOCATION_RECORD = struct.Struct(">IBiIIHBB")


_RELOCATION_WIDTHS = {0: 0, 1: 4, 4: 2, 5: 2, 6: 2, 10: 4, 11: 4,
                      26: 4, 68: 4, 78: 4}


class RpxError(ValueError):
    pass


@dataclass(frozen=True)
class Section:
    index: int
    name: str
    kind: int
    flags: int
    address: int
    size: int
    data: bytes


@dataclass(frozen=True)
class Rpx:
    sha256: str
    entry: int
    sections: tuple[Section, ...]
    relocation_sites: frozenset[int]
    sorted_relocation_sites: tuple[int, ...]
    sorted_relocation_ends: tuple[int, ...]
    relocation_records: bytes = b""
    import_branches: dict[int, tuple[str, str, int]] = field(default_factory=dict)

    def has_relocation(self, address: int, size: int) -> bool:
        index = bisect_left(self.sorted_relocation_sites, address)
        return ((index > 0 and self.sorted_relocation_ends[index - 1] > address) or
                (index < len(self.sorted_relocation_sites) and
                 self.sorted_relocation_sites[index] < address + size))

    def text_address_targets(self) -> set[int]:
        """Destinations of absolute ADDR32/ADDR16_LO relocations, from any section."""
        result = set()
        for index in range(len(self.sorted_relocation_sites)):
            _, kind, addend, value, *_ = _RELOCATION_RECORD.unpack_from(
                self.relocation_records, index * _RELOCATION_RECORD.size)
            if kind in (1, 4):
                result.add((value + addend) & 0xFFFFFFFF)
        return result

    def _code_section(self, address: int, size: int) -> Section:
        if (type(address) is not int or type(size) is not int or
                size <= 0 or address < 0 or address + size > 0x100000000):
            raise RpxError("invalid function range")
        sections = [s for s in self.sections if s.kind == 1 and s.flags & 6 == 6 and
                    s.address <= address and address + size <= s.address + len(s.data)]
        if len(sections) != 1:
            raise RpxError("function must lie in exactly one executable section")
        return sections[0]

    def _data_section(self, address: int) -> Section:
        sections = [s for s in self.sections if s.kind in (1, 8) and s.flags & 2 and
                    not s.flags & (4 | 0x400 | 0x04000000) and
                    s.address <= address < s.address + s.size]
        if len(sections) != 1:
            raise RpxError("relocation destination must lie in allocated non-TLS data")
        return sections[0]

    @cached_property
    def _branch_targets(self) -> dict[int, tuple[frozenset[int], frozenset[int]]]:
        """Per executable section: unrelocated direct-call targets and conditional-branch targets."""
        result = {}
        for section in self.sections:
            if section.kind != 1 or section.flags & 6 != 6 or len(section.data) % 4:
                continue
            start, end = section.address, section.address + len(section.data)
            calls, conditional = set(), set()
            for index, (word,) in enumerate(struct.iter_unpack(">I", section.data)):
                op = word >> 26
                if op not in (16, 18) or not word & 1 and op == 18:
                    continue
                site = start + index * 4
                if self.has_relocation(site, 4):
                    continue
                bits = 26 if op == 18 else 16
                displacement = word & ((1 << bits) - 4)
                displacement -= (displacement & (1 << (bits - 1))) << 1
                target = (displacement if word & 2 else site + displacement) & 0xFFFFFFFF
                if not start <= target < end or target % 4:
                    continue
                if word & 1:
                    if target != site + 4:
                        calls.add(target)
                else:
                    conditional.add(target)
            result[section.index] = (frozenset(calls), frozenset(conditional))
        return result

    def _code_target(self, destination: int, section: Section, address: int, size: int) -> None:
        if destination % 4 or not section.address <= destination < section.address + len(section.data):
            raise RpxError("code-address destination must be aligned in the function's executable section")
        if address < destination < address + size:
            raise RpxError("code-address destination lies inside the referencing function")
        calls, conditional = self._branch_targets[section.index]
        if destination == self.entry or destination in calls:
            return
        previous = destination - 4
        if previous >= section.address and destination not in conditional:
            word = int.from_bytes(section.data[previous - section.address:destination - section.address], "big")
            terminal = word == 0x4E800020 or word >> 26 == 18 and not word & 3
            if terminal and (not self.has_relocation(previous, 4) or previous in self.import_branches):
                return
        raise RpxError("code-address destination lacks function-entry evidence")

    def _absolute_references(self, address: int, size: int, span: tuple[int, int],
                             components: frozenset[str]) -> tuple[list[dict], list[dict]]:
        section = self._code_section(address, size)
        if len(self.relocation_records) != len(self.sorted_relocation_sites) * _RELOCATION_RECORD.size:
            raise RpxError("original relocation metadata is unavailable")
        first = bisect_left(self.sorted_relocation_sites, address)
        if first and self.sorted_relocation_ends[first - 1] > address:
            first -= 1
        last = bisect_left(self.sorted_relocation_sites, address + size)
        data, code = [], []
        for index in range(first, last):
            site, kind, addend, value, symbol_size, shndx, info, other = _RELOCATION_RECORD.unpack_from(
                self.relocation_records, index * _RELOCATION_RECORD.size)
            width = _RELOCATION_WIDTHS[kind]
            if site < address or site + width > address + size:
                raise RpxError("original relocation crosses a function boundary")
            if kind not in (1, 4, 5, 6) or not components & {"data", "code"}:
                raise RpxError("unsupported or ambiguous original relocation for this profile")
            if not 0 < shndx < len(self.sections) or info >> 4 not in (0, 1, 2) or info & 15 not in (0, 1, 3):
                raise RpxError("original relocation requires a defined data symbol")
            anchor = self.sections[shndx]
            destination = value + addend
            if not 0 <= destination <= 0xFFFFFFFF:
                raise RpxError("original relocation address exceeds 32 bits")
            if "code" in components and anchor.kind == 1 and anchor.flags & 6 == 6:
                # The pinned GHS link anchors code addresses on executable section symbols.
                if info & 15 != 3 or value != anchor.address or symbol_size or other & ~3:
                    raise RpxError("original code symbol disagrees with its section")
                self._code_target(destination, section, *span)
                target = code
            else:
                if "data" not in components:
                    raise RpxError("data-address relocation requires a data-address profile")
                if (self._data_section(value) != anchor or value + symbol_size > anchor.address + anchor.size or
                        other & ~3):
                    raise RpxError("original data symbol disagrees with its section")
                self._data_section(destination)
                target = data
            expected = (destination if kind == 1 else destination & 0xFFFF if kind == 4
                        else destination >> 16 if kind == 5
                        else ((destination + 0x8000) >> 16) & 0xFFFF)
            offset = site - section.address
            actual = int.from_bytes(section.data[offset:offset + width], "big")
            if actual != expected:
                raise RpxError("original relocation field differs from its link-address value")
            target.append({"site": site, "type": kind, "destination": destination})
        return data, code

    def data_references(self, address: int, size: int) -> tuple[dict, ...]:
        return tuple(self._absolute_references(address, size, (address, size), frozenset({"data"}))[0])

    def import_references(self, address: int, size: int):
        self._code_section(address, size)
        first = bisect_left(self.sorted_relocation_sites, address)
        if first and self.sorted_relocation_ends[first - 1] > address:
            raise RpxError("original relocation crosses a function boundary")
        last = bisect_left(self.sorted_relocation_sites, address + size)
        if first == last:
            raise RpxError("import profile requires original import relocations")
        result = []
        for index in range(first, last):
            site = self.sorted_relocation_sites[index]
            if site + 4 > address + size or site not in self.import_branches:
                raise RpxError("unsupported or ambiguous original import relocation")
            library, name, target = self.import_branches[site]
            result.append((site - address, f"fn_{target:08x}", library, name, target))
        return tuple(result)

    def classify_references(self, address: int, size: int,
                            components: frozenset[str] = frozenset(COMPONENT_ORDER)):
        """Split a span's original relocations into data, import and code-address fields."""
        self._code_section(address, size)
        end = address + size
        first = bisect_left(self.sorted_relocation_sites, address)
        last = bisect_left(self.sorted_relocation_sites, end)
        sites = [site for site in self.sorted_relocation_sites[first:last]
                 if site in self.import_branches] if "import" in components else []
        data, code, imports = [], [], []
        cursor = address
        for site in sites:
            if site + 4 > end:
                raise RpxError("original relocation crosses a function boundary")
            if cursor < site:
                found = self._absolute_references(cursor, site - cursor, (address, size), components)
                data.extend(found[0])
                code.extend(found[1])
            (_, symbol, library, name, target), = self.import_references(site, 4)
            imports.append((site - address, symbol, library, name, target))
            cursor = site + 4
        if cursor < end:
            found = self._absolute_references(cursor, end - cursor, (address, size), components)
            data.extend(found[0])
            code.extend(found[1])
        return tuple(data), tuple(imports), tuple(code)

    def references(self, address: int, size: int, profile: str):
        """Original fields of a relocated profile; each listed component must occur."""
        if profile not in PROFILES or not PROFILES[profile]:
            raise RpxError("unsupported original reference profile")
        components = PROFILES[profile]
        data, imports, code = self.classify_references(address, size, components)
        present = {"data": data, "import": imports, "code": code}
        if not all(present[part] for part in components):
            parts = " and ".join(part for part in COMPONENT_ORDER if part in components)
            raise RpxError(f"original profile requires original {parts} relocations")
        return data, imports, code

    def mixed_references(self, address: int, size: int):
        data, imports, _ = self.references(address, size, MIXED_PROFILE)
        return data, imports

    def read(self, address: int, size: int, *, profile: str = "unrelocated") -> bytes:
        if profile not in PROFILES:
            raise RpxError("unsupported original reference profile")
        section = self._code_section(address, size)
        if PROFILES[profile]:
            self.references(address, size, profile)
        elif self.has_relocation(address, size):
            raise RpxError("original RPX relocations require a verified canonicalisation profile")
        return section.data[address - section.address:address - section.address + size]


def _import_branch(site, section, symbol, value, name_offset, strings):
    if not (symbol.kind == 0x80000002 and symbol.flags & 6 == 6
            and symbol.address + 8 <= value < symbol.address + symbol.size
            and value % 4 == 0 and symbol.name.startswith(".fimport_")):
        return None
    library = symbol.name.removeprefix(".fimport_")
    end = strings.find(b"\0", name_offset)
    if name_offset == 0 or end < 0:
        return None
    name = strings[name_offset:end].decode("ascii", errors="replace")
    if not NAME.fullmatch(library) or not NAME.fullmatch(name):
        return None
    word = struct.unpack_from(">I", section.data, site - section.address)[0]
    if word >> 26 != 18 or word & 2:
        return None
    displacement = word & 0x03FFFFFC
    if displacement & 0x02000000:
        displacement -= 0x04000000
    target = site + displacement
    if not section.address + section.size <= target < 1 << 32:
        return None
    return library, name, value, target


def parse(data: bytes) -> Rpx:
    if not isinstance(data, bytes) or len(data) < 52 or data[:7] != b"\x7fELF\x01\x02\x01":
        raise RpxError("expected ELF32 big-endian RPX")
    if data[7:16] != b"\xca\xfe" + bytes(7):
        raise RpxError("unsupported Cafe ELF ABI")
    fields = struct.unpack_from(">HHIIIIIHHHHHH", data, 16)
    kind, machine, version, entry, programs, table, flags, header_size, program_stride, program_count, stride, count, names = fields
    if machine != 20 or version != 1 or kind != 0xFE01:
        raise RpxError("expected Cafe PowerPC RPX executable")
    if programs or program_stride or program_count or flags:
        raise RpxError("unsupported RPX program headers or flags")
    if header_size != 52 or stride != 40 or not 0 < count <= 4096 or not 0 < names < count:
        raise RpxError("invalid ELF section header metadata")
    if table < 52 or table % 4 or table + count * stride > len(data):
        raise RpxError("truncated ELF section table")
    headers = [struct.unpack_from(">10I", data, table + i * stride) for i in range(count)]
    if headers[0] != (0,) * 10:
        raise RpxError("invalid null section or extended numbering")
    if headers[names][1] != 3:
        raise RpxError("section names must use a string table")
    contents = []
    total = 0
    for header in headers:
        _, typ, flags, address, offset, size, _, _, alignment, _ = header
        if alignment and (alignment & (alignment - 1) or address % alignment):
            raise RpxError("invalid section alignment")
        if typ in (0, 8):
            if typ == 0 and any(header):
                raise RpxError("invalid null section")
            if address + size > 0x100000000:
                raise RpxError("section exceeds the 32-bit address space")
            contents.append(b"")
            continue
        if offset + size > len(data):
            raise RpxError("section extends beyond input")
        block = data[offset:offset + size]
        if flags & 0x08000000:
            if len(block) < 4:
                raise RpxError("truncated compressed section")
            expected = int.from_bytes(block[:4], "big")
            if expected > 128 * 1024 * 1024:
                raise RpxError("section exceeds decompression limit")
            inflater = zlib.decompressobj()
            try:
                block = inflater.decompress(block[4:], expected + 1)
            except zlib.error as exc:
                raise RpxError("invalid compressed section") from exc
            if len(block) != expected or not inflater.eof or inflater.unused_data:
                raise RpxError("compressed section length or stream mismatch")
        total += len(block)
        if total > 512 * 1024 * 1024:
            raise RpxError("RPX exceeds decompression budget")
        contents.append(block)
    names_data = contents[names]
    if not names_data or names_data[0] or names_data[-1]:
        raise RpxError("invalid section name string table")
    sections = []
    for i, (header, block) in enumerate(zip(headers, contents)):
        name, typ, flags, address, _, size, _, _, _, _ = header
        if name >= len(names_data):
            raise RpxError("invalid section name offset")
        end = names_data.find(b"\0", name)
        if end < 0:
            raise RpxError("unterminated section name")
        try:
            label = names_data[name:end].decode("ascii")
        except UnicodeDecodeError as exc:
            raise RpxError("non-ASCII section name") from exc
        sections.append(Section(i, label, typ, flags, address,
                                size if typ == 8 else len(block), block))
        if address + sections[-1].size > 0x100000000:
            raise RpxError("section exceeds the 32-bit address space")
    allocated = sorted((s.address, s.address + s.size) for s in sections if s.flags & 2 and s.size)
    if any(left[1] > right[0] for left, right in zip(allocated, allocated[1:])):
        raise RpxError("overlapping allocated sections")
    relocations = {}
    import_candidates = {}
    for header, block in zip(headers, contents):
        _, typ, _, _, _, _, link, target, _, entsize = header
        if typ == 4:
            if entsize != 12 or len(block) % 12 or not 0 < target < count:
                raise RpxError("invalid RPX relocation section")
            if not 0 < link < count or headers[link][1] != 2:
                raise RpxError("relocations must link to a symbol table")
            symbols = contents[link]
            if headers[link][9] != 16 or not symbols or len(symbols) % 16:
                raise RpxError("invalid RPX symbol table")
            destination = sections[target]
            if destination.kind != 1 or not destination.flags & 2:
                raise RpxError("relocations must target allocated PROGBITS")
            for offset in range(0, len(block), 12):
                site, info, addend = struct.unpack_from(">IIi", block, offset)
                kind = info & 0xFF
                if info >> 8 >= len(symbols) // 16:
                    raise RpxError("relocation has an invalid symbol index")
                if kind not in _RELOCATION_WIDTHS:
                    raise RpxError(f"unsupported original RPX relocation type {kind}")
                width = _RELOCATION_WIDTHS[kind]
                if not width:
                    continue
                if site % min(width, 4) or not destination.address <= site or site + width > destination.address + destination.size:
                    raise RpxError("relocation write is outside or misaligned in its target section")
                if site in relocations:
                    raise RpxError("overlapping relocation writes")
                symbol_name, value, symbol_size, symbol_info, other, shndx = struct.unpack_from(">IIIBBH", symbols, (info >> 8) * 16)
                relocations[site] = _RELOCATION_RECORD.pack(site, kind, addend, value, symbol_size, shndx, symbol_info, other)
                strings_index = headers[link][6]
                if (kind == 10 and not addend and destination.flags & 4 and symbol_info == 0x12
                        and not other and not symbol_size and 0 < shndx < count
                        and 0 < strings_index < count and headers[strings_index][1] == 3):
                    branch = _import_branch(site, destination, sections[shndx], value, symbol_name,
                                            contents[strings_index])
                    if branch is not None:
                        import_candidates[site] = branch
        elif typ == 9:
            raise RpxError("implicit-addend RPX relocations are unsupported")
    sites = tuple(sorted(relocations))
    ends = tuple(site + _RELOCATION_WIDTHS[relocations[site][4]] for site in sites)
    if any(end > site for end, site in zip(ends, sites[1:])):
        raise RpxError("overlapping relocation writes")
    targets_by_symbol = defaultdict(set)
    symbols_by_target = defaultdict(set)
    for library, name, value, target in import_candidates.values():
        symbol = (library, name, value)
        targets_by_symbol[symbol].add(target)
        symbols_by_target[target].add(symbol)
    import_branches = {
        site: (library, name, target)
        for site, (library, name, value, target) in import_candidates.items()
        if len(targets_by_symbol[library, name, value]) == len(symbols_by_target[target]) == 1
    }
    return Rpx(hashlib.sha256(data).hexdigest(), entry, tuple(sections),
               frozenset(sites), sites, ends, b"".join(relocations[site] for site in sites),
               import_branches)


def load(path: Path, expected_sha256: str) -> Rpx:
    data = path.read_bytes()
    actual = hashlib.sha256(data).hexdigest()
    if actual != expected_sha256:
        raise RpxError(f"wrong RPX: expected {expected_sha256}, received {actual}")
    return parse(data)


def reference_bytes(image: Rpx, row: dict) -> bytes:
    address, size = int(row["address"], 16), row["size"]
    profile = row.get("original_profile", "unrelocated")
    if profile not in PROFILES:
        raise RpxError("unsupported original reference profile")
    components = PROFILES[profile]
    if "import_relocations" in row and "import" not in components:
        raise RpxError("import relocations require the import profile")
    if ("data_bindings" in row or "data_relocations" in row) and "data" not in components:
        raise RpxError("data bindings require the data-address profile")
    if "code_relocations" in row and "code" not in components:
        raise RpxError("code relocations require a code-address profile")
    if not components:
        return image.read(address, size)
    original_data, original_imports, original_code = image.references(address, size, profile)
    bindings = {name: int(value, 16) for name, value in row.get("bindings", {}).items()}
    if "import" in components:
        expected = import_contract(size, bindings, row.get("import_relocations", []))
        if original_imports != expected:
            raise RpxError("trusted import relocation contract disagrees with original fields")
    if "data" in components:
        data_bindings = {name: int(value, 16) for name, value in row.get("data_bindings", {}).items()}
        try:
            expected = contract(size, data_bindings, row.get("data_relocations", []))
        except ValueError as exc:
            raise RpxError(str(exc)) from exc
        # Vtable bindings name the data by its symbol; the field and its destination must still agree.
        actual = tuple((item["site"] - address, item["type"], item["destination"]) for item in original_data)
        if actual != tuple((offset, kind, destination) for offset, kind, _, destination in expected):
            raise RpxError("trusted data relocation contract disagrees with original fields")
    if "code" in components:
        try:
            expected = code_contract(size, bindings, row.get("code_relocations", []))
        except ValueError as exc:
            raise RpxError(str(exc)) from exc
        actual = tuple((item["site"] - address, item["type"], f"fn_{item['destination']:08x}",
                        item["destination"]) for item in original_code)
        if actual != expected:
            raise RpxError("trusted code relocation contract disagrees with original fields")
    section = image._code_section(address, size)
    return section.data[address - section.address:address - section.address + size]


def vtable_bytes(image: Rpx, address: int, size: int) -> bytes:
    """Linked bytes of an original vtable: its slots hold absolute function addresses."""
    section = image._data_section(address)
    if address + size > section.address + section.size:
        raise RpxError("vtable extends past its data section")
    return section.data[address - section.address:address - section.address + size]


def check_vtables(image: Rpx, row: dict) -> None:
    for name, entry in row.get("vtables", {}).items():
        data = vtable_bytes(image, int(row["data_bindings"][name], 16), entry["size"])
        if hashlib.sha256(data).hexdigest() != entry["sha256"]:
            raise RpxError(f"vtable reference disagrees with original: {name} in {row['id']}")
