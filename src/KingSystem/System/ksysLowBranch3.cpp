#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kFixedSafeStringBaseVtblAddr = 0x10263950u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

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

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kFixedSafeStringBaseVtblAddr);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
}

[[maybe_unused]] inline s32 ppcFctiwz(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline s32 floorRatioToS32(f32 val, f32 zero) {
    s32 truncVal = ppcFctiwz(val);
    if (static_cast<f32>(truncVal) != val && val < zero) {
        truncVal -= 1;
    }
    return truncVal;
}

[[maybe_unused]] inline u32 allocParameterImpl(u8* self, u32 index, const u8* name, u8* heap,
                                               const u8* initVal, u32 allocSize, u32 vtblAddr,
                                               u32 typeStrAddr, u32 valueCount, bool isByteValue) {
    u8* slots = readPtr(self + 0x30u);
    u8* slotPtr = (index < readU32(self + 0x2cu)) ? (slots + index * 4u) : slots;
    u8* param = callPtr(0x0308e5a0u, allocSize, heap, 4u);
    if (param != nullptr) {
        callVoid(0x03acfe58u, param);
        writeU32(param + 0x08u, vtblAddr);
    }
    writePtr(slotPtr, param);

    slots = readPtr(self + 0x30u);
    const u32 count = readU32(self + 0x2cu);
    u8* target = readPtr((index < count) ? (slots + index * 4u) : slots);
    if (target == nullptr) {
        return 0u;
    }

    target = readPtr((index < count) ? (slots + index * 4u) : slots);

    botw::GuestLocal<std::array<GuestSafeString, 3>> strs{};
    const u32 nameAddr = toGuestAddr(name);
    (*strs)[0].cstr = nameAddr;
    (*strs)[0].vtbl = kSafeStringVtblAddr;
    (*strs)[1].cstr = nameAddr;
    (*strs)[1].vtbl = kSafeStringVtblAddr;
    (*strs)[2].cstr = typeStrAddr;
    (*strs)[2].vtbl = kSafeStringVtblAddr;

    callVoid(0x03acfdfcu, target, &(*strs)[0], &(*strs)[1], &(*strs)[2], self + 0x34u);

    if (isByteValue) {
        writeU8(target + 0x0cu, readU8(initVal));
    } else {
        for (u32 i = 0u; i < valueCount; ++i) {
            writeU32(target + 0x0cu + i * 4u, readU32(initVal + i * 4u));
        }
    }
    return 1u;
}

[[maybe_unused]] inline u32 tryLookupParamEntry(u8* self, u8* outVal, const u8* key,
                                                u32 missingLogAddr, u32 typeTagAddr,
                                                u32 typeErrLogAddr) {
    botw::GuestLocal<std::array<u8, 8>> iter{};
    callVoid(0x0396bd98u, iter.ptr()->data());
    if (callS32(0x0396c2bcu, readPtr(self + 0x10u), iter.ptr()->data(), key) == 0) {
        botw::GuestLocal<std::array<u8, 8>> res{};
        callVoid(0x035d642cu, readGuestPtr(0x1047c184u) + 0x28u, res.ptr()->data(),
                 guestPtr(missingLogAddr), key);
        u8* entry = readPtr(res.ptr()->data());
        if (entry != nullptr && readU8(res.ptr()->data() + 4u) != 0u) {
            writeU8(entry + 0x2cu, 1u);
        }
        return 0u;
    }

    if (callS32(0x0396c384u, iter.ptr()->data(), outVal, guestPtr(typeTagAddr)) != 0) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 8>> res{};
    callVoid(0x035d642cu, readGuestPtr(0x1047c184u) + 0x28u, res.ptr()->data(),
             guestPtr(typeErrLogAddr), key);
    u8* entry = readPtr(res.ptr()->data());
    if (entry != nullptr && readU8(res.ptr()->data() + 4u) != 0u) {
        writeU8(entry + 0x2cu, 1u);
    }
    return 0u;
}

} // namespace

namespace ksys {

void worldPosToGridCoords_0397ddbc(u8* grid, u8* outX, u8* outY, u8* outZ, const u8* pos) {
    const f32 zero = readGuestF32(0x10349168u);
    const f32 gx = (readF32(pos + 0x00u) - readF32(grid + 0x28u)) / readF32(grid + 0x58u);
    writeS32(outX, floorRatioToS32(gx, zero));

    const f32 gy = (readF32(pos + 0x04u) - readF32(grid + 0x2cu)) / readF32(grid + 0x5cu);
    writeS32(outY, floorRatioToS32(gy, zero));

    const f32 gz = (readF32(pos + 0x08u) - readF32(grid + 0x30u)) / readF32(grid + 0x60u);
    writeS32(outZ, floorRatioToS32(gz, zero));
}

u32 tryReadParamString_035d5e7c(u8* self, u8* outStr, const u8* key) {
    writeU32(outStr, 0x102ed284u);
    return tryLookupParamEntry(self, outStr, key, 0x102ed2bcu, 0x102ed28cu, 0x102ed294u);
}

u32 releaseResourceSlot_0378c600(u8* self, u32 unusedParam, u32 expectedState) {
    (void)unusedParam;
    u8* lock = self + 0x220u;
    botw::GuestLocal<std::array<u8, 8>> handleBuf{};
    writeU8(handleBuf.ptr()->data() + 0x00u, 0u);
    writeU32(handleBuf.ptr()->data() + 0x04u, 0u);

    callVoid(0x030bb668u, lock);
    const u32 curState = readU32(self + 0x04u);
    if (curState == expectedState) {
        if (readPtr(self + 0x08u) != nullptr) {
            callVoid(0x031f9dc0u, handleBuf.ptr()->data(), readPtr(self + 0x08u));
        }
        if (readU32(self + 0x00u) == 1u || readU32(self + 0x08u) != 0u) {
            callVoid(0x0378c590u, self, expectedState);
            callVoid(0x030bb69cu, lock);
        } else {
            writeU32(self + 0x00u, 0u);
            writeU32(self + 0x04u, 0u);
            callVoid(0x030bb69cu, lock);
        }
    } else {
        botw::GuestLocal<std::array<u8, 0x10cu>> strBuf{};
        initFixedSafeString(strBuf.ptr()->data(), 0x100u, 0x10319a68u);
        callVoid(0x030b0e10u, strBuf.ptr()->data(), guestPtr(0x10319aa0u), self, curState,
                 expectedState);
        callVoid(0x030bb69cu, lock);
    }

    u8* obj = readPtr(handleBuf.ptr()->data() + 0x04u);
    if (obj != nullptr) {
        callVoid(0x0378a374u, obj, 2u);
    }
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return 1u;
}

void updateBoneTransform_0389e388(u8* self, u8* entry, const u8* boneName, s32 useAltY) {
    botw::GuestLocal<std::array<u8, 12>> pos{};
    writeU32(pos.ptr()->data() + 0x00u, readU32(entry + 0x0cu));
    writeU32(pos.ptr()->data() + 0x04u, readU32(entry + 0x1cu));
    writeU32(pos.ptr()->data() + 0x08u, readU32(entry + 0x2cu));

    if (callS32(0x0389cadcu, self, pos.ptr()->data()) == 0) {
        if (readPtr(entry + 0x94u) != nullptr) {
            callVoid(0x0389d92cu, self, readPtr(self + 0x18u), pos.ptr()->data(), entry, 0u, 0u,
                     0u);
        }
        const u64 lookup = callU64(0x031abb78u, readPtr(self + 0x18u), boneName);
        u8* bone = guestPtr(static_cast<u32>(lookup >> 32));
        const u32 boneId = static_cast<u32>(lookup & 0xffffffffu);

        if (useAltY != 0) {
            u8* sub = readPtr(entry + 0x94u);
            if (sub != nullptr && readU8(sub + 0x437u) != 0u) {
                writeU32(pos.ptr()->data() + 0x04u, readU32(sub + 0x474u));
            }
        }

        if (bone != nullptr && readU32(bone + 0x0cu) == boneId) {
            writeU32(bone + 0x64u, readU32(pos.ptr()->data() + 0x00u));
            writeU32(bone + 0x68u, readU32(pos.ptr()->data() + 0x04u));
            writeU32(bone + 0x6cu, readU32(pos.ptr()->data() + 0x08u));
            writeU32(bone + 0x70u, readU32(entry + 0x3cu));
            writeU32(bone + 0x74u, readU32(entry + 0x40u));
            writeU32(bone + 0x138u, readU32(bone + 0x138u) | 4u);
            writeU32(bone + 0x78u, readU32(entry + 0x44u));
        }
    }
}

u8* ctorSoundSourceA_034b21dc(u8* self, const u8* desc) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x6cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102cbc8cu);
    callVoid(0x030bb49cu, self + 0x04u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x48u, 0u);

    botw::GuestLocal<std::array<u8, 12>> vecArgs{};
    writeU32(vecArgs.ptr()->data() + 0x00u, readU32(desc + 0x04u));
    writeU32(vecArgs.ptr()->data() + 0x04u, readU32(desc + 0x0cu));
    writeU32(vecArgs.ptr()->data() + 0x08u, readU32(desc + 0x10u));
    callVoid(0x0333ba8cu, self + 0x4cu, vecArgs.ptr()->data() + 0x00u, readU32(desc + 0x08u),
             vecArgs.ptr()->data() + 0x04u, vecArgs.ptr()->data() + 0x08u, 0u);

    writeU32(self + 0x58u, readGuestU32(0x102cbc60u));
    writeU32(self + 0x5cu, readGuestU32(0x102cbc64u));
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x64u, 0u);
    writeU16(self + 0x68u, readU16(desc + 0x00u));

    if (readU8(desc + 0x14u) != 0u) {
        writeU32(self + 0x4cu, readU32(self + 0x4cu) | 0x800000u);
    }
    callVoid(0x034b21a0u, self, self + 0x4cu);
    return self;
}

u8* ctorModelRenderer_03537aa8(u8* self, const u8* desc) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x180u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x08u, readU32(desc + 0x00u));
    writeU32(self + 0x00u, 0x102da7c0u);

    botw::GuestLocal<be<u32>> initArg(readU32(desc + 0x04u));
    callVoid(0x03548524u, self + 0x0cu, initArg.ptr());

    writeU32(self + 0x00u, 0x102da838u);
    writeU32(self + 0x0cu, 0x102da8b0u);

    writeU32(self + 0x144u, 0u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x140u, 0u);
    writeU32(self + 0x0cu, 0x102da9e8u);
    writeU8(self + 0x13cu, 0u);

    const f32 initVal = readGuestF32(0x102da940u);
    writeU32(self + 0x00u, 0x102da960u);
    writeF32(self + 0x148u, initVal);
    writeF32(self + 0x150u, initVal);
    writeF32(self + 0x14cu, initVal);
    writeU32(self + 0x154u, 0u);
    writeU32(self + 0x138u, 0u);

    botw::GuestLocal<be<u32>> zeroArg(0u);
    callVoid(0x03bb5df0u, self + 0x158u, zeroArg.ptr(), initVal, readGuestF32(0x102da93cu));
    writeU8(self + 0x17cu, 0u);
    writeU32(self + 0x170u, 1u);
    callVoid(0x03537a28u, self, desc);
    return self;
}

u8* ctorModelChannel_03528f20(u8* self, const u8* desc) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x140u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102d7da8u);
    botw::GuestLocal<be<u32>> initArg(readU32(desc + 0x04u));
    callVoid(0x03548524u, self + 0x04u, initArg.ptr());

    writeU8(self + 0x12cu, 0u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x04u, 0x102d7e20u);
    writeU8(self + 0x12du, 1u);
    writeU32(self + 0x00u, 0x102d7dd8u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x130u, 0u);
    writeU32(self + 0x13cu, 3u);
    writeU32(self + 0x04u, 0x102d7ef0u);
    writeU32(self + 0x00u, 0x102d7ea8u);
    writeU32(self + 0x00u, 0x102d7f98u);
    writeU32(self + 0x04u, 0x102d7ff0u);

    botw::GuestLocal<GuestSafeString> keyStr{};
    keyStr->cstr = 0x102d7f78u;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03548710u, self + 0x04u, readU32(desc + 0x08u), keyStr.ptr(), 0u);
    return self;
}

u32 querySurfaceBounds_0330cb1c(u8* self, u8* outMinY, u8* outMaxY, u8* outCenter) {
    if (callS32(0x0344eef0u, self, outMinY, outMaxY, 0u, 0u, outCenter, 0u) == 0) {
        botw::GuestLocal<std::array<u8, 28>> bounds{};
        if (callS32(0x0344edc0u, self, bounds.ptr()->data() + 0x00u, bounds.ptr()->data() + 0x04u,
                    bounds.ptr()->data() + 0x10u, 0u) == 0) {
            return 0u;
        }

        const f32 base = readF32(bounds.ptr()->data() + 0x00u);
        if (outMinY != nullptr) {
            writeF32(outMinY, base);
        }
        if (outMaxY != nullptr) {
            const f32 a = readF32(bounds.ptr()->data() + 0x14u);
            const f32 b = readF32(bounds.ptr()->data() + 0x08u);
            const f32 sel = (a - b >= 0.0f) ? a : b;
            writeF32(outMaxY, sel + base);
        }
        if (outCenter != nullptr) {
            const f32 half = readGuestF32(0x102adec4u);
            const f32 cx =
                (readF32(bounds.ptr()->data() + 0x04u) + readF32(bounds.ptr()->data() + 0x10u)) *
                half;
            writeF32(outCenter + 0x04u, readGuestF32(0x102ade64u));
            writeF32(outCenter + 0x00u, cx);
            writeF32(outCenter + 0x08u, (readF32(bounds.ptr()->data() + 0x0cu) +
                                         readF32(bounds.ptr()->data() + 0x18u)) *
                                            half);
        }
    }
    return 1u;
}

void syncPhysicsTransform_03474d24(u8* self) {
    callVoid(0x03edddc4u, self);
    if (readPtr(self + 0x90u) != nullptr && callS32(0x03f6ef5cu, self) != 0) {
        u8* body = readPtr(self + 0x90u);
        const bool hasLock = (body != nullptr) && (readU32(body + 0x08u) != 0u);
        if (hasLock) {
            callVoid(0x037fed84u, readGuestPtr(0x1047c3d8u), 0u, 0u, 0u, 0u);
        }

        botw::GuestLocal<std::array<u8, 16>> vecA{};
        botw::GuestLocal<std::array<u8, 16>> vecB{};
        botw::GuestLocal<std::array<u8, 16>> vecC{};
        callVoid(0x03f6eedcu, self, vecA.ptr()->data(), vecB.ptr()->data());
        callVoid(0x03f6ef44u, self, vecC.ptr()->data());

        if (hasLock) {
            callVoid(0x037fef40u, readGuestPtr(0x1047c3d8u), 0u, 0u, 0u, 0u);
        }

        callVoid(0x03f965b8u, vecA.ptr()->data(), readGuestF32(0x102c9340u));
        callVoid(0x03edc134u, self, vecA.ptr()->data(), vecB.ptr()->data(), vecC.ptr()->data());
    }
}

void beginFadeOrPlay_03548d9c(u8* self, s32 skipFlag, u8* trackArg) {
    if (skipFlag != 0) {
        return;
    }

    u8* mgr = callPtr(0x03519544u);
    u8* sub = readPtr(mgr + 0x04u);
    u8* entry = nullptr;
    if (sub == nullptr) {
        entry = readPtr(self + 0xe4u);
    } else {
        entry = callPtr(0x0354b8c0u, sub, self + 0xb0u, trackArg);
        writePtr(self + 0xe4u, entry);
    }

    if (entry == nullptr) {
        writeU32(self + 0xe0u, 0u);
        return;
    }

    if (readU32(entry + 0xc4u) == 0u) {
        const f32 baseFade = readGuestF32(0x102dfd6cu);
        const f32 entryFade = readF32(entry + 0x110u);
        if (baseFade < entryFade) {
            callVoid(0x03bb60c8u, self + 0xecu, baseFade, entryFade);
            writeU32(self + 0xe0u, 4u);
            return;
        }
        callVoid(0x0354ef2cu, self, baseFade);
        callVoid(0x03548c60u, self);
        return;
    }

    if (readU8(entry + 0x120u) != 0u) {
        callVoid(0x0354ef2cu, self, readF32(entry + 0x110u));
    }
    callVoid(0x03548c60u, self);
}

u32 tryReadParamU32_035d61f8(u8* self, u8* outVal, const u8* key) {
    return tryLookupParamEntry(self, outVal, key, 0x102ed3fcu, 0x102ed428u, 0x102ed3bcu);
}

u8* ctorCameraTarget_03802eec(u8* self, u32 fieldA, u32 fieldB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x60u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, fieldA);
    writeU32(self + 0x00u, 0x103212fcu);
    writeU32(self + 0x08u, fieldB);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x24u, readGuestU32(0x10549de8u));

    const u32 defaultFloat = readGuestU32(0x10321244u);
    writeU32(self + 0x28u, readGuestU32(0x10549decu));
    const u32 zVec = readGuestU32(0x10549df0u);
    writeU32(self + 0x38u, defaultFloat);
    writeU32(self + 0x2cu, zVec);
    writeU32(self + 0x34u, defaultFloat);
    writeU32(self + 0x30u, defaultFloat);
    writeU32(self + 0x3cu, defaultFloat);
    writeU32(self + 0x40u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x44u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x48u, readGuestU32(0x10549dd8u));
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x50u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x54u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x5cu, 0u);
    writeU32(self + 0x58u, readGuestU32(0x10549dd8u));
    return self;
}

u8* ctorCollisionProbe_031a8374(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x58u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU8(self + 0x00u, 0u);
    writeU32(self + 0x54u, 0x1028d598u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x18u, 0u);

    const u32 fInit = readGuestU32(0x1028d588u);
    writeU32(self + 0x14u, 1u);
    writeU32(self + 0x0cu, fInit);
    writeU32(self + 0x10u, fInit);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x20u, readGuestU32(0x10549db0u));
    writeU32(self + 0x24u, readGuestU32(0x10549db4u));
    writeU32(self + 0x28u, readGuestU32(0x10549db0u));
    writeU32(self + 0x2cu, readGuestU32(0x10549db4u));

    const u32 zeroA = readGuestU32(0x1054bbdcu);
    const u32 zeroB = readGuestU32(0x1054bbe0u);
    writeU32(self + 0x30u, zeroA);
    writeU32(self + 0x34u, zeroB);
    writeU32(self + 0x38u, zeroA);
    writeU32(self + 0x3cu, zeroB);
    writeU32(self + 0x40u, zeroA);
    writeU32(self + 0x44u, zeroB);
    writeU32(self + 0x48u, zeroA);
    writeU32(self + 0x50u, 0xffffffffu);
    writeU32(self + 0x4cu, zeroB);
    return self;
}

u8* createAudioStream_03460940(u8* desc, u8* heap) {
    const u32 argA = callU32(0x034595e8u, desc, heap);
    const u32 argB = callU32(0x03459604u, desc);
    const s32 hasRes = callS32(0x0346079cu, heap);
    u32 resHandle = 0u;
    if (hasRes != 0) {
        resHandle = callU32(0x04060f30u);
    }

    const u32 modeFlag = (readU8(desc + 0x0cu) != 0u) ? 3u : 1u;
    u8* extraPtr = callPtr(0x0345959cu, resHandle, desc, heap);
    const u32 effectiveRes = (extraPtr != nullptr) ? readU32(extraPtr) : resHandle;

    const u32 subObj = callU32(0x034607b4u, heap);
    u32 subResult = 0u;
    if (subObj != 0u) {
        const u32 aux = callU32(0x0345963cu, subObj);
        subResult = callU32(0x0406ae18u, subObj, aux, 0u, effectiveRes, modeFlag);
    }

    u8* rawMem = callPtr(0x0308e5a0u, 0x80u, heap, 4u);
    u8* outObj = nullptr;
    if (rawMem != nullptr) {
        outObj = callPtr(0x034607ccu, rawMem, subResult, argA, argB, resHandle, extraPtr);
    }
    callVoid(0x03459658u, outObj, heap);
    callVoid(0x03460854u, outObj, desc + 0x18u, desc + 0x24u, desc + 0x30u, desc + 0x3cu,
             static_cast<u32>(readU8(desc + 0x4cu)), readF32(desc + 0x48u));
    return outObj;
}

void resolveWorldPosition_031bd8f8(u8* self, const u8* inVec, u8* outVec) {
    u8* gMgr = readGuestPtr(0x1046cd60u);
    if (gMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> tmpVec{};
        writeU32(tmpVec.ptr()->data() + 0x00u, readU32(inVec + 0x00u));
        writeU32(tmpVec.ptr()->data() + 0x04u, readU32(inVec + 0x04u));
        writeU32(tmpVec.ptr()->data() + 0x08u, readU32(inVec + 0x08u));
        if (callS32(0x03168280u, gMgr, tmpVec.ptr()->data(), 0u, 0u) != 0) {
            writeU32(outVec + 0x00u, readU32(tmpVec.ptr()->data() + 0x00u));
            writeU32(outVec + 0x04u, readU32(tmpVec.ptr()->data() + 0x04u));
            writeU32(outVec + 0x08u, readU32(tmpVec.ptr()->data() + 0x08u));
            return;
        }
    }

    s32 ok = 0;
    if (callS32(0x031bc398u, self, inVec) == 0) {
        if (callS32(0x031bcc58u, self, inVec, outVec) != 0) {
            return;
        }
        ok = callS32(0x031bd0f4u, self, inVec, outVec);
    } else {
        ok = callS32(0x031bd0f4u, self, inVec, outVec);
    }

    if (ok == 0) {
        writeU32(outVec + 0x00u, readU32(inVec + 0x00u));
        writeU32(outVec + 0x04u, readU32(inVec + 0x04u));
        writeU32(outVec + 0x08u, readU32(inVec + 0x08u));
    }
}

u8* ctorCollisionController_03464660(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x102c8c18u);

    callVoid(0x039886b4u, self + 0x14u);
    callVoid(0x039886b4u, self + 0x34u);
    callVoid(0x039886b4u, self + 0x54u);

    writeU32(self + 0x7cu, 0xffffffffu);
    writeU32(self + 0x78u, 0xffffffffu);
    writeU32(self + 0x80u, 0xffffffffu);
    writeU32(self + 0x74u, 0xffffffffu);
    writeU32(self + 0x84u, 0xffffffffu);
    writeU32(self + 0x88u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x8cu, readGuestU32(0x10549dd4u));
    writeU32(self + 0x90u, readGuestU32(0x10549dd8u));
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0xa0u, 0u);
    writeU8(self + 0xbcu, 0u);

    const u32 c0 = readGuestU32(0x102c8bd4u);
    const u32 c1 = readGuestU32(0x102c8bd8u);
    const u32 c2 = readGuestU32(0x102c8c10u);
    writeU32(self + 0xb0u, c0);
    writeU32(self + 0xc4u, c2);
    writeU32(self + 0xb8u, c2);
    writeU32(self + 0xb4u, c1);
    writeU32(self + 0xacu, c0);
    writeU32(self + 0xc0u, c1);
    writeU32(self + 0xa8u, c0);
    return self;
}

void stepCycleTimer_03521038(u8* self) {
    const f32 zero = readGuestF32(0x102d6cb0u);
    const f32 prevTime = readF32(self + 0x13cu);
    f32 curTime = 0.0f;
    if (prevTime != zero) {
        curTime = readF32(self + 0x120u);
        const f32 period = readF32(self + 0x138u);
        const s32 curStep = floorRatioToS32(curTime / period, zero);
        const s32 prevStep = floorRatioToS32(prevTime / period, zero);
        if (curStep == prevStep) {
            writeF32(self + 0x13cu, curTime);
            return;
        }
        if (prevTime != zero) {
            writeS32(self + 0x140u, readS32(self + 0x140u) + 1);
        }
    }

    callVoid(0x03520e5cu, self);
    callVoid(0x03520ea8u, self);
    callVoid(0x03520f70u, self);
    curTime = readF32(self + 0x120u);
    writeF32(self + 0x13cu, curTime);
}

u32 getWeaponHoldOffset_0328b424(u8* self, u8* outVec) {
    const s32 active = callS32(0x032893bcu, self);
    const f32 scale = readGuestF32(0x102a1960u);
    if (active == 0) {
        writeU32(outVec + 0x00u, readGuestU32(0x10549dd0u));
        writeU32(outVec + 0x04u, readGuestU32(0x10549dd4u));
        writeU32(outVec + 0x08u, readGuestU32(0x10549dd8u));
        return 0u;
    }

    u8* holder = readPtr(self + 0x39cu);
    u8* mgr = readPtr(holder + 0x78u);
    if (mgr != nullptr) {
        u8* slots = readPtr(mgr + 0x244u);
        const u32 count = readU32(mgr + 0x240u);
        u8* entry = readPtr((0x1cu < count) ? (slots + 0x70u) : slots);
        if (entry != nullptr) {
            const f32 x = readF32(entry + 0x9cu);
            writeF32(outVec + 0x00u, x);
            const f32 y = readF32(entry + 0xa0u);
            writeF32(outVec + 0x04u, y);
            const f32 z = readF32(entry + 0xa4u);
            writeF32(outVec + 0x00u, x * scale);
            writeF32(outVec + 0x04u, y * scale);
            writeF32(outVec + 0x08u, z * scale);
            return 1u;
        }
    }
    return 0u;
}

u8* ctorActorComponent_03282c50(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x570u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03795650u, self, arg);
    writeU32(self + 0xe8u, 0x102a04b4u);
    writeU32(self + 0x00u, 0x102a0984u);
    writeU32(self + 0xf0u, 0x102a0994u);
    writeU32(self + 0xecu, 0x102a09acu);
    writeU32(self + 0x53cu, 0u);
    writeU32(self + 0x540u, 0u);
    writeU32(self + 0x544u, 0u);
    callVoid(0x0378dca0u, self + 0x548u);

    writeU32(self + 0x554u, readGuestU32(0x10549e00u));
    writeU32(self + 0x558u, readGuestU32(0x10549e04u));
    writeU8(self + 0x56cu, 0u);
    writeU32(self + 0x55cu, readGuestU32(0x10549e08u));
    writeU8(self + 0x569u, 4u);
    writeU32(self + 0x564u, 0u);
    writeU8(self + 0x56au, 2u);
    writeU8(self + 0x56bu, 0u);
    writeU8(self + 0x568u, 5u);
    writeU16(self + 0x562u, 0u);
    writeU16(self + 0x560u, 0u);
    writeU8(self + 0x56du, 0u);
    return self;
}

void updateWaterSurfaceContact_03338250(u8* self, u8* arg, const u8* state) {
    const u32 idx = (readF32(state + 0x128u) < readF32(state + 0x4cu)) ? 1u : 0u;
    u8* sub = readPtr(self + 0x34u);
    const u8* primary = state + idx * 0xdcu;

    botw::GuestLocal<std::array<u8, 12>> pos{};
    writeU32(pos.ptr()->data() + 0x00u, readU32(primary + 0x48u));
    writeU32(pos.ptr()->data() + 0x08u, readU32(primary + 0x50u));

    f32 y = readF32(primary + 0x4cu);
    const f32 minHeight = readF32(sub + 0x34u);
    if (y < -minHeight) {
        y = -minHeight;
    }
    writeF32(pos.ptr()->data() + 0x04u, y);

    const u8* secondary = state + (idx == 0u ? 1u : 0u) * 0xdcu;
    const f32 span = std::fabs(readF32(secondary + 0x4cu) - y) -
                     std::fabs(readF32(state + 0x34u) - readF32(state + 0x110u));
    if (minHeight <= span && readU32(secondary + 0x04u) != 0u && readU32(primary + 0x04u) != 0u) {
        y = y + (span - minHeight);
    }

    u8* posArg = (readU32(self + 0x274u) == 1u) ? nullptr : pos.ptr()->data();
    writeF32(pos.ptr()->data() + 0x04u, y + readGuestF32(0x1046d84cu));
    writeU32(sub + 0x30u, readU32(self + 0x244u));
    callVoid(0x03462d88u, readPtr(self + 0x34u), arg, posArg, 0u,
             (readU16(self + 0x25cu) >> 3) & 1u, readGuestF32(0x102b2e40u));
}

void setColliderLayer_03487248(u8* self, u32 layer) {
    const s32 prevGroup = callS32(0x03487148u, self);
    const u32 active = (callS32(0x03485c18u, self) != 0) ? 1u : 0u;
    callVoid(0x03485c2cu, self, active);

    u8* data = readPtr(self + 0x5cu);
    if (readU32(data + 0x2cu) != layer) {
        if (callS32(0x03485c18u, self) != 0) {
            if (prevGroup != callS32(0x03487104u, self, layer)) {
                callVoid(0x0380023cu, readGuestPtr(0x1047c3d8u), self);
            }
        }
        writeU32(readPtr(self + 0x5cu) + 0x2cu, layer);
        u8* ownerPtr = callPtr(0x034870f8u, self);
        if (readPtr(ownerPtr) != nullptr) {
            callVoid(0x03487178u, self, readPtr(ownerPtr), layer);
        }
        if (callS32(0x03485c18u, self) != 0) {
            callVoid(0x03485d78u, self, 0x8000u);
        }
    }
    callVoid(0x03485d14u, self, active);
}

void prepareResourceHandles_034f1678(u8* self, const u8* req) {
    const u32 sharedArg = readU32(req + 0x14u);
    if (readPtr(self + 0x4cu) == nullptr) {
        if (((readU8(self + 0x08u) >> 5) & 1u) != 0u) {
            callVoid(0x034f02b8u, self);
        }
        botw::GuestLocal<be<u8>> okA(0u);
        botw::GuestLocal<std::array<u8, 12>> argA{};
        writeU8(argA.ptr()->data() + 0x00u, 1u);
        writeU8(argA.ptr()->data() + 0x01u, 0u);
        writeU32(argA.ptr()->data() + 0x04u, sharedArg);
        writeU32(argA.ptr()->data() + 0x08u, readU32(req + 0x0cu));
        callVoid(0x034f080cu, self, okA.ptr(), argA.ptr()->data());
        if (static_cast<u8>(*okA) == 0u) {
            writeU8(self + 0x09u, 2u);
            writeU8(self + 0xedu, 3u);
            return;
        }
    }

    if (readPtr(self + 0x5cu) == nullptr) {
        botw::GuestLocal<be<u8>> okB(0u);
        botw::GuestLocal<std::array<u8, 12>> argB{};
        writeU8(argB.ptr()->data() + 0x00u, 0u);
        writeU8(argB.ptr()->data() + 0x01u, 0u);
        writeU32(argB.ptr()->data() + 0x04u, sharedArg);
        writeU32(argB.ptr()->data() + 0x08u, readU32(req + 0x10u));
        callVoid(0x034f0cccu, self, okB.ptr(), argB.ptr()->data());
        if (static_cast<u8>(*okB) == 0u) {
            writeU8(self + 0xedu, 3u);
            writeU8(self + 0x09u, 3u);
            return;
        }
    }

    writeU8(self + 0x09u, 4u);
    writeU8(self + 0xedu, 0u);
}

BOTW_EXPORT(0x0397ddbc, &ksys::worldPosToGridCoords_0397ddbc);
BOTW_EXPORT(0x035d5e7c, &ksys::tryReadParamString_035d5e7c);
BOTW_EXPORT(0x0378c600, &ksys::releaseResourceSlot_0378c600);
BOTW_EXPORT(0x0389e388, &ksys::updateBoneTransform_0389e388);
BOTW_EXPORT(0x034b21dc, &ksys::ctorSoundSourceA_034b21dc);
BOTW_EXPORT(0x03537aa8, &ksys::ctorModelRenderer_03537aa8);
BOTW_EXPORT(0x03528f20, &ksys::ctorModelChannel_03528f20);
BOTW_EXPORT(0x0330cb1c, &ksys::querySurfaceBounds_0330cb1c);
BOTW_EXPORT(0x03474d24, &ksys::syncPhysicsTransform_03474d24);
BOTW_EXPORT(0x03548d9c, &ksys::beginFadeOrPlay_03548d9c);
BOTW_EXPORT(0x035d61f8, &ksys::tryReadParamU32_035d61f8);
BOTW_EXPORT(0x03802eec, &ksys::ctorCameraTarget_03802eec);
BOTW_EXPORT(0x031a8374, &ksys::ctorCollisionProbe_031a8374);
BOTW_EXPORT(0x03460940, &ksys::createAudioStream_03460940);
BOTW_EXPORT(0x031bd8f8, &ksys::resolveWorldPosition_031bd8f8);
BOTW_EXPORT(0x03464660, &ksys::ctorCollisionController_03464660);
BOTW_EXPORT(0x03521038, &ksys::stepCycleTimer_03521038);
BOTW_EXPORT(0x0328b424, &ksys::getWeaponHoldOffset_0328b424);
BOTW_EXPORT(0x03282c50, &ksys::ctorActorComponent_03282c50);
BOTW_EXPORT(0x03338250, &ksys::updateWaterSurfaceContact_03338250);
BOTW_EXPORT(0x03487248, &ksys::setColliderLayer_03487248);
BOTW_EXPORT(0x034f1678, &ksys::prepareResourceHandles_034f1678);

} // namespace ksys
