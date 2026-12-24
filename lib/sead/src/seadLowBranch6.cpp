#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsCreateThreadAddr = 0x04005008u;
[[maybe_unused]] constexpr u32 kCafeOsInitEventAddr = 0x040050e8u;
[[maybe_unused]] constexpr u32 kCafeOsResumeThreadAddr = 0x04005170u;
[[maybe_unused]] constexpr u32 kCafeOsSetThreadNameAddr = 0x040051a8u;
[[maybe_unused]] constexpr u32 kCafeOsWaitEventAddr = 0x04005200u;
[[maybe_unused]] constexpr u32 kCafeOsMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kCafeOsMemFreeToAllocatorAddr = 0x04004f98u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s8 readGuestS8(u32 addr) { return static_cast<s8>(readGuestU8(addr)); }

[[maybe_unused]] inline s16 readGuestS16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*botw::guest_to_host<botw::be<s16>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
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

template <typename... Args> [[maybe_unused]] inline void tailCallVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline void updateSLinkParam(u8* self, u32 ctx, u32 key, u32 propId,
                                              u32 fallbackFn, u32 directFn, u32 valueOff,
                                              u16 flagMask) {
    const s32 hasDirect = callS32(0x03b99200u, ctx, key, propId);
    s32 isActive = 0;
    if (hasDirect == 0) {
        const f32 val = callF32(fallbackFn, ctx, readU32(self + 0x10u), readU32(self + 0x0cu));
        writeF32(self + valueOff, val);
        isActive = callS32(0x03b99054u, ctx, 2u, readU32(self + 0x10u), propId);
    } else {
        const f32 val = callF32(directFn, ctx, key);
        writeF32(self + valueOff, val);
        isActive = callS32(0x03b99308u, ctx, 2u, readU32(self + 0x1cu), propId);
    }
    u16 flags = readU16(self + 0x3cu);
    if (isActive == 0) {
        flags = static_cast<u16>(flags & static_cast<u16>(~flagMask));
    } else {
        flags = static_cast<u16>(flags | flagMask);
    }
    writeU16(self + 0x3cu, flags);
}

[[maybe_unused]] inline u8* llrbRotateLeft(u8* node) {
    u8* const right = readPtr(node + 0x14u);
    writePtr(node + 0x14u, readPtr(right + 0x10u));
    writePtr(right + 0x10u, node);
    writeU8(right + 0x1du, readU8(node + 0x1du));
    writeU8(node + 0x1du, 1u);
    return right;
}

[[maybe_unused]] inline u8* llrbRotateRight(u8* node) {
    u8* const left = readPtr(node + 0x10u);
    writePtr(node + 0x10u, readPtr(left + 0x14u));
    writePtr(left + 0x14u, node);
    writeU8(left + 0x1du, readU8(node + 0x1du));
    writeU8(node + 0x1du, 1u);
    return left;
}

[[maybe_unused]] inline void llrbFlipColors(u8* node) {
    writeU8(node + 0x1du, readU8(node + 0x1du) == 0u ? 1u : 0u);
    u8* const left = readPtr(node + 0x10u);
    writeU8(left + 0x1du, readU8(left + 0x1du) == 0u ? 1u : 0u);
    u8* const right = readPtr(node + 0x14u);
    writeU8(right + 0x1du, readU8(right + 0x1du) == 0u ? 1u : 0u);
}

[[maybe_unused]] inline u32 ppcShiftMaskBit(u32 shift) {
    const u32 masked = shift & 0x3fu;
    return (masked < 32u) ? (1u << masked) : 0u;
}

[[maybe_unused]] inline u8* resolveRelSection(u8* header, u32 fieldOff) {
    const u32 rel = readU32(header + fieldOff);
    if (rel == 0u) {
        return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    return guestPtr(toGuestAddr(header) + fieldOff + rel);
#else
    return header + fieldOff + rel;
#endif
}

[[maybe_unused]] inline void unrelocateFieldOffset(u8* section, u32 fieldOff) {
    const u32 ptrVal = readU32(section + fieldOff);
    const u32 relVal = (ptrVal != 0u) ? (ptrVal - (toGuestAddr(section) + fieldOff)) : 0u;
    writeU32(section + fieldOff, relVal);
}

} // namespace

namespace sead {

void initSceneRenderComponents039d9b70(u8* self, u8* namePtr, u8* heapPtr, u32 param4) {
    u8* cfg = readPtr(self + 0x04u);

    if (readU8(cfg + 0x920u) != 0u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x6acu, heapPtr, 4u);
        u8* const obj = (mem != nullptr) ? callPtr(0x03a9e718u, mem) : nullptr;
        writePtr(self + 0x214u, obj);
        callVoid(0x03a9e82cu, obj, readU32(namePtr), heapPtr);
        u8* target = readPtr(self + 0x214u);
        if (target != nullptr) {
            target += 0x4acu;
        }
        callVoid(0x03a1bbd4u, target, 0x14u, param4);
        cfg = readPtr(self + 0x04u);
    }

    if (readU8(cfg + 0x900u) != 0u) {
        u8* const mem = callPtr(0x0308e5a0u, 0xe20u, heapPtr, 4u);
        u8* const obj = (mem != nullptr) ? callPtr(0x03aa7804u, mem) : nullptr;
        writePtr(self + 0x21cu, obj);
        callVoid(0x03aa843cu, obj, readU32(namePtr), heapPtr);
        const u32 subAddr = readU32(self + 0x21cu) + 0x20u;
        callVoid(0x03aa73d4u, guestPtr(subAddr), readGuestF32(0x10352f40u));
        const u32 subAddr2 = readU32(self + 0x21cu) + 0x20u;
        callVoid(0x03aa73c8u, guestPtr(subAddr2), readGuestF32(0x10352f44u),
                 readGuestF32(0x10352f48u));
        u8* target = readPtr(self + 0x21cu);
        if (target != nullptr) {
            target += 0x4dcu;
        }
        callVoid(0x03a1bbd4u, target, 0x25u, param4);
        cfg = readPtr(self + 0x04u);
    }

    if (readU8(cfg + 0x980u) != 0u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x1398u, heapPtr, 4u);
        u8* const obj = (mem != nullptr) ? callPtr(0x03aa3898u, mem) : nullptr;
        writePtr(self + 0x224u, obj);
        callVoid(0x03aa4378u, obj, readU32(namePtr), heapPtr, 1u);
        writeU8(readPtr(self + 0x224u) + 0x1b8u, 0u);
        callVoid(0x03a1bbd4u, readPtr(self + 0x224u), 9u, param4);
        cfg = readPtr(self + 0x04u);
    }

    if (readU8(cfg + 0x970u) != 0u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x208u, heapPtr, 4u);
        u8* const obj = (mem != nullptr) ? callPtr(0x03abb488u, mem) : nullptr;
        writePtr(self + 0x230u, obj);
        callVoid(0x03abb644u, obj, readU32(namePtr), heapPtr);
        callVoid(0x03a1bbd4u, readPtr(self + 0x230u), 4u, param4);
        cfg = readPtr(self + 0x04u);
    }

    if (readU8(cfg + 0x960u) != 0u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x6bcu, heapPtr, 4u);
        u8* const obj = (mem != nullptr) ? callPtr(0x03a9ba5cu, mem) : nullptr;
        writePtr(self + 0x220u, obj);
        callVoid(0x03a9c330u, obj, readU32(namePtr), heapPtr);
        callVoid(0x03a1bbd4u, readPtr(self + 0x220u), 4u, param4);
        cfg = readPtr(self + 0x04u);
    }

    if (readU8(cfg + 0x690u) != 0u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x66cu, heapPtr, 4u);
        u8* const obj = (mem != nullptr) ? callPtr(0x03ab7d38u, mem) : nullptr;
        writePtr(self + 0x228u, obj);
        callVoid(0x03ab7eb4u, obj, readU32(namePtr), 100u, heapPtr);
        u8* target = readPtr(self + 0x228u);
        if (target != nullptr) {
            target += 0x290u;
        }
        callVoid(0x03a1bbd4u, target, 0x26u, param4);
        cfg = readPtr(self + 0x04u);
    }

    if (readU8(cfg + 0x6a0u) != 0u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x5e8u, heapPtr, 4u);
        u8* const obj = (mem != nullptr) ? callPtr(0x03ab4dfcu, mem) : nullptr;
        writePtr(self + 0x22cu, obj);
        callVoid(0x03ab4f4cu, obj, readU32(namePtr), heapPtr);
        u8* target = readPtr(self + 0x22cu);
        if (target != nullptr) {
            target += 0x2b0u;
        }
        callVoid(0x03a1bbd4u, target, 0x26u, param4);
    }

    callVoid(0x03a1bbd4u, self, 0x17u, param4);
}

void shutdownAudioRenderer03be60c4(u8* self) {
    if (readU8(self + 0x04u) == 0u) {
        return;
    }

    if (callS32(0x03c19088u, self + 0x88cu) != 0) {
        callVoid(0x03c18d04u, self + 0x88cu);
    }
    if (readU32(self + 0xa44u) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0xa44u));
        writeU32(self + 0xa44u, 0u);
    }
    if (readU32(self + 0xa4cu) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0xa4cu));
        writeU32(self + 0xa4cu, 0u);
    }
    if (callS32(0x03c2a428u, self + 0x48u) != 0) {
        callVoid(0x03c15344u, self + 0x3cu);
    }
    if (readU32(self + 0xa34u) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0xa34u));
        writeU32(self + 0xa34u, 0u);
    }
    if (callS32(0x03c124c0u, self + 0x25cu) != 0) {
        callVoid(0x03c15abcu, self + 0x25cu);
    }
    if (readU32(self + 0xa24u) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0xa24u));
        writeU32(self + 0xa24u, 0u);
    }
    if (readU32(self + 0xa2cu) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0xa2cu));
        writeU32(self + 0xa2cu, 0u);
    }
    if (readU32(self + 0xa0cu) != 0u) {
        callVoid(0x03c29148u, self + 0x9d8u);
    }
    if (readU32(self + 0xa54u) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0xa54u));
        writeU32(self + 0xa54u, 0u);
    }

    if (readU32(self + 0x38u) == 0u) {
        callVoid(0x03be600cu, self);
    } else {
        callVoid(kCafeOsInitEventAddr, guestPtr(0x10598344u));

        botw::GuestLocal<std::array<u8, 4>> coreAttrArg{};
        writeU32(coreAttrArg.ptr()->data(), readU32(self + 0x38u));
        u8* const attrPtr = callPtr(0x03be6030u, coreAttrArg.ptr()->data());
        const u32 threadAttr = static_cast<u32>(readU16(attrPtr)) | 8u;
        u8* const stackTop = guestPtr(readU32(self + 0xaa0u) + 0x1000u);
        callVoid(kCafeOsCreateThreadAddr, readPtr(self + 0xa9cu), 0x03be606cu, 0u, self, stackTop,
                 0x1000u, 0x10u, threadAttr);

        callVoid(readGuestU32(readGuestU32(0x1059833cu) + 0x1cu), guestPtr(0x10598338u));
        callVoid(kCafeOsSetThreadNameAddr, readPtr(self + 0xa9cu),
                 guestPtr(readGuestU32(0x10598338u)));
        callVoid(kCafeOsResumeThreadAddr, readPtr(self + 0xa9cu));

        botw::GuestLocal<std::array<u8, 4>> coreWaitArg{};
        writeU32(coreWaitArg.ptr()->data(), readU32(self + 0x38u));
        u8* const waitPtr = callPtr(0x03be6030u, coreWaitArg.ptr()->data());
        callVoid(kCafeOsWaitEventAddr, guestPtr(0x10598344u), readU32(waitPtr + 4u));
    }

    if (readU32(self + 0xa1cu) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0xa1cu));
        writeU32(self + 0xa1cu, 0u);
    }
    if (readU32(self + 0xa9cu) != 0u) {
        callVoid(0x0308e6d0u, readPtr(self + 0xa9cu));
        writeU32(self + 0xa9cu, 0u);
    }
    if (readU32(self + 0xaa0u) != 0u) {
        callVoid(0x0308e6d4u, readPtr(self + 0xaa0u));
        writeU32(self + 0xaa0u, 0u);
    }
    writeU8(self + 0x04u, 0u);
}

void setupShapeSubMesh039b1200(u8* self, u8* drawCtx, u8* subMesh, u8* overrideCfg) {
    u8* list = readPtr(self + 0x1f0u);
    u32 idx = readU8(subMesh);
    u8* entry = readPtr(list + 0x08u);
    if (idx < readU32(list + 0x04u)) {
        entry += idx * 0x3444u;
    }
    if (((readU32(entry) >> 4u) & 1u) != 0u) {
        return;
    }

    u8* shapeInfo = readPtr(subMesh + 0x208u);
    const bool hasBaseFlag = (readU8(shapeInfo + 0x5bu) & 3u) != 0u;
    bool hasOverride = false;
    if (overrideCfg != nullptr) {
        if (callS32(0x039bd9f4u, overrideCfg) != 0) {
            hasOverride = true;
        }
        list = readPtr(self + 0x1f0u);
        idx = readU8(subMesh);
        shapeInfo = readPtr(subMesh + 0x208u);
    }

    u8* const paramPtr = hasOverride ? (overrideCfg + 0x18u) : (shapeInfo + 0x64u);
    const u16 flags16 = readU16(shapeInfo + 0x998u);
    u32 mode = (readU32(subMesh + 0x1b0u) != 0u) ? 1u : 0u;
    if (((flags16 >> 2u) & 1u) != 0u && !hasOverride) {
        mode |= 2u;
    }
    if (hasBaseFlag || hasOverride) {
        mode |= 4u;
    }

    const s32 res = callS32(0x039b0f70u, self, subMesh, idx, mode, paramPtr, list);
    if (res != 0 && ((readU8(subMesh + 0x204u) >> 2u) & 1u) != 0u) {
        (void)readU8(shapeInfo + 0xbcdu);
    }
    callVoid(0x03a068f0u, list, drawCtx);

    list = readPtr(self + 0x1f0u);
    idx = readU8(subMesh);
    u8* slotEntry1 = readPtr(list + 0x08u);
    if (idx < readU32(list + 0x04u)) {
        slotEntry1 += idx * 0x3444u;
    }
    writePtr(subMesh + 0x54u, slotEntry1 + 0x99cu);

    list = readPtr(self + 0x1f0u);
    idx = readU8(subMesh);
    u8* slotEntry2 = readPtr(list + 0x08u);
    if (idx < readU32(list + 0x04u)) {
        slotEntry2 += idx * 0x3444u;
    }
    writePtr(subMesh + 0x58u, slotEntry2 + 0xb18u);

    list = readPtr(self + 0x1f0u);
    idx = readU8(subMesh);
    const u32 count = readU32(list + 0x04u);
    u8* const basePtr = readPtr(list + 0x08u);
    u8* const entryA = (idx < count) ? (basePtr + idx * 0x3444u) : basePtr;
    u8* const entryB = (idx < count) ? (basePtr + idx * 0x3444u) : basePtr;
    callVoid(0x03a0a80cu, readPtr(subMesh + 0x1a8u), entryA + 0x3e0u, entryB + 0xf98u);
}

void mapMediaErrorCode03c709fc(u8* wrapper) {
    u8* const obj = readPtr(wrapper);
    const u32 code = readU32(obj + 0x14u);
    s32 mapped = -19;

    if (code < 0x18u) {
        if (code == 4u) {
            mapped = -3;
        } else if (code >= 6u && code <= 0x0cu) {
            mapped = static_cast<s32>(readGuestS8(0x103e16fau + code));
        } else if (code == 0x0eu) {
            mapped = -3;
        } else if (code >= 0x10u && code <= 0x14u) {
            mapped = static_cast<s32>(readGuestS8(0x103e16f8u + code));
        }
    } else if (code < 0x29u) {
        if (code <= 0x21u) {
            mapped = static_cast<s32>(readGuestS8(0x103e16f8u + code));
        } else if (code == 0x24u) {
            mapped = -3;
        } else if (code == 0x27u) {
            mapped = -2;
        }
    } else {
        if (code < 0x38u) {
            mapped = static_cast<s32>(readGuestS8(0x103e16f3u + code));
        } else if (code == 0x38u) {
            mapped = (readU32(obj + 0x18u) == 0x84u) ? -7 : -6;
        } else if (code >= 0x3cu && code <= 0x46u) {
            mapped = static_cast<s32>(readGuestS8(0x103e16f0u + code));
        } else if (code == 0x48u) {
            mapped = -2;
        }
    }

    writeS32(obj + 0x228u, mapped);
    const u32 storedErr = readU32(obj + 0x228u);
    tailCallVoid(0x0420ebb4u, obj + 0x88u, storedErr);
}

u8* constructShaderAssigner03ace508(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1036b788u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x0cu, 0u);

    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x10u, 0u);

    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x20u, 0u);

    u8* const listHead = self + 0x24u;
    writePtr(listHead + 0x04u, listHead);
    writeU32(listHead + 0x08u, 0u);
    writePtr(listHead + 0x00u, listHead);
    writeS32(listHead + 0x0cu, -1);

    writeS32(self + 0x34u, -1);
    writeU16(self + 0x38u, 1u);
    writeU32(self + 0x30u, 0x3cu);
    return self;
}

u32 dispatchAudioParamQuery03c19950(u8* self, u32 queryKey) {
    u8* const inner = readPtr(self);
    if (inner == nullptr) {
        return 0u;
    }

    const u32 tag = queryKey >> 24u;
    s32 itemId = -1;
    if (tag == 1u) {
        botw::GuestLocal<std::array<u8, 0x18>> info{};
        callVoid(0x03c131e0u, inner, queryKey, info.ptr()->data());
        itemId = readS32(info.ptr()->data());
    } else if (tag == 3u) {
        botw::GuestLocal<std::array<u8, 8>> info{};
        writeS32(info.ptr()->data(), -1);
        callVoid(0x03c13558u, inner, queryKey, info.ptr()->data());
        itemId = readS32(info.ptr()->data());
    } else if (tag == 5u) {
        botw::GuestLocal<std::array<u8, 12>> info{};
        writeS32(info.ptr()->data(), -1);
        writeU8(info.ptr()->data() + 0x08u, 0u);
        callVoid(0x03c13f60u, inner, queryKey, info.ptr()->data());
        itemId = readS32(info.ptr()->data());
    } else if (tag == 6u) {
        botw::GuestLocal<std::array<u8, 8>> info{};
        writeS32(info.ptr()->data(), -1);
        writeU32(info.ptr()->data() + 0x04u, 0u);
        callVoid(0x03c142c0u, inner, queryKey, info.ptr()->data());
        itemId = readS32(info.ptr()->data());
    } else {
        return 0u;
    }

    if (itemId == -1) {
        return 0u;
    }
    const u32 fnAddr = readU32(readPtr(self + 0x208u) + 0x24u);
    return callU32(fnAddr, self, static_cast<u32>(itemId));
}

} // namespace sead

BOTW_EXPORT(0x039d9b70, &sead::initSceneRenderComponents039d9b70);
BOTW_EXPORT(0x03be60c4, &sead::shutdownAudioRenderer03be60c4);
BOTW_EXPORT(0x039b1200, &sead::setupShapeSubMesh039b1200);
BOTW_EXPORT(0x03c709fc, &sead::mapMediaErrorCode03c709fc);
BOTW_EXPORT(0x03ace508, &sead::constructShaderAssigner03ace508);
BOTW_EXPORT(0x03c19950, &sead::dispatchAudioParamQuery03c19950);
