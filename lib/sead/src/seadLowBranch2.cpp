#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const void* ptr) { writeU32(p, toGuestAddr(ptr)); }

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 strAddr) {
    writeU32(buf + 0x00u, strAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline u8* initShaderPassNodeBase(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg,
                                                   u32 vtableAddr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, ownerArg);
    writeU32(self + 0x04u, nameArg);
    writeU32(self + 0x08u, infoArg);
    writeU32(self + 0x20u, 0x10351078u);

    u8* const listNode = self + 0x0cu;
    writePtr(listNode + 0x00u, listNode);
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writeU32(listNode + 0x0cu, 0xffffffffu);

    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x20u, 0x10351288u);

    const u32 tableIdx = callU32(0x039becd4u, nameArg);
    writeU32(self + 0x24u, tableIdx);

    const u32 hash0 = callU32(0x030c5d30u, readGuestPtr(tableIdx * 0x20u + 0x1047de20u));
    writeU32(self + 0x28u, hash0);

    const u32 storedIdx = readU32(self + 0x24u);
    const u32 hash1 = callU32(0x030c5d30u, readGuestPtr(storedIdx * 0x20u + 0x1047de24u));
    writeU32(self + 0x2cu, hash1);

    writeU32(self + 0x20u, vtableAddr);
    return self;
}

} // namespace

namespace sead {

u8* lookupAnimEntry03a6c1d8([[maybe_unused]] u32 unused0, u32 count0, [[maybe_unused]] u32 unused2,
                            u32 count1, s32 mode, u32 count2, u32 count3, u32 count5,
                            [[maybe_unused]] u32 unused8, u8 count4) {
    const u32 tableIdx = (mode == 0) ? 0xa2u : 0xa3u;
    const u8* const tableMgr = readGuestPtr(0x1047ed58u);
    const u8* entryPtr = nullptr;
    if (tableIdx < readU32(tableMgr + 0x14u)) {
        entryPtr = readPtr(readPtr(tableMgr + 0x1cu) + tableIdx * 4u);
    }

    const u8* const entry = readPtr(entryPtr);
    const u32 subCount = readU32(entry + 0x14u);
    const u8* const subBase = readPtr(entry + 0x18u);

    const u8* const sub0 = subBase;
    const u8* const sub1 = (subCount > 1u) ? (subBase + 0x1cu) : subBase;
    const u8* const sub2 = (subCount > 2u) ? (subBase + 0x38u) : subBase;
    const u8* const sub3 = (subCount > 3u) ? (subBase + 0x54u) : subBase;
    const u8* const sub4 = (subCount > 4u) ? (subBase + 0x70u) : subBase;
    const u8* const sub5 = (subCount > 5u) ? (subBase + 0x8cu) : subBase;

    const u32 totalU = static_cast<u32>(readU16(sub0 + 0x18u)) * count0 +
                       static_cast<u32>(readU16(sub1 + 0x18u)) * count1 +
                       static_cast<u32>(readU16(sub2 + 0x18u)) * count2 +
                       static_cast<u32>(readU16(sub3 + 0x18u)) * count3 +
                       static_cast<u32>(readU16(sub4 + 0x18u)) * static_cast<u32>(count4) +
                       static_cast<u32>(readU16(sub5 + 0x18u)) * count5;
    const s32 total = static_cast<s32>(totalU);
    if (total < 1) {
        return readPtr(entry + 0x08u);
    }

    u8* result = readPtr(entry + 0x10u);
    if (static_cast<u32>(total - 1) < readU32(entry + 0x0cu)) {
        result += static_cast<u32>(total - 1) * 0xacu;
    }
    return result;
}

u8* initRenderStateObj039d9a70(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x244u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x039b329cu, self);
    callVoid(0x03ad4ed0u, self + 0x1f0u);
    writeU32(self + 0x00u, 0x10352f4cu);
    writeU32(self + 0x208u, 0x10352f94u);
    writeU32(self + 0x20cu, 1u);
    writeU32(self + 0x210u, 0u);
    writeU32(self + 0x214u, 0u);
    writeU32(self + 0x21cu, 0u);
    writeU32(self + 0x220u, 0u);
    writeU32(self + 0x224u, 0u);
    writeU32(self + 0x228u, 0u);
    writeU32(self + 0x22cu, 0u);
    writeU32(self + 0x230u, 0u);
    writeU32(self + 0x234u, 0x10352f28u);
    writeU32(self + 0x238u, 1u);
    return self;
}

u8* initShaderParamEntry03a0501c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xa8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x10356b50u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0x103u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0x22u);
    writeU32(self + 0x18u, 0x3cu);
    writeU32(self + 0x1cu, 0x22u);
    writeU32(self + 0x20u, 0x1du);
    writeU32(self + 0x24u, 0x1du);
    writeU32(self + 0x28u, 0x22u);
    writeU32(self + 0x2cu, 1u);
    writeU32(self + 0x30u, 9u);
    writeU32(self + 0x34u, 9u);
    callVoid(0x030bb49cu, self + 0x38u);

    const u32 c0 = readGuestU32(0x1054a4fcu);
    const u32 c1 = readGuestU32(0x1054a500u);
    const u32 c2 = readGuestU32(0x1054a504u);
    const u32 c3 = readGuestU32(0x1054a508u);
    writeU32(self + 0x74u, c0);
    writeU32(self + 0x78u, c1);
    writeU32(self + 0x7cu, c2);
    writeU32(self + 0x80u, c3);
    writeU32(self + 0x84u, c0);
    writeU32(self + 0x88u, c1);
    writeU32(self + 0x8cu, c2);
    writeU32(self + 0x90u, c3);

    const f32 v0 = readGuestF32(0x10356948u);
    const f32 v1 = readGuestF32(0x1035694cu);
    writeF32(self + 0x94u, v0);
    writeF32(self + 0x98u, v0);
    writeF32(self + 0x9cu, v0);
    writeF32(self + 0xa0u, v1);
    writeF32(self + 0xa4u, readGuestF32(0x10356950u));
    return self;
}

void setupRenderTargetBinding039b2324(u8* self, u32 contextArg, u8* binding) {
    if (readU8(readPtr(self + 0x04u) + 0xa84u) == 0u) {
        return;
    }
    callVoid(0x03a05278u, readPtr(self + 0x1f0u), static_cast<u32>(readU8(binding)), 0x1801u);
    callVoid(0x03a08e38u, readPtr(self + 0x1f0u), contextArg, static_cast<u32>(readU8(binding)));

    u8* const mgr = readPtr(self + 0x1f0u);
    const u32 idx = static_cast<u32>(readU8(binding));
    const u32 count = readU32(mgr + 0x04u);
    u8* const base = readPtr(mgr + 0x08u);
    u8* const entry = (idx < count) ? (base + idx * 0x3444u) : base;
    const u32 flags = readU32(entry + 0x08u);
    const u32 bit0 = flags & 1u;
    const u32 bit11 = (flags >> 11u) & 1u;

    u8* ptr = nullptr;
    if (bit0 != 0u) {
        ptr = entry + 0xc94u;
    } else if (bit11 != 0u) {
        ptr = entry + 0x1864u;
    }
    if (ptr != nullptr) {
        writePtr(binding + 0x60u, ptr);
        writePtr(binding + 0x5cu, ptr);
    }

    if (bit11 != 0u) {
        u8* const mgr2 = readPtr(self + 0x1f0u);
        const u32 idx2 = static_cast<u32>(readU8(binding));
        u8* entry2 = readPtr(mgr2 + 0x08u);
        if (idx2 < readU32(mgr2 + 0x04u)) {
            entry2 += idx2 * 0x3444u;
        }
        writePtr(binding + 0x60u, entry2 + 0x1864u);
    }

    callVoid(0x0399c200u, binding, contextArg, 0u);
}

void updateRenderBinding039d74c8(u8* self, u32 contextArg, u8* binding, const u8* table) {
    const u64 checkRes = callU64(0x039d3d60u, self, contextArg, binding, table);
    if (static_cast<u32>(checkRes >> 32u) == 0u ||
        ((readU32(binding + 0x228u) >> 14u) & 1u) == 0u) {
        return;
    }

    const u32 idx = static_cast<u32>(readU8(binding));
    const u32 count = readU32(table + 0x04u);
    const u8* const base = readPtr(table + 0x08u);
    const u8* const entry = (idx < count) ? (base + idx * 0x3444u) : base;
    if (((readU32(entry + 0x08u) >> 11u) & 1u) == 0u) {
        return;
    }

    const u8* const subBase = entry + 0x190cu;
    const u8* const subObj = readPtr(entry + 0x2e5cu);
    const u32 val_1 = static_cast<u32>(checkRes & 0xffffffffu);
    const u8 flagByte = readU8(readPtr(self + 0x04u) + 0xba4u);

    if (((readU32(subObj + 0x788u) >> 1u) & 1u) == 0u) {
        const u8* extra = nullptr;
        if (((readU32(subObj + 0x10b4u) >> 1u) & 1u) != 0u) {
            extra = subObj + 0xb60u;
        }
        callVoid(0x03a70474u, readPtr(self + 0x38cu), val_1, idx, readU32(binding + 0x1b0u),
                 subBase, extra, extra, flagByte);
    } else {
        const u8* const extra = subObj + 0x234u;
        callVoid(0x03a70474u, readPtr(self + 0x38cu), val_1, idx, readU32(binding + 0x1b0u),
                 subBase, extra, extra, flagByte);
    }

    const u8 outIdx = readU8(binding);
    u8* const mgr = readPtr(self + 0x38cu);
    u8* outEntry = readPtr(mgr + 0x194u);
    if (static_cast<u32>(outIdx) < readU32(mgr + 0x190u)) {
        outEntry += static_cast<u32>(outIdx) * 0x1194u;
    }
    writePtr(binding + 0x48u, outEntry + 0x600u);
}

u8* initResourceLoader03a10b0c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0308ed04u, self);
    writePtr(self + 0x10u, self);
    writeU32(self + 0x14u, 0x10357c60u);
    writeU32(self + 0x18u, 0x10263910u);
    callVoid(0x030a594cu, self + 0x1cu);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x50u, 0x10357d24u);
    writeU32(self + 0x28u, 0x10357d44u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x4cu, 0u);

    u8* const sub = self + 0x2cu;
    writeU32(sub + 0x0cu, 0u);
    writeU16(sub + 0x08u, 0u);
    writeU32(sub + 0x00u, 0x10357c94u);
    writeU16(sub + 0x0au, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x00u, 0x10357d54u);
    writeU32(self + 0x44u, 0u);
    return self;
}

u8* initShaderPassNodeA039c9964(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351ea8u);
}

u8* initShaderPassNodeB039c9aa0(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351560u);
}

u8* initShaderPassNodeC039c9bdc(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351618u);
}

u8* initShaderPassNodeD039c9d18(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x103516d0u);
}

u8* initShaderPassNodeE039c9e54(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351788u);
}

u8* initShaderPassNodeF039c9f90(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351840u);
}

u8* initShaderPassNodeG039ca0cc(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x103518f8u);
}

u8* initShaderPassNodeH039ca208(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10352010u);
}

u8* initShaderPassNodeI039ca344(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x103524f0u);
}

u8* initShaderPassNodeJ039ca480(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x103525a0u);
}

u8* initShaderPassNodeK039ca5bc(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351df8u);
}

u8* initShaderPassNodeL039ca6f8(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x103520c0u);
}

u8* initShaderPassNodeM039ca834(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10352178u);
}

u8* initShaderPassNodeN039ca970(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x103522d8u);
}

u8* initShaderPassNodeO039caaac(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x103519b0u);
}

u8* initShaderPassNodeP039cabe8(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351a68u);
}

u8* initShaderPassNodeQ039cad24(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351b20u);
}

u8* initShaderPassNodeR039cae60(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351bd8u);
}

u8* initShaderPassNodeS039caf9c(u8* self, u32 ownerArg, u32 nameArg, u32 infoArg) {
    return initShaderPassNodeBase(self, ownerArg, nameArg, infoArg, 0x10351c90u);
}

void updatePassSizeFlags03aa46b0(u8* self) {
    const u8* const tableMgr = readGuestPtr(0x1047ed58u);
    u32 flags = readU32(self + 0x1394u);
    const u8* entryPtr = nullptr;
    if (readU32(tableMgr + 0x14u) > 8u) {
        entryPtr = readPtr(readPtr(tableMgr + 0x1cu) + 0x20u);
    }

    u32 total = 0u;
    writeU32(self + 0x10b8u, 0u);
    if (((flags >> 2u) & 1u) != 0u) {
        const u8* const entry = readPtr(entryPtr);
        total = static_cast<u32>(readU16(readPtr(entry + 0x18u) + 0x18u)) << 1u;
        flags = readU32(self + 0x1394u);
        writeU32(self + 0x10b8u, total);
    } else if ((flags & 0x18u) != 0u) {
        const u8* const entry = readPtr(entryPtr);
        total = static_cast<u32>(readU16(readPtr(entry + 0x18u) + 0x18u));
        flags = readU32(self + 0x1394u);
        writeU32(self + 0x10b8u, total);
    }

    struct FlagSlot {
        u32 bitShift;
        u32 minCount;
        u32 byteOffset;
    };
    static constexpr std::array<FlagSlot, 4> kSlots{{
        {6u, 1u, 0x1cu},
        {5u, 2u, 0x38u},
        {7u, 3u, 0x54u},
        {8u, 4u, 0x70u},
    }};
    for (const FlagSlot& slot : kSlots) {
        if (((flags >> slot.bitShift) & 1u) != 0u) {
            const u8* const entry = readPtr(entryPtr);
            const u8* sub = readPtr(entry + 0x18u);
            if (readU32(entry + 0x14u) > slot.minCount) {
                sub += slot.byteOffset;
            }
            flags = readU32(self + 0x1394u);
            total += static_cast<u32>(readU16(sub + 0x18u));
            writeU32(self + 0x10b8u, total);
        }
    }

    writeU32(self + 0x1394u, flags & 0xfffffffdu);
}

BOTW_EXPORT(0x03a6c1d8, &sead::lookupAnimEntry03a6c1d8);
BOTW_EXPORT(0x039d9a70, &sead::initRenderStateObj039d9a70);
BOTW_EXPORT(0x03a0501c, &sead::initShaderParamEntry03a0501c);
BOTW_EXPORT(0x039b2324, &sead::setupRenderTargetBinding039b2324);
BOTW_EXPORT(0x039d74c8, &sead::updateRenderBinding039d74c8);
BOTW_EXPORT(0x03a10b0c, &sead::initResourceLoader03a10b0c);
BOTW_EXPORT(0x039c9964, &sead::initShaderPassNodeA039c9964);
BOTW_EXPORT(0x039c9aa0, &sead::initShaderPassNodeB039c9aa0);
BOTW_EXPORT(0x039c9bdc, &sead::initShaderPassNodeC039c9bdc);
BOTW_EXPORT(0x039c9d18, &sead::initShaderPassNodeD039c9d18);
BOTW_EXPORT(0x039c9e54, &sead::initShaderPassNodeE039c9e54);
BOTW_EXPORT(0x039c9f90, &sead::initShaderPassNodeF039c9f90);
BOTW_EXPORT(0x039ca0cc, &sead::initShaderPassNodeG039ca0cc);
BOTW_EXPORT(0x039ca208, &sead::initShaderPassNodeH039ca208);
BOTW_EXPORT(0x039ca344, &sead::initShaderPassNodeI039ca344);
BOTW_EXPORT(0x039ca480, &sead::initShaderPassNodeJ039ca480);
BOTW_EXPORT(0x039ca5bc, &sead::initShaderPassNodeK039ca5bc);
BOTW_EXPORT(0x039ca6f8, &sead::initShaderPassNodeL039ca6f8);
BOTW_EXPORT(0x039ca834, &sead::initShaderPassNodeM039ca834);
BOTW_EXPORT(0x039ca970, &sead::initShaderPassNodeN039ca970);
BOTW_EXPORT(0x039caaac, &sead::initShaderPassNodeO039caaac);
BOTW_EXPORT(0x039cabe8, &sead::initShaderPassNodeP039cabe8);
BOTW_EXPORT(0x039cad24, &sead::initShaderPassNodeQ039cad24);
BOTW_EXPORT(0x039cae60, &sead::initShaderPassNodeR039cae60);
BOTW_EXPORT(0x039caf9c, &sead::initShaderPassNodeS039caf9c);
BOTW_EXPORT(0x03aa46b0, &sead::updatePassSizeFlags03aa46b0);

} // namespace sead
