#pragma once

#include <cstdint>
#include <optional>

#include "guest_arena.h"

namespace botw::oracle {

// The allocator target is virtual. These v208 call sites identify its in/out byte count.
constexpr uint8_t allocation_size_index(uint32_t call_pc) {
    switch (call_pc) {
    case 0x03f765ccu:
    case 0x03f766b4u:
        return 3; // bufRealloc(heap, data, oldSize, &newSize)
    case 0x03f765f0u:
    case 0x03f766d8u:
        return 1; // bufAlloc(heap, &size)
    default:
        return 0;
    }
}

inline std::optional<uint32_t> read_stack_size(const GuestArena& arena, uint32_t addr) {
    if ((addr & 3u) || addr < GuestArena::STACK_BASE || addr > GuestArena::STACK_INIT_SP - 4u ||
        !arena.is_mapped(addr) || !arena.is_mapped(addr + 3u))
        return std::nullopt;
    return arena.r32(addr);
}

} // namespace botw::oracle
