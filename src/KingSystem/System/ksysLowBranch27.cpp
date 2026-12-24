#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kOperatorNewAddr = 0x0308e578u;
[[maybe_unused]] constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
[[maybe_unused]] constexpr u32 kOperatorDeleteArrayAddr = 0x0308e6d4u;
[[maybe_unused]] constexpr u32 kSafeStringCopyAddr = 0x030b0cb8u;
[[maybe_unused]] constexpr u32 kSafeStringFormatAddr = 0x030b0e10u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringAssureTermAddr = 0x030b0fbcu;
[[maybe_unused]] constexpr u32 kCalcStringHashAddr = 0x030c5d30u;
[[maybe_unused]] constexpr u32 kGhsArrayDestroyAddr = 0x0420cd64u;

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

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readGuestS16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*botw::guest_to_host<botw::be<s16>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline bool memberNonNull(const u8* base, u32 off) {
    return (toGuestAddr(base) + off) != 0u;
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<u8>*>(p) = const_cast<u8*>(v);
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

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] inline s32 ppcFctiwz(f32 v) {
    if (!(v >= -2147483648.0f)) {
        return static_cast<s32>(0x80000000u);
    }
    if (v >= 2147483648.0f) {
        return 0x7fffffff;
    }
    return static_cast<s32>(v);
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initBufferedSafeString(u8* strObj, u8* backingBuf, u32 capacity) {
    writePtr(strObj + 0x00u, backingBuf);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(strObj + 0x08u, capacity);
    callVoid(kBufferedSafeStringAssureTermAddr, strObj);
}

[[maybe_unused]] inline u32 resolveGuardedActor(u8* specPtr, u8* handleOut, u32 rttiAddr) {
    if (readS32(specPtr + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handleOut, nullptr);
        return 0u;
    }
    u8* const lock = callPtr(0x0378d87cu, readPtr(specPtr));
    u8* actor =
        callPtr(0x0378d8dcu, readPtr(specPtr), readU32(specPtr + 0x04u), readU8(specPtr + 0x08u));
    u32 res = 0u;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cdcu, rttiAddr);
            writeGuestU32(0x10485cd8u, 1u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        res = callU32(0x031f9dc0u, handleOut, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return res;
}

[[maybe_unused]] inline void dispatchXLinkEventSlot(u8* handleBuf, u8* strObj, u8* mapPtr,
                                                    u32 formatStrAddr, u32 killFlag) {
    writeU32(handleBuf + 0x00u, 0u);
    writeU32(handleBuf + 0x04u, 0u);
    vcallAt<void>(strObj, 0x04u, 0x1cu);
    if (callS32(0x03b9f99cu, mapPtr, handleBuf, readPtr(strObj + 0x00u)) == 0) {
        return;
    }
    u8* const eventPtr = readPtr(handleBuf + 0x00u);
    if (eventPtr != nullptr && readU32(eventPtr + 0x0cu) == readU32(handleBuf + 0x04u)) {
        u8* const owner = readPtr(eventPtr + 0x10u);
        u8* const subName = readPtr(readPtr(eventPtr + 0x14u));
        callVoid(0x03b9f470u, owner, guestPtr(formatStrAddr), subName);
        callVoid(0x03ba12a8u, owner, eventPtr, guestPtr(formatStrAddr),
                 readPtr(readPtr(eventPtr + 0x14u)));
        callVoid(0x03b95ad8u, eventPtr, killFlag);
    }
}

[[maybe_unused]] inline void releaseSaveFactoryMember(u8* memberPtr) {
    if (readPtr(memberPtr + 0x04u) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(memberPtr + 0x04u));
        writeU32(memberPtr + 0x00u, 0u);
        writeU32(memberPtr + 0x04u, 0u);
    }
}

[[maybe_unused]] inline void updateShadowStageUniforms(u8* stage, u8* ctx, u8* vecBuf) {
    u8* resTable = readPtr(stage + 0x34u);
    if (readS32(resTable) != -1) {
        callVoid(0x03a788f8u, resTable, ctx, 4u, vecBuf);
        resTable = readPtr(stage + 0x34u);
    }
    if (1u < readU32(stage + 0x30u)) {
        resTable += 0x0cu;
    }
    if (readS32(resTable) != -1) {
        callVoid(0x03a788f8u, resTable, ctx, 4u, vecBuf + 0x10u);
    }
    u8* const gxState = readGuestPtr(0x1047ebc0u);
    if (readU32(gxState + 0x1d8u) != 0u) {
        callVoid(0x04347d58u, readPtr(gxState + 0x1c8u), readU32(gxState + 0x1d8u),
                 readU32(gxState + 0x1c4u), readU32(gxState + 0x1ccu) + readU32(gxState + 0x1d0u),
                 0u, 1u, 0u);
    }
}

[[maybe_unused]] inline void bindShadowStageSlots(const u8* stage, u32 valA, u32 valB) {
    if (readS32(stage) == -1) {
        return;
    }
    const s32 s1 = readS8(stage + 0x01u);
    if (s1 != -1) {
        callVoid(0x04348588u, s1, valA, valB);
    }
    const s32 s0 = readS8(stage + 0x00u);
    if (s0 != -1) {
        callVoid(0x043486d0u, s0, valA, valB);
    }
    const s32 s2 = readS8(stage + 0x02u);
    if (s2 != -1) {
        callVoid(0x04348528u, s2, valA, valB);
    }
}

[[maybe_unused]] inline void logResourceTaskError(u8* task, u8* strObj, u32 fmtAddr) {
    u8* const owner = readPtr(task + 0x08u);
    vcallAt<void>(strObj, 0x04u, 0x1cu);
    const u8* strPtr = readPtr(strObj + 0x00u);
    botw::GuestLocal<std::array<u8, 524>> msgBuf{};
    if (owner == nullptr) {
        callVoid(0x037e7774u, msgBuf.ptr()->data(), guestPtr(fmtAddr), guestPtr(fmtAddr - 4u),
                 strPtr);
    } else {
        vcallAt<void>(owner + 0x284u, 0x04u, 0x1cu);
        const u8* ownerStr = readPtr(owner + 0x284u);
        callVoid(0x037e7774u, msgBuf.ptr()->data(), guestPtr(fmtAddr), ownerStr, strPtr);
    }
}

} // namespace

namespace ksys {

u32 checkActorFlagsReady_0331b230(u8* self, u8* linkSpec) {
    (void)self;
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    u8* const h = handleBuf.ptr()->data();
    writeU8(h + 0x00u, 0u);
    writeU32(h + 0x04u, 0u);
    writeU8(h + 0x08u, 0u);

    if (readS32(linkSpec + 0x14u) == -1) {
        callVoid(0x031f9dc0u, h, nullptr);
        callVoid(0x031f9d70u, h, 2u);
        return 0u;
    }

    const u32 resolved = resolveGuardedActor(linkSpec + 0x10u, h, 0x102aeaf0u);
    if (resolved != 0u && callS32(0x032f0094u, h) != 0) {
        static constexpr std::array<u32, 9> kFlagAddrs = {
            0x102aed68u, 0x102aed7cu, 0x102aed94u, 0x102aeda8u, 0x102aedbcu,
            0x102aedd0u, 0x102aede4u, 0x102aedf8u, 0x102aee0cu,
        };
        botw::GuestLocal<std::array<u8, 8>> keyStr{};
        botw::GuestLocal<std::array<u8, 16>> flagVals{};
        u8* const gdtMgr = readGuestPtr(0x1046d5b0u);

        for (u32 idx = 0u; idx < 9u; ++idx) {
            initSafeString(keyStr.ptr()->data(), kFlagAddrs[idx]);
            u8* const outPtr = flagVals.ptr()->data() + idx;
            const s32 ok = callS32(0x0320fa14u, readPtr(readPtr(gdtMgr + 0x710u)), outPtr,
                                   keyStr.ptr()->data(), readU8(gdtMgr + 0x714u), 1u);
            u8 val = 1u;
            if (idx == 0u) {
                if (ok != 0) {
                    val = readU8(outPtr);
                }
            } else {
                if (ok != 0) {
                    val = static_cast<u8>(readU8(outPtr) ^ 1u);
                }
            }
            if (val != 1u) {
                callVoid(0x031f9d70u, h, 2u);
                return 0u;
            }
        }
        callVoid(0x031f9d70u, h, 2u);
        return 1u;
    }

    callVoid(0x031f9d70u, h, 2u);
    return 0u;
}

void clearActorLinkSlots_0328dd00(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    u8* const h = handleBuf.ptr()->data();
    writeU8(h + 0x00u, 0u);
    writeU8(h + 0x08u, 0u);
    writeU32(h + 0x04u, 0u);

    for (u32 idx = 0u; idx < 3u; ++idx) {
        u8* const spec = self + 0x2cu + idx * 0x0cu;
        if (readS32(spec + 0x04u) == -1) {
            callVoid(0x031f9dc0u, h, nullptr);
        } else {
            const u32 resolved = resolveGuardedActor(spec, h, 0x102a22b0u);
            if (resolved != 0u) {
                callVoid(0x030e0c88u, h, 0u);
            }
        }
    }
    callVoid(0x031f9d70u, h, 2u);
}

void destroyRenderPipelineMgr_036e8090(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    if (memberNonNull(self, 0x31b8u)) {
        callVoid(kGhsArrayDestroyAddr, self + 0x3af4u, 6u, 100u, 0x038eaafcu, 0u, 0u);
    }
    if (memberNonNull(self, 0x2ac4u)) {
        writeU32(self + 0x2ac8u, 0x10309954u);
        if (readPtr(self + 0x30d8u) != nullptr) {
            u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
            vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x30d8u));
            writeU32(self + 0x30d4u, 0u);
            writeU32(self + 0x30d8u, 0u);
        }
        callVoid(0x03a83798u, self + 0x3188u, 2u);
        if (memberNonNull(self, 0x2ac4u)) {
            callVoid(kGhsArrayDestroyAddr, self + 0x2f6cu, 3u, 100u, 0x038eaafcu, 0u, 0u);
        }
    }
    if (memberNonNull(self, 0x19bcu)) {
        callVoid(kGhsArrayDestroyAddr, self + 0x261cu, 8u, 100u, 0x038eaafcu, 0u, 0u);
    }
    if (memberNonNull(self, 0x1308u)) {
        callVoid(kGhsArrayDestroyAddr, self + 0x17c8u, 3u, 100u, 0x038eaafcu, 0u, 0u);
    }
    if (memberNonNull(self, 0xcf0u)) {
        writeU32(self + 0xcf4u, 0x10309684u);
        if (readPtr(self + 0x1304u) != nullptr) {
            u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
            vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x1304u));
            writeU32(self + 0x1300u, 0u);
            writeU32(self + 0x1304u, 0u);
        }
        if (memberNonNull(self, 0xcf0u)) {
            callVoid(kGhsArrayDestroyAddr, self + 0x119cu, 3u, 100u, 0x038eaafcu, 0u, 0u);
        }
    }
    if (memberNonNull(self, 0x6ecu)) {
        callVoid(kGhsArrayDestroyAddr, self + 0xb94u, 3u, 100u, 0x038eaafcu, 0u, 0u);
    }
    if (memberNonNull(self, 0x08u)) {
        writeU32(self + 0x0cu, 0x103094a4u);
        if (readPtr(self + 0x638u) != nullptr) {
            u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
            vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x638u));
            writeU32(self + 0x634u, 0u);
            writeU32(self + 0x638u, 0u);
        }
        callVoid(0x036e7e68u, self + 0x08u);
        if (memberNonNull(self, 0x08u)) {
            callVoid(kGhsArrayDestroyAddr, self + 0x4bcu, 3u, 100u, 0x038eaafcu, 0u, 0u);
        }
    }
    if ((flags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

u32 queryActorTransformAndState_0330aed0(u8* outPos, u8* outScale, u8* callerActor, u8* slotInfo,
                                         s32 mode) {
    if (slotInfo == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    u8* const h = handleBuf.ptr()->data();
    writeU8(h + 0x00u, 0u);
    writeU32(h + 0x04u, 0u);
    writeU8(h + 0x08u, 0u);

    if (readS32(slotInfo + 0x08u) == -1) {
        callVoid(0x031f9dc0u, h, nullptr);
        callVoid(0x031f9d70u, h, 2u);
        return 0u;
    }

    const u32 resolved = resolveGuardedActor(slotInfo + 0x04u, h, 0x102ade9cu);
    if (resolved != 0u) {
        if (outPos != nullptr) {
            u8* const mtx = callPtr(0x030e3a9cu, h);
            writeU32(outPos + 0x00u, readU32(mtx + 0x0cu));
            writeU32(outPos + 0x04u, readU32(mtx + 0x1cu));
            writeU32(outPos + 0x08u, readU32(mtx + 0x2cu));
        }
        if (outScale != nullptr) {
            u8* const vec = callPtr(0x030e3c50u, h);
            writeU32(outScale + 0x00u, readU32(vec + 0x00u));
            writeU32(outScale + 0x04u, readU32(vec + 0x04u));
            writeU32(outScale + 0x08u, readU32(vec + 0x08u));
        }
        u8* const subState = vcallAt<u8*>(callerActor, 0xe8u, 0x41cu);
        u8* const globalObj = readPtr(readGuestPtr(0x1046cd00u) + 0x90u);
        const s32 valid = callS32(0x030e01e4u, h);
        if ((valid != 0 && 1u < readU32(slotInfo + 0x94u) &&
             (subState == nullptr || readU32(subState + 0x104u) == 0u) &&
             (globalObj == nullptr || vcallAt<s32>(globalObj, 0x00u, 0x9cu) == 0)) ||
            (mode == 2 && (readU32(slotInfo + 0x34u) & 4u) != 0u)) {
            callVoid(0x031f9d70u, h, 2u);
            return 1u;
        }
    }

    callVoid(0x031f9d70u, h, 2u);
    return 0u;
}

u8* findActiveEquipOwner_03125ad0(u8* self, u8* argPtr) {
    if (readPtr(self + 0x10u) != nullptr) {
        argPtr = readPtr(self + 0x10u);
    }
    u8* actor = callPtr(0x0378de50u, self, 0u, argPtr);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x10283f90u);
        writeGuestU32(0x10485cd8u, 1u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        return nullptr;
    }

    if (callS32(0x0378da88u, actor + 0x4a8u) != 0) {
        botw::GuestLocal<std::array<u8, 12>> handleBuf{};
        u8* const h = handleBuf.ptr()->data();
        writeU8(h + 0x08u, 0u);
        writeU32(h + 0x04u, 0u);
        writeU8(h + 0x00u, 0u);

        if (readS32(actor + 0x4acu) == -1) {
            callVoid(0x031f9dc0u, h, nullptr);
        } else {
            resolveGuardedActor(actor + 0x4a8u, h, 0x10283f90u);
        }
        if (callS32(0x030e0facu, h) != 0) {
            callVoid(0x0378dc60u, self, actor + 0x4a8u);
            actor = callPtr(0x0378de50u, self, 0u, argPtr);
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cdcu, 0x10283f90u);
                writeGuestU32(0x10485cd8u, 1u);
            }
            if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                actor = nullptr;
            }
        }
        callVoid(0x031f9d70u, h, 2u);
        if (actor == nullptr) {
            return nullptr;
        }
    }

    if (readU8(actor + 0x54u) == 1u && ((readU8(actor + 0x42du) >> 1u) & 1u) != 0u) {
        return actor;
    }
    return nullptr;
}

void formatActorDebugStatus_03445a54(u8* outStr, u8* actor) {
    u8* labelEntry = guestPtr(0x10554c20u);
    if (readS32(actor + 0x370u) >= 0) {
        const u32 subType = readU32(actor + 0x250u);
        if (subType == 1u || subType == 4u) {
            u8* typeEntry = guestPtr(0x10554df8u);
            if (subType < 5u) {
                typeEntry += subType * 8u;
            }
            vcallAt<void>(typeEntry, 0x04u, 0x1cu);
            const u8* const typeStr = readPtr(typeEntry);
            const u32 subIdx = readU32(actor + 0x2acu);
            if (subIdx < 6u) {
                labelEntry += subIdx * 8u;
            }
            vcallAt<void>(labelEntry, 0x04u, 0x1cu);
            callVoid(kSafeStringFormatAddr, outStr, guestPtr(0x102c747cu), typeStr,
                     readPtr(labelEntry));
            return;
        }
        if (readS32(actor + 0x240u) != 0 || readS32(actor + 0x370u) != 0) {
            if (subType == 0u || subType == 2u || subType == 3u) {
                callVoid(kSafeStringFormatAddr, outStr, guestPtr(0x102c7490u));
            }
            return;
        }
    }

    if (callS32(0x0342fbb4u, actor) == 0) {
        vcallAt<void>(guestPtr(0x10554c20u), 0x04u, 0x1cu);
        callVoid(kSafeStringFormatAddr, outStr, guestPtr(0x102c746cu), readGuestPtr(0x10554c20u));
        return;
    }
    callVoid(kSafeStringFormatAddr, outStr, guestPtr(0x102c74a0u));
}

void cleanupTerrainSceneNode_0382b6c8(u8* self) {
    if (readPtr(self + 0x40u) != nullptr) {
        callVoid(0x0382b68cu, self);
        callVoid(0x03ba0058u, readPtr(self + 0x40u));
        writeU32(self + 0x40u, 0u);
    }
    if (readPtr(self + 0x44u) != nullptr) {
        callVoid(0x0382b130u, self);
        callVoid(0x03ba0058u, readPtr(self + 0x44u));
        writeU32(self + 0x44u, 0u);
    }
    if (readPtr(self + 0x64u) != nullptr) {
        callVoid(kGhsArrayDestroyAddr, readPtr(self + 0x64u), 0xffffffffu, 4u, 0u, 1u, 0u);
        writeU32(self + 0x64u, 0u);
    }
    if (readPtr(self + 0x68u) != nullptr) {
        callVoid(kGhsArrayDestroyAddr, readPtr(self + 0x68u), 0xffffffffu, 4u, 0u, 1u, 0u);
        writeU32(self + 0x68u, 0u);
    }
    if (readPtr(self + 0x60u) != nullptr) {
        callVoid(kOperatorDeleteAddr, readPtr(self + 0x60u));
        writeU32(self + 0x60u, 0u);
    }
    u8* const obj48 = readPtr(self + 0x48u);
    if (obj48 != nullptr) {
        vcallAt<void>(obj48, 0x00u, 0x84u, 3u);
        writeU32(self + 0x48u, 0u);
    }
    if (readPtr(self + 0x4cu) != nullptr) {
        callVoid(kOperatorDeleteArrayAddr, readPtr(self + 0x4cu));
        writeU32(self + 0x4cu, 0u);
    }
    u8* const obj70 = readPtr(self + 0x70u);
    if (obj70 != nullptr) {
        vcallAt<void>(obj70, 0x00u, 0x0cu, 3u);
        writeU32(self + 0x70u, 0u);
    }
    if (readPtr(self + 0x6cu) != nullptr) {
        callVoid(0x035940e0u, readPtr(readGuestPtr(0x1047c390u) + 0x30u), readPtr(self + 0x6cu));
        writeU32(self + 0x6cu, 0u);
    }
    u8* const obj74 = readPtr(self + 0x74u);
    if (obj74 != nullptr) {
        vcallAt<void>(obj74, 0x114u, 0x0cu, 3u);
        writeU32(self + 0x74u, 0u);
    }
    if (((readU32(self + 0x90u) >> 14u) & 1u) != 0u) {
        callVoid(0x03581dacu, readPtr(readGuestPtr(0x1047c390u) + 0x54u), readPtr(self + 0x04u));
    }
    if (readPtr(self + 0xc0u) != nullptr || readPtr(self + 0xbcu) != nullptr) {
        callVoid(0x0383c8bcu, readGuestPtr(0x1047c6e0u), self);
    }
}

u32 resolveOwnerSubActorHandle_033bb338(u8* self, u8* handleOut) {
    u8* owner = readPtr(self + 0x04u);
    if (owner != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cdcu, 0x102ba8c8u);
            writeGuestU32(0x10485cd8u, 1u);
        }
        if (vcallAt<s32>(owner, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            owner = nullptr;
        }
    }
    if (readGuestU32(0x10486348u) == 0u) {
        writeGuestU32(0x10486348u, 1u);
        writeGuestU32(0x104864bcu, 0x102ba8e8u);
    }
    if (owner == nullptr || vcallAt<s32>(owner, 0xe8u, 0x0cu, guestPtr(0x104864bcu)) == 0) {
        return 0u;
    }

    u32 res = 0u;
    if (readS32(owner + 0x614u) == -1) {
        callVoid(0x031f9dc0u, handleOut, nullptr);
    } else {
        res = resolveGuardedActor(owner + 0x610u, handleOut, 0x102ba8c8u);
    }
    return res;
}

u32 addModelMeshAttachment_03984958(u8* self, u8* meshUnit, s32 flag, u32 extraArg) {
    u8* entry = readPtr(self + 0x18u);
    const u16 count = readU16(self + 0x80u);
    if (static_cast<u32>(count) < readU32(self + 0x14u)) {
        entry += static_cast<u32>(count) * 0x24u;
    }

    writePtr(entry + 0x00u, meshUnit);
    writeU32(entry + 0x08u, 0u);
    writeU16(entry + 0x0cu, 0xffffu);
    writeU16(entry + 0x0eu, 0xffffu);
    writeU32(entry + 0x04u, 0u);
    writeU8(entry + 0x12u, 0x30u);
    writeU16(entry + 0x10u, count);
    writeU32(entry + 0x20u, 0u);
    if (flag != 0) {
        writeU8(entry + 0x12u, static_cast<u8>(readU8(entry + 0x12u) | 2u));
    }

    if (((readU8(self + 0x7cu) >> 5u) & 1u) != 0u) {
        if (readS16(self + 0x80u) == 0) {
            const u32 tag = callU32(0x03994944u, readGuestPtr(0x1047dc04u));
            callVoid(0x039e5098u, meshUnit, tag);
        } else {
            const u16 baseTag = readU16(readPtr(readPtr(readPtr(self + 0x18u)) + 0x44u) + 0x04u);
            callVoid(0x039e5098u, meshUnit, baseTag);
        }
    }

    writeU16(self + 0x80u, static_cast<u16>(count + 1u));
    const s32 listCount = readS32(self + 0x1cu);
    if (listCount < readS32(self + 0x20u)) {
        writePtr(readPtr(self + 0x24u) + listCount * 4, entry);
        writeS32(self + 0x1cu, listCount + 1);
    }

    vcallAt<void>(meshUnit, 0x74u, 0x25cu);
    if (readGuestU32(0x10486344u) == 0u) {
        writeGuestU32(0x10486344u, 1u);
        writeGuestU32(0x10486b2cu, 0x1034a048u);
    }
    vcallAt<void>(meshUnit, 0x74u, 0x0cu, guestPtr(0x10486b2cu));
    callVoid(0x03984894u, self);
    if (readPtr(self + 0xd8u) != nullptr) {
        callVoid(0x03991468u, readPtr(self + 0xd8u));
    }

    u8* const hook = readPtr(readGuestPtr(0x1047dc04u) + 0x40u);
    if (hook != nullptr) {
        vcallAt<void>(hook, 0x00u, 0x1cu, self, meshUnit, extraArg);
    }
    return 1u;
}

void destroyActorComponentBase_03796418(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0xf0u, 0x1031aee8u);
    writeU32(self + 0xecu, 0x1031af00u);
    writeU32(self + 0x00u, 0x1031aed8u);
    writeU32(self + 0xe8u, 0x1031af18u);

    if (readPtr(self + 0x4f0u) != nullptr) {
        callVoid(0x037b613cu, readPtr(self + 0x4f0u), self);
    }
    u8* const obj3a0 = readPtr(self + 0x3a0u);
    if (obj3a0 != nullptr) {
        vcallAt<void>(obj3a0, 0x00u, 0x14u, 3u);
        writeU32(self + 0x3a0u, 0u);
    }
    if (readPtr(self + 0x39cu) != nullptr) {
        callVoid(0x0371f8c8u, readGuestPtr(0x1047c184u), readPtr(self + 0x39cu));
        writeU32(self + 0x39cu, 0u);
    }
    callVoid(0x037963a8u, self);

    u8* const obj3c4 = readPtr(self + 0x3c4u);
    if (obj3c4 != nullptr) {
        vcallAt<void>(obj3c4, 0x0cu, 0x24u);
        writeU32(self + 0x3c4u, 0u);
    }
    if (((readGuestU32(0x10580104u) >> 4u) & 1u) != 1u) {
        u8* const obj3c0 = readPtr(self + 0x3c0u);
        if (obj3c0 != nullptr) {
            vcallAt<void>(obj3c0, 0x0cu, 0x24u);
            writeU32(self + 0x3c0u, 0u);
        }
    }
    if (callS32(0x037d6c60u, self + 0x3d4u) != 0) {
        callVoid(0x037d6c90u, self + 0x3d4u);
    }
    callVoid(0x038405e4u, self + 0x508u, 2u);
    callVoid(0x0378da14u, self + 0x4b4u);
    callVoid(0x0378da14u, self + 0x4a8u);
    callVoid(0x036267e8u, self + 0x3d4u, 2u);
    callVoid(0x0312776cu, self + 0x3a4u, 2u);
    callVoid(0x0312a6d0u, self + 0x374u, 2u);
    writeU32(self + 0xf0u, 0x1031a188u);
    callVoid(0x0378a0d0u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

void releaseActorOwnerAndReset_033ba238(u8* self) {
    callVoid(0x037b4e80u);
    if (callS32(0x0378da88u, self + 0x628u) != 0) {
        botw::GuestLocal<std::array<u8, 12>> handleBuf{};
        u8* const h = handleBuf.ptr()->data();
        writeU32(h + 0x04u, 0u);
        writeU8(h + 0x00u, 0u);
        writeU8(h + 0x08u, 0u);

        if (readS32(self + 0x62cu) == -1) {
            callVoid(0x031f9dc0u, h, nullptr);
            callVoid(0x030e0984u, h, 0u);
            callVoid(0x031f9d70u, h, 2u);
        } else {
            u8* const lock = callPtr(0x0378d87cu, readPtr(self + 0x628u));
            u8* owner = callPtr(0x0378d8dcu, readPtr(self + 0x628u), readU32(self + 0x62cu),
                                readU8(self + 0x630u));
            if (owner != nullptr) {
                if (readGuestU32(0x10485cd8u) == 0u) {
                    writeGuestU32(0x10485cdcu, 0x102ba8c8u);
                    writeGuestU32(0x10485cd8u, 1u);
                }
                if (vcallAt<s32>(owner, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                    owner = nullptr;
                }
                callVoid(0x031f9dc0u, h, owner);
            }
            if (lock != nullptr) {
                callVoid(0x030bb69cu, lock);
            }
            callVoid(0x030e0984u, h, 0u);
            callVoid(0x031f9d70u, h, 2u);
        }
    }

    u8* const target = callPtr(0x0378af4cu, self);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x102ba8c8u);
        writeGuestU32(0x10485cd8u, 1u);
    }
    if (target != nullptr && vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
        vcallAt<s32>(self, 0xe8u, 0x7d4u, target) == 0) {
        callVoid(0x0378a374u, target, 0u);
    }
}

void syncActorTransformAndModel_0379fb54(u8* self, u8* mtx, s32 updateMtx, s32 syncCloth) {
    if (updateMtx == 0) {
        if (readPtr(self + 0x228u) != nullptr) {
            callVoid(0x03798598u, self, mtx);
        }
    } else {
        callVoid(0x03c6fe5cu, mtx, self + 0x1f8u);
        u8* const model = readPtr(self + 0x330u);
        if (model != nullptr) {
            writeU8(model + 0x7cu, static_cast<u8>(readU8(model + 0x7cu) | 1u));
            callVoid(0x03c6fe5cu, mtx, model + 0x34u);
        }
    }

    u8* const cloth = readPtr(self + 0x3a0u);
    u8* const subObj = callPtr(0x037966a8u, self);
    u8* const body = readPtr(self + 0xf4u);
    if (subObj == nullptr) {
        if (body == nullptr) {
            if (cloth != nullptr) {
                u8* const target = callPtr(0x034be188u, cloth, 0u, 0u);
                if (target != nullptr) {
                    callVoid(0x03486cd4u, target, mtx, 1u);
                }
            }
        } else {
            callVoid(0x03486cd4u, body, mtx, 1u);
        }
    } else {
        callVoid(0x0344b964u, subObj, mtx);
    }
    vcallAt<void>(self, 0xe8u, 0x154u, mtx);

    if (syncCloth != 0 && cloth != nullptr) {
        callVoid(0x034bfb4cu, cloth);
        callVoid(0x034bfb5cu, cloth, 0xfffffffeu);
    }
}

u32 lookupActorHashEntry_032e0620(u8* self) {
    if (callS32(0x037e655cu, guestPtr(0x1054d588u)) == 0) {
        return 0u;
    }
    u8* const res = callPtr(0x037e61a8u, guestPtr(0x1054d588u));
    if (readGuestU32(0x10485eecu) == 0u) {
        writeGuestU32(0x10485eecu, 1u);
        writeGuestU32(0x104868ecu, 0x102ab400u);
    }
    if (res == nullptr || vcallAt<s32>(res, 0x00u, 0x0cu, guestPtr(0x104868ecu)) == 0) {
        return 0u;
    }

    u8* const tableData = readPtr(res + 0x04u);
    u8* const owner = readPtr(self + 0x04u);
    const u32 count = readU32(tableData);
    writeU32(self + 0xf8u, count >> 2u);
    vcallAt<void>(owner + 0x04u, 0x04u, 0x1cu);
    u32 hash = callU32(kCalcStringHashAddr, readPtr(owner + 0x04u));
    const u32 tableSize = static_cast<u32>(readS32(res + 0x08u) - 4);
    u32 found = callU32(0x032e0598u, tableData + 0x04u, tableSize, count, hash);
    writeU32(self + 0xf4u, found);
    if (found == 0u) {
        u8* const cfg = readPtr(readPtr(owner + 0x39cu) + 0x78u);
        u8* slot = readPtr(cfg + 0x244u);
        if (0x2fu < readU32(cfg + 0x240u)) {
            slot += 0xbcu;
        }
        u8* const fallback = readPtr(slot);
        if (fallback != nullptr) {
            vcallAt<void>(fallback + 0x2cu, 0x04u, 0x1cu);
            hash = callU32(kCalcStringHashAddr, readPtr(fallback + 0x2cu));
            found = callU32(0x032e0598u, tableData + 0x04u, tableSize, count, hash);
            writeU32(self + 0xf4u, found);
        }
    }
    return 1u;
}

void destroyActorLinkWrapper_031f7c04(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x10cu, 0x10295cf4u);
    u8* const actor = callPtr(0x0378df20u, self + 0x08u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x10295b2cu);
    }
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0) {
        callVoid(0x0378a374u, actor, 0u);
    }
    callVoid(0x0378c734u, self);
    releaseSaveFactoryMember(self + 0x14u);
    releaseSaveFactoryMember(self + 0x1cu);
    callVoid(0x037e6024u, self + 0xd0u, 2u);
    callVoid(0x03591d14u, self + 0x70u, 2u);
    callVoid(0x0378da14u, self + 0x08u);
    callVoid(0x0378c734u, self);
    if ((flags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

u8* findActiveCameraController_035fd628() {
    u8* const camMgr = readGuestPtr(0x1047e650u);
    const u32 arrCount = readU32(camMgr + 0x14u);
    u8* const arrPtr = readPtr(camMgr + 0x18u);

    if (readGuestU32(0x104921f8u) == 0u) {
        writeGuestU32(0x104921fcu, 0x102f79a0u);
        writeGuestU32(0x104921f8u, 1u);
    }

    static constexpr std::array<u32, 3> kSlots = {0x4cu, 0x11u, 0x4au};
    for (u32 idx : kSlots) {
        u8* const slot = arrPtr + (idx < arrCount ? idx * 4u : 0u);
        u8* const cand = readPtr(slot);
        if (cand != nullptr && vcallAt<s32>(cand, 0x0cu, 0x14u, guestPtr(0x104921fcu)) != 0) {
            return cand;
        }
    }
    return nullptr;
}

u32 checkActorHandleTagMatch_03394674(u8* specPtr, u8* strObj) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    u8* const h = handleBuf.ptr()->data();
    writeU8(h + 0x08u, 0u);
    writeU32(h + 0x04u, 0u);
    writeU8(h + 0x00u, 0u);

    if (readS32(specPtr + 0x04u) == -1) {
        callVoid(0x031f9dc0u, h, nullptr);
    } else {
        resolveGuardedActor(specPtr, h, 0x102b9304u);
    }

    vcallAt<void>(strObj, 0x04u, 0x1cu);
    const u32 matched = callU32(0x030e06d8u, h, readPtr(strObj + 0x00u));
    callVoid(0x031f9d70u, h, 2u);
    return matched;
}

void destroyAudioParamTriplet_035c2234(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x18u, 0x102ea94cu);
    for (u32 off = 0x1cu; off <= 0x4cu; off += 0x18u) {
        u8* const node = self + off;
        if (vcallAt<s32>(node, 0x08u, 0x8cu) != 0) {
            callVoid(kOperatorDeleteArrayAddr, readPtr(node + 0x0cu));
            writeU8(node + 0x14u, 0u);
        }
    }
    for (u32 off = 0x4cu; off >= 0x1cu; off -= 0x18u) {
        u8* const node = self + off;
        if (memberNonNull(self, off)) {
            writeU32(node + 0x08u, 0x102e9f74u);
            if (callS32(0x035c7a64u, node) != 0) {
                callVoid(kOperatorDeleteArrayAddr, readPtr(node + 0x0cu));
                writeU8(node + 0x14u, 0u);
            }
        }
        if (off == 0x1cu) {
            break;
        }
    }

    if ((flags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

void dispatchOwnerAndChildUpdate_033bc1f0(u8* self, u8* argVal, s32 includeChild) {
    u8* owner = readPtr(self + 0x04u);
    if (owner != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102ba8c8u);
        }
        if (vcallAt<s32>(owner, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            owner = nullptr;
        }
    }
    if (readGuestU32(0x10486348u) == 0u) {
        writeGuestU32(0x10486348u, 1u);
        writeGuestU32(0x104864bcu, 0x102ba8e8u);
    }
    if (owner == nullptr || vcallAt<s32>(owner, 0xe8u, 0x0cu, guestPtr(0x104864bcu)) == 0) {
        return;
    }

    u8* const subCtx = readPtr(owner + 0x328u);
    if (subCtx != nullptr) {
        writePtr(subCtx + 0x10u, argVal);
    }
    callVoid(0x037a6980u, owner);
    if (subCtx != nullptr) {
        writeU32(subCtx + 0x10u, 0u);
    }

    if (includeChild != 0) {
        u8* const child = vcallAt<u8*>(owner, 0xe8u, 0x514u);
        if (child != nullptr) {
            u8* const childCtx = readPtr(child + 0x328u);
            if (childCtx != nullptr) {
                writePtr(childCtx + 0x10u, argVal);
            }
            callVoid(0x037a6980u, child);
            if (childCtx != nullptr) {
                writeU32(childCtx + 0x10u, 0u);
            }
        }
    }
}

void submitActorEffectRequest_031e05f0(u8* self, u8* reqSpec) {
    botw::GuestLocal<std::array<u8, 64>> reqBuf{};
    u8* const req = reqBuf.ptr()->data();

    writeU8(req + 0x30u, 0u);
    writeU8(req + 0x31u, 0u);
    writeU8(req + 0x32u, 0u);
    writeU8(req + 0x33u, 0u);
    writeU32(req + 0x34u, 0u);
    writeU32(req + 0x38u, 0u);
    writeU32(req + 0x3cu, 0u);

    callVoid(0x03c6fe5cu, reqSpec + 0x134u, req);
    writeU8(req + 0x32u, readU8(reqSpec + 0x128u));
    writePtr(req + 0x34u, reqSpec + 0x10u);
    writeU32(req + 0x38u, readU32(reqSpec + 0x12cu));
    writeU8(req + 0x30u, readU8(reqSpec + 0x164u));
    writeU8(req + 0x33u, readU8(reqSpec + 0x129u));
    writeU8(req + 0x31u, readU8(reqSpec + 0x130u));

    u8* target = callPtr(0x0378de50u, reqSpec + 0x04u, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x102932b8u);
        writeGuestU32(0x10485cd8u, 1u);
    }
    if (target == nullptr || vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        target = nullptr;
    }
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x102932b8u);
        writeGuestU32(0x10485cd8u, 1u);
    }
    if (target == nullptr || vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        target = nullptr;
    }
    writePtr(req + 0x3cu, target);
    callVoid(0x031e00d4u, self, req);
}

void applyOwnerActorFlagState_033ba518(u8* self, u32 flagArg) {
    callVoid(0x0379c0c0u, self);
    vcallAt<void>(self, 0xe8u, 0x6bcu);
    if (callS32(0x0378da88u, self + 0x628u) != 0) {
        botw::GuestLocal<std::array<u8, 12>> handleBuf{};
        u8* const h = handleBuf.ptr()->data();
        writeU32(h + 0x04u, 0u);
        writeU8(h + 0x08u, 0u);
        writeU8(h + 0x00u, 0u);

        if (readS32(self + 0x62cu) == -1) {
            callVoid(0x031f9dc0u, h, nullptr);
        } else {
            resolveGuardedActor(self + 0x628u, h, 0x102ba8c8u);
        }
        callVoid(0x030e0c88u, h, flagArg);
        callVoid(0x031f9d70u, h, 2u);
    }
}

u32 collectSystemStateFlags_036414d8() {
    u32 flags = 0u;
    u8* const camMgr = readGuestPtr(0x1047e650u);
    if (camMgr != nullptr) {
        u8* const arr = readPtr(camMgr + 0x18u);
        const u32 count = readU32(camMgr + 0x14u);

        u8* const slotA = arr + (0x4eu < count ? 0x4eu * 4u : 0u);
        u8* const candA = readPtr(slotA);
        if (readGuestU32(0x10486f70u) == 0u) {
            writeGuestU32(0x10486f70u, 1u);
            writeGuestU32(0x10486f74u, 0x102ff290u);
        }
        if (candA != nullptr && vcallAt<s32>(candA, 0x0cu, 0x14u, guestPtr(0x10486f74u)) != 0) {
            flags = callU32(0x03a3e880u, candA) & 0xffu;
        }

        u8* const slotB = arr + (0x45u < count ? 0x45u * 4u : 0u);
        u8* const candB = readPtr(slotB);
        if (readGuestU32(0x10486f94u) == 0u) {
            writeGuestU32(0x10488388u, 0x102ff290u);
            writeGuestU32(0x10486f94u, 1u);
        }
        if (candB != nullptr && vcallAt<s32>(candB, 0x0cu, 0x14u, guestPtr(0x10488388u)) != 0) {
            flags |= callU32(0x03a3e880u, candB);
        }
    }
    return flags;
}

u32 attachActorToSlotTarget_03305188(u8* self, u8* handlePtr, s32 checkOnly) {
    callVoid(0x030e0facu, handlePtr);
    if (readPtr(handlePtr + 0x04u) == nullptr || vcallAt<s32>(self, 0x1cu, 0x2cu, handlePtr) == 0) {
        return 0u;
    }

    writeU16(self + 0x18u, static_cast<u16>((readU16(self + 0x18u) & 0xffcdu) | 1u));
    if (checkOnly == 0) {
        u8* const owner = readPtr(self + 0x00u);
        callVoid(0x030e58b0u, handlePtr, owner, 0u);
        u8* const subObj = callPtr(0x037966a8u, owner);
        if (subObj != nullptr) {
            botw::GuestLocal<botw::be<u32>> modeBuf(3u);
            callVoid(0x0344a898u, subObj, modeBuf.ptr());
        }
        u8* const ownerNow = readPtr(self + 0x00u);
        u8* const cloth = readPtr(ownerNow + 0x3a0u);
        if (cloth != nullptr) {
            const u32 arg = callU32(0x030e2cb4u, handlePtr, 0u);
            callVoid(0x034c44a4u, cloth, arg);
        }
        u8* const attachInfo = vcallAt<u8*>(readPtr(self + 0x00u), 0xe8u, 0x16cu);
        if (attachInfo != nullptr) {
            u8* const rigid = readPtr(attachInfo + 0x0cu);
            writePtr(self + 0x04u, rigid);
            if (rigid != nullptr) {
                callVoid(0x03478e04u, rigid);
            }
        }
        writeU32(self + 0x14u, callU32(0x030e16f8u, handlePtr));
    }
    return 1u;
}

bool resolveParentSlotActorHandle_0328949c(u8* self, u8* handleOut) {
    if (handleOut == nullptr) {
        return false;
    }
    u8* const parent = callPtr(0x03289108u, self);
    if (parent == nullptr) {
        return false;
    }
    u8* const slotSpec = vcallAt<u8*>(parent, 0xe8u, 0x31cu);
    if (slotSpec == nullptr) {
        return false;
    }

    if (readS32(slotSpec + 0x18u) == -1) {
        callVoid(0x031f9dc0u, handleOut, nullptr);
    } else {
        resolveGuardedActor(slotSpec + 0x14u, handleOut, 0x102a1808u);
    }
    return readPtr(handleOut + 0x04u) != nullptr;
}

void updateEnvSoundEmitterMix_03610760(u8* self) {
    u8* const mgr = readPtr(readGuestPtr(0x1047c390u) + 0x24u);
    callVoid(0x0358fb94u, mgr, self + 0x218u, self + 0x324u, 0u, 0u);
    callVoid(0x03a2b0d4u, readPtr(self + 0x1c0u));
    if (readPtr(self + 0x1c4u) != nullptr) {
        callVoid(0x03a2b0d4u, readPtr(self + 0x1c4u));
    }

    const u8 activeFlag = static_cast<u8>(callU32(0x03610674u, self) & 0xffu);
    writeU8(self + 0x510u, activeFlag);
    writeU8(self + 0x50eu, 0u);

    if (callS32(0x03610728u, self) == 0) {
        vcallAt<void>(readPtr(self + 0x1f4u), 0x14u, 0xccu);
        if (readU8(self + 0x50bu) != 0u && readU8(self + 0x510u) == 0u) {
            writeU8(self + 0x50eu, 1u);
            callVoid(0x03a2b0ecu, readPtr(self + 0x1c0u));
            if (readPtr(self + 0x1c4u) != nullptr) {
                callVoid(0x03a2b0ecu, readPtr(self + 0x1c4u));
            }
        }
    } else {
        if (readU8(self + 0x50bu) != 0u) {
            writeU8(self + 0x50eu, 1u);
        }
        callVoid(0x03a2b0f8u, readPtr(self + 0x1c0u));
        if (readPtr(self + 0x1c4u) != nullptr) {
            callVoid(0x03a2b0f8u, readPtr(self + 0x1c4u));
        }
        vcallAt<void>(readPtr(self + 0x1f4u), 0x14u, 0xacu, readGuestF32(0x102fb2acu));
    }

    writeU32(self + 0x1e8u, 1u);
    writeU32(self + 0x51cu, readGuestU32(0x102fb294u));
}

} // namespace ksys

BOTW_EXPORT(0x0331b230, &ksys::checkActorFlagsReady_0331b230);
BOTW_EXPORT(0x0328dd00, &ksys::clearActorLinkSlots_0328dd00);
BOTW_EXPORT(0x036e8090, &ksys::destroyRenderPipelineMgr_036e8090);
BOTW_EXPORT(0x0330aed0, &ksys::queryActorTransformAndState_0330aed0);
BOTW_EXPORT(0x03125ad0, &ksys::findActiveEquipOwner_03125ad0);
BOTW_EXPORT(0x03445a54, &ksys::formatActorDebugStatus_03445a54);
BOTW_EXPORT(0x0382b6c8, &ksys::cleanupTerrainSceneNode_0382b6c8);
BOTW_EXPORT(0x033bb338, &ksys::resolveOwnerSubActorHandle_033bb338);
BOTW_EXPORT(0x03984958, &ksys::addModelMeshAttachment_03984958);
BOTW_EXPORT(0x03796418, &ksys::destroyActorComponentBase_03796418);
BOTW_EXPORT(0x033ba238, &ksys::releaseActorOwnerAndReset_033ba238);
BOTW_EXPORT(0x0379fb54, &ksys::syncActorTransformAndModel_0379fb54);
BOTW_EXPORT(0x032e0620, &ksys::lookupActorHashEntry_032e0620);
BOTW_EXPORT(0x031f7c04, &ksys::destroyActorLinkWrapper_031f7c04);
BOTW_EXPORT(0x035fd628, &ksys::findActiveCameraController_035fd628);
BOTW_EXPORT(0x03394674, &ksys::checkActorHandleTagMatch_03394674);
BOTW_EXPORT(0x035c2234, &ksys::destroyAudioParamTriplet_035c2234);
BOTW_EXPORT(0x033bc1f0, &ksys::dispatchOwnerAndChildUpdate_033bc1f0);
BOTW_EXPORT(0x031e05f0, &ksys::submitActorEffectRequest_031e05f0);
BOTW_EXPORT(0x033ba518, &ksys::applyOwnerActorFlagState_033ba518);
BOTW_EXPORT(0x036414d8, &ksys::collectSystemStateFlags_036414d8);
BOTW_EXPORT(0x03305188, &ksys::attachActorToSlotTarget_03305188);
BOTW_EXPORT(0x0328949c, &ksys::resolveParentSlotActorHandle_0328949c);
BOTW_EXPORT(0x03610760, &ksys::updateEnvSoundEmitterMix_03610760);
