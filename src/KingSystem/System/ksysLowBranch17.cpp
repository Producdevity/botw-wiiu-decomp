#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kOsGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOsGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kOsGetThreadSpecificAddr = 0x040050c0u;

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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

[[maybe_unused]] inline void writeGuestPtr(u32 addr, u8* val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::gptr<u8>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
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

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline u8 callU8(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initZeroHandle(u8* handleBuf) {
    writeU8(handleBuf + 0x00u, 0u);
    writeU32(handleBuf + 0x04u, 0u);
    writeU8(handleBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u8* getGuardedRtti(u32 guardAddr, u32 slotAddr, u32 rttiAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, rttiAddr);
    }
    return guestPtr(slotAddr);
}

[[maybe_unused]] inline u8* getIndexedGlobalSlot(u32 index) {
    u8* const arrayBase = readGuestPtr(0x1047e650u);
    u8* slotPtr = readPtr(arrayBase + 0x18u);
    if (index < readU32(arrayBase + 0x14u)) {
        slotPtr += index * 4u;
    }
    return readPtr(slotPtr);
}

[[maybe_unused]] inline u32 resolveActorHandle(const u8* handleSpec, u8* handleBuf, u32 rttiAddr) {
    const s32 id = readS32(handleSpec + 0x04u);
    if (id == -1) {
        callVoid(0x031f9dc0u, handleBuf, nullptr);
        return 0u;
    }

    u8* const lock = callPtr(0x0378d87cu, readPtr(handleSpec + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(handleSpec + 0x00u), id, readU8(handleSpec + 0x08u));
    u32 hasHandle = 0u;
    if (actor != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, rttiAddr);
        if (vcallAt<u32>(actor, 0xe8u, 0x0cu, rtti) == 0u) {
            actor = nullptr;
        }
        hasHandle = callU32(0x031f9dc0u, handleBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return hasHandle;
}

template <u32 ApplyFnAddr>
[[maybe_unused]] inline u32 applyHorseGear(const u8* self, const u8* actorNameStr, u32 spawnInfo) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU8(handle + 0x08u, 0u);
    writeU32(handle + 0x04u, 0u);

    if (readS32(self + 0x14u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    const u32 hasHandle = resolveActorHandle(self + 0x10u, handle, 0x102ae000u);
    if (hasHandle != 0u) {
        callVoid(0x032ef6fcu, handle, 1u);
        callVoid(ApplyFnAddr, handle, actorNameStr, spawnInfo);
        callVoid(0x031f9d70u, handle, 2u);
        return 1u;
    }

    callVoid(0x031f9d70u, handle, 2u);
    return 0u;
}

template <u32 FnAddr> [[maybe_unused]] inline void dispatchGridCell(u8* self, u8* obj) {
    if (readPtr(self + 0x12214u) == nullptr || callU32(0x036fc490u) == 0u || obj == nullptr) {
        return;
    }
    if (((readU16(obj + 0x08u) >> 3u) & 1u) != 0u) {
        return;
    }
    u8* const sub = readPtr(obj + 0x04u);
    if (sub == nullptr) {
        return;
    }

    const u8* const pos = vcallAt<const u8*>(sub, 0x08u, 0x3cu);
    botw::GuestLocal<std::array<u8, 0x1c>> posBuf{};
    u8* const posScratch = posBuf.ptr()->data();
    const u32 xBits = readU32(pos + 0x00u);
    const u32 yBits = readU32(pos + 0x04u);
    const u32 zBits = readU32(pos + 0x08u);
    writeU32(posScratch + 0x00u, xBits);
    writeU32(posScratch + 0x04u, yBits);
    writeU32(posScratch + 0x08u, zBits);
    writeU32(posScratch + 0x0cu, xBits);
    writeU32(posScratch + 0x10u, yBits);
    writeU32(posScratch + 0x14u, zBits);

    const u64 gridPair = callU64(0x03911920u, self, posScratch + 0x0cu);
    const u32 cellX = static_cast<u32>(gridPair >> 32u);
    const u32 cellZ = static_cast<u32>(gridPair);
    if (cellX >= 0x80u || cellZ >= 0x80u) {
        return;
    }

    s32 wrappedX = (static_cast<s32>(cellX) + readS32(self + 0x1222cu)) % 128;
    if (wrappedX < 0) {
        wrappedX += 128;
    }
    s32 wrappedZ = (static_cast<s32>(cellZ) + readS32(self + 0x12230u)) % 128;
    if (wrappedZ < 0) {
        wrappedZ += 128;
    }

    const u32 idxX = static_cast<u32>(wrappedX);
    const u32 idxZ = static_cast<u32>(wrappedZ);
    u8* cellSlot = self;
    if (idxX < 0x80u) {
        cellSlot += idxX * 0x200u;
    }
    if (idxZ < 0x80u) {
        cellSlot += idxZ * 4u;
    }
    if (u8* const cellObj = readPtr(cellSlot); cellObj != nullptr) {
        callVoid(FnAddr, cellObj, obj);
    }
}

template <u32 QueryVecFnAddr>
[[maybe_unused]] inline u32 readLinkedActorVec3(const u8* handleSpec, u8* outVec) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    resolveActorHandle(handleSpec, handle, 0x102161d8u);
    const u8* const vec = callPtr(QueryVecFnAddr, handle);
    writeU32(outVec + 0x00u, readU32(vec + 0x00u));
    writeU32(outVec + 0x04u, readU32(vec + 0x04u));
    writeU32(outVec + 0x08u, readU32(vec + 0x08u));
    callVoid(0x031f9d70u, handle, 2u);
    return 1u;
}

[[maybe_unused]] inline void releaseCheckedSlot(u8* slot, u32 fmtStrAddr) {
    u8* const node = readPtr(slot);
    if (node != nullptr && readU32(node + 0x0cu) == readU32(slot + 0x04u)) {
        u8* const logger = readPtr(node + 0x10u);
        callVoid(0x03b9f470u, logger, guestPtr(fmtStrAddr), readU32(readPtr(node + 0x14u)));
        u8* const curNode = readPtr(slot);
        callVoid(0x03ba12a8u, logger, curNode, guestPtr(fmtStrAddr),
                 readU32(readPtr(curNode + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(slot), 0xffffffffu);
    }
}

} // namespace

namespace ksys {

void syncActorLinkHandle03318364(u8* self, u8* actor) {
    callVoid(0x032e59d0u, actor);
    if (callU32(0x0378da58u, self + 0x34u, actor) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (readS32(self + 0x38u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x0378dce8u, self + 0x34u, actor, 0u);
        callVoid(0x031f9d70u, handle, 2u);
        return;
    }

    const u32 hasHandle = resolveActorHandle(self + 0x34u, handle, 0x102ae000u);
    if (hasHandle != 0u) {
        callVoid(0x030e0984u, handle, 0u);
    }
    callVoid(0x0378dce8u, self + 0x34u, actor, 0u);
    callVoid(0x031f9d70u, handle, 2u);
}

void cleanupEffectAndAudio0362aee8(u8* self, u32 skipStop) {
    if (u8* const obj = readPtr(self + 0x00u); obj != nullptr) {
        vcallAt<void>(obj, 0x08u, 0xe4u, 3u);
        writePtr(self + 0x00u, nullptr);
    }

    u8* const audioNode = readPtr(self + 0x04u);
    if (audioNode != nullptr &&
        (callU32(0x03485c18u, audioNode) != 0u || callU32(0x03486c10u, audioNode) != 0u)) {
        if (skipStop != 0u) {
            callVoid(0x0348ec20u, audioNode);
        } else {
            callVoid(0x03485f68u, audioNode);
        }
    }

    releaseCheckedSlot(self + 0x48u, 0x102fd50cu);
    callVoid(0x0362ae6cu, self);
    releaseCheckedSlot(self + 0x50u, 0x102fd524u);
    writeU8(self + 0x08u, readU8(self + 0x08u) & 0xfdu);
}

u8* tryLoadResourceFile037f6d6c(u8* self, const u8* pathStr, u8 flagA, u8 flagB, u8 flagC) {
    botw::GuestLocal<std::array<u8, 0x04>> existsBuf{};
    botw::GuestLocal<std::array<u8, 0x10>> outResultBuf{};
    botw::GuestLocal<std::array<u8, 0x28>> queryArgBuf{};
    u8* const outResult = outResultBuf.ptr()->data();
    u8* const queryArg = queryArgBuf.ptr()->data();

    writeU8(outResult + 0x00u, 0u);
    writeU32(outResult + 0x04u, 0u);
    writeU32(outResult + 0x08u, 0u);
    writeU32(outResult + 0x0cu, 0u);

    writeU8(queryArg + 0x00u, 0u);
    writeU8(queryArg + 0x01u, 0u);
    writeU8(queryArg + 0x02u, 0u);
    writeU32(queryArg + 0x04u, readU32(self + 0x68u));
    writeU32(queryArg + 0x08u, readU32(self + 0x54u));
    writeU32(queryArg + 0x0cu, readU32(self + 0x274u));
    writeU32(queryArg + 0x10u, readU32(self + 0x270u));
    writeU32(queryArg + 0x14u, readU32(self + 0x260u));
    initSafeString(queryArg + 0x18u, kNullCharAddr);
    initSafeString(queryArg + 0x20u, kNullCharAddr);

    callVoid(0x030b0cb8u, queryArg + 0x18u, pathStr);
    callVoid(0x030b0cb8u, queryArg + 0x20u, self + 0x284u);

    writeU8(queryArg + 0x00u, flagB);
    writeU8(queryArg + 0x01u, flagA);
    writeU8(queryArg + 0x02u, flagC);

    callVoid(0x037f19f0u, readGuestPtr(0x1047c3c8u), outResult, queryArg);
    writeU32(self + 0x6cu, readU32(outResult + 0x08u));

    u8* const loadedRes = readPtr(outResult + 0x04u);
    if (loadedRes != nullptr) {
        u8* const fallbackDev =
            (readU8(outResult + 0x00u) == 0u) ? readPtr(outResult + 0x0cu) : nullptr;
        writePtr(self + 0x274u, fallbackDev);
        return loadedRes;
    }

    u8* const archiveRes = readPtr(self + 0x54u);
    u8* const outExists = existsBuf.ptr()->data();
    writeU8(outExists, 0u);
    if (archiveRes == nullptr) {
        u8* const fileDev = readPtr(outResult + 0x0cu);
        if (fileDev == nullptr) {
            return nullptr;
        }
        if (callU32(0x03097234u, fileDev, outExists, pathStr) == 0u) {
            return nullptr;
        }
        if (readU8(outExists) != 0u) {
            return nullptr;
        }
    } else {
        const u32 exists = vcallAt<u32>(archiveRes, 0x00u, 0x34u, pathStr, 0u);
        writeU8(outExists, (exists != 0u) ? 1u : 0u);
        if (readU8(outExists) != 0u) {
            return nullptr;
        }
    }

    callVoid(0x037fbff0u);
    return nullptr;
}

u8* getLinkedActorXLink03369d7c(const u8* self) {
    if (u8* const directActor = readPtr(self + 0x00u); directActor != nullptr) {
        return readPtr(directActor + 0x398u);
    }
    const u8* const handleSpec = readPtr(self + 0x04u);
    if (handleSpec == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    resolveActorHandle(handleSpec, handle, 0x102b5d9cu);
    u8* const xlink = callPtr(0x030e1328u, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return xlink;
}

void destroyEnvNode0366e2c0(u8* self, u32 freeFlag) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x08u, 0x1030272cu);
    if (u8* const child = readPtr(self + 0x2cu); child != nullptr) {
        vcallAt<void>(child, 0x0cu, 0x0cu, 3u);
        writePtr(self + 0x2cu, nullptr);
    }

    writeU8(self + 0x30u, 0u);
    u8* const slotA = readPtr(self + 0x34u);
    if (slotA != nullptr && readU32(slotA + 0x0cu) == readU32(self + 0x38u)) {
        releaseCheckedSlot(self + 0x34u, 0x1030257cu);
        writeU32(self + 0x38u, 0u);
        writePtr(self + 0x34u, nullptr);
    }

    callVoid(0x0366e244u, self);
    releaseCheckedSlot(self + 0x3cu, 0x10302594u);
    writeU8(self + 0x44u, 0u);
    if (u8* const handle = readPtr(self + 0x48u); handle != nullptr) {
        callVoid(0x03be1738u, handle);
        writePtr(self + 0x48u, nullptr);
    }

    callVoid(0x0329ef80u, self, 0u);
    if ((freeFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void dispatchActorEventMode03796ed8(u8* self) {
    const u8* const info = vcallAt<const u8*>(self, 0xe8u, 0x43cu);
    if (info == nullptr) {
        return;
    }

    const u32 mode = readU32(info + 0x04u);
    if (mode == 0u) {
        return;
    }
    if (mode < 5u) {
        if (mode == 1u) {
            callVoid(0x03796a98u, self);
        } else if (mode == 2u) {
            callVoid(0x03796b5cu, self);
        } else if (mode == 4u) {
            callVoid(0x03796cd4u, self, 0u);
        }
        return;
    }

    if (mode > 7u) {
        if (mode == 8u) {
            callVoid(0x0383e968u, self, guestPtr(0x1031a7f4u), 2u, 0u);
            return;
        }
        if (mode == 9u) {
            callVoid(0x0383e968u, self, guestPtr(0x1031a80cu), 2u, 0u);
            return;
        }
        if (mode != 0x0du) {
            return;
        }
    }
    callVoid(0x03796cd4u, self, 1u);
}

void syncSubActorHandle033ae870(u8* self) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    resolveActorHandle(self + 0x54cu, handle, 0x102ba314u);
    if (callU32(0x033ba768u, handle) != 0u) {
        if (callU32(0x033ba664u, handle) != 0u) {
            callVoid(0x033bc100u, handle, readU32(self + 0x330u));
            writeU8(self + 0x53eu, readU8(self + 0x53eu) | 2u);
            callVoid(0x031f9d70u, handle, 2u);
            return;
        }
        if (((readU8(self + 0x53eu) >> 1u) & 1u) != 0u) {
            callVoid(0x037aaa70u, self, 0u);
            writeU8(self + 0x53eu, readU8(self + 0x53eu) & 0xfdu);
        }
    }
    callVoid(0x031f9d70u, handle, 2u);
}

void prepareActorActionRequest0314aab4(u8* self, u8* outAccepted, const u8* reqInfo) {
    u8* const target = readPtr(reqInfo + 0x08u);
    u8* const rtti = getGuardedRtti(0x104902a4u, 0x10492654u, 0x102863a8u);
    if (target == nullptr || vcallAt<u32>(target, 0x00u, 0x0cu, rtti) == 0u) {
        return;
    }

    if (callU32(0x0314aa88u, target) == 0u || readPtr(reqInfo + 0x08u) == nullptr) {
        callVoid(0x03629570u, target + 0x68cu);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x30>> requestBuf{};
    u8* const req = requestBuf.ptr()->data();
    writeU8(req + 0x00u, 0u);
    writeU32(req + 0x04u, 1u);
    writeU32(req + 0x08u, 6u);
    writePtr(req + 0x0cu, self + 0x1c1874u);
    writePtr(req + 0x10u, target);
    writeU32(req + 0x14u, 0u);
    writePtr(req + 0x18u, self + 0x1c1884u);
    writeU32(req + 0x1cu, readU32(reqInfo + 0x04u));
    writeU32(req + 0x20u, 0u);
    writePtr(req + 0x24u, target + 0x68cu);
    initSafeString(req + 0x28u, kNullCharAddr);

    const u32 mode = (callU32(0x0314aa9cu, target) != 0u) ? 2u : 1u;
    writeU32(req + 0x04u, mode);
    callVoid(0x031fb278u, req);
    writeU8(outAccepted, 1u);
}

void updateSceneTickAndDispatch03415af8() {
    if (readGuestU32(0x1046f550u) != 0u || callU32(0x03414668u) == 0u ||
        callU32(0x03392524u) == 0u) {
        return;
    }

    callVoid(0x03392494u);
    if (u8* const mgr = readGuestPtr(0x1047b014u); mgr != nullptr) {
        u8* actor = callPtr(0x037d97e4u);
        u8* const rtti = getGuardedRtti(0x10486418u, 0x1048b628u, 0x102c11d4u);
        if (actor == nullptr || vcallAt<u32>(actor, 0x130u, 0x0cu, rtti) == 0u) {
            actor = nullptr;
        }
        if (actor != nullptr) {
            callVoid(0x035ee7a0u, mgr, actor);
        }
    }

    const u8* const coreData = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(kOsGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    const u8* slotPtr = coreData + 0x30u;
    if (slotIdx < 3u) {
        slotPtr += slotIdx * 4u;
    }

    u32 count = readU32(readPtr(slotPtr));
    if (count == 0u) {
        count = 1u;
    }
    const u64 rawBits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(count);
    const f32 elapsed = static_cast<f32>(std::bit_cast<f64>(rawBits) - readGuestF64(0x102c2428u)) *
                        readGuestF32(0x102c1dd4u);
    writeU32(readGuestPtr(0x1047e650u) + 0x324u, std::bit_cast<u32>(elapsed));

    callVoid(0x03392540u, 0u);
    callVoid(0x03a429c0u, readGuestPtr(0x1047e650u));
    callVoid(0x03392540u, 1u);
    callVoid(0x033924acu);
}

u8* resolveActorXLink031f8258(u8* self) {
    if (callU32(0x0378da88u, self + 0x08u) == 0u) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (readS32(self + 0x0cu) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x031f9d70u, handle, 2u);
        return nullptr;
    }

    const u32 hasHandle = resolveActorHandle(self + 0x08u, handle, 0x10295b2cu);
    if (hasHandle != 0u) {
        u8* const xlink = callPtr(0x030e1328u, handle);
        callVoid(0x031f9d70u, handle, 2u);
        return xlink;
    }

    callVoid(0x031f9d70u, handle, 2u);
    return nullptr;
}

void dumpArchiveDebugLog0378ffac(u8* unusedCtx, u8* target) {
    (void)unusedCtx;
    u8* const heap = callPtr(0x037d36acu);
    if (heap == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x04>> nothrowTag{};
    botw::GuestLocal<std::array<botw::be<u32>, 2>> prioPair{};
    botw::GuestLocal<std::array<u8, 0x08>> delegateBuf{};

    u8* const logStr = callPtr(0x0308e5c8u, 0x0cu, heap, nothrowTag.ptr()->data());
    if (logStr == nullptr) {
        writeGuestPtr(0x1047c24cu, nullptr);
        callVoid(0x02c33c40u, delegateBuf.ptr()->data(), 0x0378fd8cu);
    } else {
        u8* const textBuf = callPtr(0x0308e5b4u, 0x20000u, heap, 4u);
        if (textBuf != nullptr) {
            callVoid(0x04211384u, textBuf, 0x20000u);
        }

        u8* strObj = logStr;
        if (strObj == nullptr) {
            strObj = callPtr(0x0308e578u, 0x0cu);
        }
        if (strObj != nullptr) {
            u8* baseObj = strObj;
            if (baseObj == nullptr) {
                baseObj = callPtr(0x0308e578u, 0x08u);
            }
            if (baseObj != nullptr) {
                writePtr(baseObj + 0x00u, textBuf);
                writeU32(baseObj + 0x04u, kSafeStringVtblAddr);
            }
            writeU32(strObj + 0x08u, 0x20000u);
            writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
            callVoid(0x030b0fbcu, strObj);
        }

        writeU32(logStr + 0x04u, 0x102639a0u);
        writeU8(readPtr(logStr + 0x00u), readGuestU8(kNullCharAddr));
        writeGuestPtr(0x1047c24cu, logStr);
        callVoid(0x02c33c40u, delegateBuf.ptr()->data(), 0x0378fd8cu);
    }

    (*prioPair.ptr())[0] = 0x0fu;
    (*prioPair.ptr())[1] = 0x0fu;
    callVoid(0x0378fac4u, readGuestPtr(0x1047c244u), delegateBuf.ptr()->data(),
             &(*prioPair.ptr())[1]);
    callVoid(0x0378fdf8u, target, readGuestPtr(0x1047c24cu), heap);
    vcallAt<void>(heap, 0x0cu, 0x3cu, readGuestPtr(0x1047c24cu));
    writeGuestPtr(0x1047c24cu, nullptr);
}

void removeQueuedNode03155d50(u8* self, u8* node) {
    u8* const threadObj =
        callPtr(kOsGetThreadSpecificAddr, readU32(readGuestPtr(0x1046c920u) + 0x60u));
    const s32 prio = vcallAt<s32>(threadObj, 0x0cu, 0x64u);
    callVoid(0x030bcb9cu);

    if (prio >= 17 || (readS32(node + 0x1f4u) == 0 && readS32(node + 0x1f0u) == 0)) {
        return;
    }

    u8* const mutex = self + 0x1cu;
    callVoid(0x030bb668u, mutex);

    const u32 nodeOffset = readU32(self + 0x10u);
    botw::GuestLocal<botw::be<u32>> keyBuf{};
    s32 newCount = 0;

    if (readPtr(self + 0x80u) == node) {
        u8* const listHead = self + 0x04u;
        u8* const nextLink = readPtr(node + nodeOffset);
        u8* const nextNode = (nextLink != listHead) ? (nextLink - nodeOffset) : nullptr;
        writePtr(self + 0x80u, nextNode);
        if (nextNode == nullptr) {
            if (readS32(self + 0x0cu) > 0 && readPtr(listHead) != nullptr) {
                writePtr(self + 0x80u, readPtr(listHead) - nodeOffset);
            } else {
                writePtr(self + 0x80u, nullptr);
            }
        }
    }

    *keyBuf.ptr() = readU32(node + 0x50u);
    callVoid(0x03155d10u, self, keyBuf.ptr());
    callVoid(0x0308e808u, node + nodeOffset);
    newCount = readS32(self + 0x0cu) - 1;
    writeS32(self + 0x0cu, newCount);
    if (newCount == 0) {
        writePtr(self + 0x80u, nullptr);
    }

    callVoid(0x030bb69cu, mutex);
}

u32 checkActorActionReady03397414(const u8* handleSpec) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    resolveActorHandle(handleSpec, handle, 0x102b9304u);

    u32 ready = 0u;
    if (callU32(0x03393850u, handle) == 0u && callU32(0x0339395cu, handle) == 0u &&
        callU32(0x03393a68u, handle) == 0u && callU32(0x03394058u, handle) == 0u &&
        callU32(0x03394164u, handle) == 0u) {
        ready = 1u;
    }

    callVoid(0x031f9d70u, handle, 2u);
    return ready;
}

u32 processPendingActorMsg0312d884(u8* self) {
    if (callU32(0x037e7300u, self + 0x220u) == 0u) {
        return 2u;
    }

    callVoid(0x037e6bb0u, self + 0x220u, 0u);
    if (callU32(0x037e71a0u, self + 0x220u) != 0u) {
        u8* const mutex = readPtr(self + 0x2a0u) + 0x10u;
        callVoid(0x030bc4e8u, mutex);
        callVoid(0x031480a8u, readPtr(self + 0x2a0u), readU32(self + 0x250u));
        writeU32(self + 0x250u, 0xffffffffu);
        callVoid(0x030bc56cu, mutex);
        return 1u;
    }

    u8* msgObj = callPtr(0x037e61a8u, self + 0x220u);
    u8* const rtti = getGuardedRtti(0x10485eecu, 0x104868ecu, 0x10284608u);
    if (msgObj == nullptr || vcallAt<u32>(msgObj, 0x00u, 0x0cu, rtti) == 0u) {
        msgObj = nullptr;
    }

    u8* const mutex = readPtr(self + 0x2a0u) + 0x10u;
    callVoid(0x030bc4e8u, mutex);
    callVoid(0x0312b910u, self, 0u, readU32(msgObj + 0x04u), readU32(self + 0x250u),
             readU32(self + 0x11cu));
    callVoid(0x030bc56cu, mutex);
    return 0u;
}

void renderScenePass0397a0a4(u8* self, const u8* renderInfo) {
    vcallAt<void>(self, 0x0cu, 0xbcu);
    const u32 viewArg = readU32(renderInfo + 0x28u);

    u8* owner = nullptr;
    if (readPtr(self + 0x1a0u) == nullptr || readPtr(self + 0x1a8u) != nullptr) {
        owner = readPtr(self + 0x1acu);
    } else {
        owner = self;
    }
    if (owner != nullptr && readPtr(owner + 0x1a0u) != nullptr) {
        callVoid(0x03a7718cu, owner + 0x37cu, viewArg, 1u, 0u);
        callVoid(0x03aea874u, renderInfo, viewArg);
    }

    u8* const ctx = readGuestPtr(0x1047eb9cu);
    if (u8* const sub = readPtr(self + 0x368u); sub != nullptr) {
        const u8* const extra =
            (readPtr(self + 0x1a0u) == nullptr) ? readPtr(renderInfo + 0x0cu) : (self + 0x37cu);
        callVoid(0x0397b794u, sub, readU32(renderInfo + 0x28u), 1u, extra,
                 readU32(renderInfo + 0x20u));
    }

    u8* const subB = readPtr(self + 0x1a4u);
    if (subB != nullptr && readU8(subB + 0x6b8u) != 0u && readU8(subB + 0x6b9u) != 0u) {
        callVoid(0x03ac96c0u, subB, readU32(renderInfo + 0x28u), readPtr(renderInfo + 0x0cu),
                 readU32(renderInfo + 0x20u));
    }

    callVoid(kOsGetCoreIdAddr);
    if (callU32(0x03ac4e30u, ctx) != readU32(self + 0x994u)) {
        callVoid(0x03ac4eccu, ctx);
    }
    if (u8* const globalObj = readGuestPtr(0x1047e3f8u); globalObj != nullptr) {
        callVoid(0x03a0493cu, globalObj);
    }
}

u32 applyHorseMane0331671c(const u8* self, const u8* actorNameStr, u32 spawnInfo) {
    return applyHorseGear<0x032ef048u>(self, actorNameStr, spawnInfo);
}

u32 applyHorseReins03316b30(const u8* self, const u8* actorNameStr, u32 spawnInfo) {
    return applyHorseGear<0x032ef284u>(self, actorNameStr, spawnInfo);
}

u32 applyHorseSaddle03316dc4(const u8* self, const u8* actorNameStr, u32 spawnInfo) {
    return applyHorseGear<0x032ef4c0u>(self, actorNameStr, spawnInfo);
}

u32 checkActorTagGroup03395d00(u8* self) {
    static constexpr std::array<u32, 7> kTagHashes = {
        0xb0c9e79au, 0x9e8d2a01u, 0xdeb2c8bdu, 0x28a3a540u, 0x25cd2b4du, 0x21f1c37au, 0x09e9e131u,
    };

    u8* const tagMgr = readGuestPtr(0x1046ca84u);
    botw::GuestLocal<std::array<u8, 0x08>> keyBuf{};
    u8* const key = keyBuf.ptr()->data();
    callVoid(0x0396bd98u, key);

    if (tagMgr == nullptr) {
        return 0u;
    }

    vcallAt<void>(self, 0x04u, 0x1cu);
    if (callU32(0x0310e564u, tagMgr, key, readPtr(self + 0x00u), 1u) == 0u) {
        return 0u;
    }

    for (const u32 hash : kTagHashes) {
        if (callU32(0x0310e678u, tagMgr, key, hash) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

u8* createShaderProgramObj03984b04(u8* self, u8* archive, const u8* nameSafeStr, u8* heap) {
    writePtr(self + 0xbcu, archive);
    u8* const resData = readPtr(archive + 0x1cu);
    vcallAt<void>(nameSafeStr, 0x04u, 0x1cu);

    const s32 relOff = readS32(resData + 0x20u);
    const u8* const tablePtr = (relOff != 0) ? (resData + 0x20u + relOff) : nullptr;
    const u32 entryVal = callU32(0x03c06fd4u, tablePtr, readPtr(nameSafeStr + 0x00u));

    botw::GuestLocal<std::array<u8, 0x04>> heapLocalBuf{};
    botw::GuestLocal<std::array<u8, 0x14>> initArgBuf{};
    u8* const heapLocal = heapLocalBuf.ptr()->data();
    u8* const initArg = initArgBuf.ptr()->data();

    writePtr(heapLocal, (heap == nullptr) ? callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u)) : heap);
    u8* const rawMem = callPtr(0x03983fb0u, heapLocal, 0x104u, 0x20u);
    if (rawMem == nullptr) {
        return nullptr;
    }

    u8* const programObj = callPtr(0x03995094u, rawMem);
    callVoid(0x03996024u, initArg);
    writeU32(initArg + 0x04u, static_cast<u32>(readU8(self + 0x7eu)));
    writeU8(initArg + 0x11u, (readU8(self + 0x7cu) >> 2u) & 1u);
    writeU8(initArg + 0x10u, (readU8(self + 0x7cu) >> 1u) & 1u);
    writeU32(initArg + 0x00u, entryVal);

    if (callU32(0x03995638u, programObj, initArg, heap) != 0u &&
        callU32(0x03984958u, self, programObj, 1u, heap) != 0u) {
        return programObj;
    }
    return nullptr;
}

u8 isPlayerStateInactive02b5881c(const u8* self) {
    const u8* const player = readGuestPtr(0x10463f38u);
    if (player == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    resolveActorHandle(player + 0x34u, handle, 0x101af784u);
    const u8 active = callU8(0x02d3eb38u, handle);
    if (readU8(self + 0x1bdu) == 0u) {
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }
    callVoid(0x031f9d70u, handle, 2u);
    return static_cast<u8>(active ^ 1u);
}

u8* constructWorkerThread030df8c0(u8* self, u32 userArg, s32 arrayCap, u32 stackSize, u32 prio,
                                  const u8* nameStr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x108u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x030bbb3cu, self, nameStr, nullptr, prio, 0u, 0x7fffffffu, stackSize, 1u);
    writeU32(self + 0x9cu, 0u);
    writeU32(self + 0xa0u, userArg);
    writeU32(self + 0x98u, 0u);
    writeU32(self + 0x0cu, 0x1027d270u);

    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xacu, 0u);
    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0xb0u, 0u);

    writeU32(self + 0xb4u, 0u);
    writeU32(self + 0xb8u, 0u);
    writeU32(self + 0xbcu, 0u);
    writeU32(self + 0xc0u, 0u);

    writeU64(self + 0xc8u, callU64(kOsGetSystemTimeAddr));
    callVoid(0x030de8e4u, self + 0xd0u, 1u);

    if (arrayCap > 0) {
        u8* const heap = callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u));
        u8* const arr = vcallAt<u8*>(heap, 0x0cu, 0x34u, static_cast<u32>(arrayCap) << 2u, 4u);
        if (arr != nullptr) {
            writeU32(self + 0xb0u, 0u);
            writeU32(self + 0xacu, 0u);
            writePtr(self + 0xa4u, arr);
            writeS32(self + 0xa8u, arrayCap);
        }
    }

    callVoid(0x030deb24u, self + 0xd0u);
    return self;
}

void bindRigidBodyTarget02b6c710(u8* self, const u8* handleSpec, const u8* bodyName,
                                 const u8* val_4, const u8* val_5) {
    u8* const rigidBody = callPtr(0x02b6c4ecu, self, bodyName);
    if (rigidBody == nullptr || callU32(0x031983b0u, rigidBody) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (callU32(0x0378da88u, handleSpec) != 0u) {
        resolveActorHandle(handleSpec, handle, 0x101afe98u);
        if (callU32(0x030e6498u, handle, 0xffffffffu) == 0u) {
            callVoid(0x030e5bd4u, handle, rigidBody, val_4, val_5);
        }
    }

    callVoid(0x031f9d70u, handle, 2u);
}

void resetLinkedActorState02e32220(u8* self) {
    if (callU32(0x0378da88u, self + 0x2cu) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
        u8* const handle = handleBuf.ptr()->data();
        initZeroHandle(handle);

        resolveActorHandle(self + 0x2cu, handle, 0x1021310cu);
        callVoid(0x030e0c88u, handle, 0u);
        callVoid(0x031f9d70u, handle, 2u);
    }

    if (u8* const owner = readPtr(self + 0x28u); owner != nullptr) {
        botw::GuestLocal<botw::be<u32>> tagBuf{0x08000098u};
        callVoid(0x037d6ab8u, self + 0x110u, readU32(owner + 0x3d8u), tagBuf.ptr(), 0u, 1u);
    }
}

u32 queryPlayerStatus02b585bc() {
    const u8* const player = readGuestPtr(0x10463f38u);
    if (player == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    resolveActorHandle(player + 0x34u, handle, 0x101af784u);
    const u32 result = callU32(0x02d40264u, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

u8* getLinkedRigidBody02b74860(const u8* handleSpec, u32 slotIdx) {
    if (callU32(0x0378da88u, handleSpec) == 0u) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    resolveActorHandle(handleSpec, handle, 0x101afe98u);
    u8* const body = callPtr(0x030e2cb4u, handle, slotIdx);
    callVoid(0x031f9d70u, handle, 2u);
    return body;
}

void releaseLinkedActor02c0a0b0(u8* self) {
    writeU8(self + 0x101eu, 1u);
    if (u8* const mgr = callPtr(0x02e57cacu); mgr != nullptr) {
        callVoid(0x02e57de0u, mgr, self);
    }
    callVoid(0x03417d8cu, 0u);

    if (callU32(0x0378da88u, self + 0x544u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
        u8* const handle = handleBuf.ptr()->data();
        initZeroHandle(handle);

        resolveActorHandle(self + 0x544u, handle, 0x101bf638u);
        callVoid(0x030e0984u, handle, 0u);
        callVoid(0x031f9d70u, handle, 2u);
    }

    callVoid(0x0379b9c0u, self);
}

u32 checkSubActorLinked02d456c8(const u8* self, const u8* targetSpec) {
    if (callU32(0x02aeef88u, self) != 0u) {
        return 1u;
    }
    if (callU32(0x02b62774u) == 0u) {
        return 0u;
    }

    u8* const actor = readPtr(self + 0x08u);
    u8* const rtti = getGuardedRtti(0x10486320u, 0x10486324u, 0x101e3f68u);
    if (actor == nullptr || vcallAt<u32>(actor, 0xe8u, 0x0cu, rtti) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10>> linkBuf{};
    u8* const link = linkBuf.ptr()->data();
    callVoid(0x0378dca0u, link);
    if (callU32(0x02d37764u, actor, link) == 0u) {
        callVoid(0x0378da14u, link);
        return 0u;
    }

    u32 matched = 0u;
    if (callU32(0x0378da88u, targetSpec) != 0u && callU32(0x0378daccu, targetSpec, link) != 0u) {
        matched = 1u;
    }
    callVoid(0x0378da14u, link);
    return matched;
}

void updateScreenPauseState02f67a64(u8* self) {
    callVoid(0x02f65558u, self);
    callVoid(0x02f672b0u, self);
    callVoid(0x02f67508u, self);
    callVoid(0x02f676f4u, self);
    callVoid(0x02f6794cu, self);
    callVoid(0x02f66010u, self);

    if (callU32(0x030781b8u) == 0u || callU32(0x02fd2ec4u, 1u) != 0u ||
        callU32(0x03a3e880u, self) == 0u) {
        return;
    }

    const u8 ticks = readU8(self + 0x1fd4u);
    if (ticks < 0x14u) {
        writeU8(self + 0x1fd4u, static_cast<u8>(ticks + 1u));
        return;
    }

    callVoid(0x03080a14u, 0x33u, 0u);
    u8* const screenObj = getIndexedGlobalSlot(0x33u);
    u8* const rtti = getGuardedRtti(0x1049201cu, 0x10492018u, 0x1022f5d0u);
    if (screenObj != nullptr && vcallAt<u32>(screenObj, 0x0cu, 0x14u, rtti) != 0u &&
        callU32(0x03a3e4dcu, screenObj) != 0u) {
        callVoid(0x02fd3034u, screenObj, 1u);
    }
    writeU8(self + 0x1fd4u, 0u);
}

void updatePauseMenuBlur0307dafc() {
    if (callU32(0x03070ebcu) == 0u) {
        return;
    }

    u8* const screenObj = getIndexedGlobalSlot(0x2au);
    u8* const rtti = getGuardedRtti(0x10486710u, 0x104917f0u, 0x1025cca8u);
    if (screenObj == nullptr || vcallAt<u32>(screenObj, 0x0cu, 0x14u, rtti) == 0u) {
        return;
    }

    if (callU32(0x02ea95a8u, readGuestPtr(0x104698f8u), 1u) != 0u) {
        callVoid(0x02f6b0c4u, screenObj, 0u, readGuestF32(0x1025d394u));
        return;
    }
    if (callU32(0x0307d4e8u) != 0u) {
        callVoid(0x02f6b004u, screenObj, 3u, 0u);
        callVoid(0x02e8eb14u, readGuestPtr(0x104698d0u), 1u, 0u);
        return;
    }
    callVoid(0x02f6b004u, screenObj, 3u, 1u);
    callVoid(0x02e8ed94u, readGuestPtr(0x104698d0u), 1u, 1u, 0u, 1u);
}

u32 sendLinkedActorUiMsg02b38c4c(u8* self, const u8* handleSpec, u32 mode) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    resolveActorHandle(handleSpec, handle, 0x101ad868u);
    u8* const targetId = callPtr(0x030e0414u, handle);
    const u32 result = callU32(0x02b38bb0u, self, targetId, mode);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

void applyLinkedActorPos02b41b24(u8* self, const u8* handleSpec) {
    botw::GuestLocal<std::array<u8, 0x0c>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    initZeroHandle(handle);

    if (callU32(0x0378da88u, handleSpec) == 0u) {
        callVoid(0x031f9d70u, handle, 2u);
        return;
    }

    if (readS32(handleSpec + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x031f9d70u, handle, 2u);
        return;
    }

    const u32 hasHandle = resolveActorHandle(handleSpec, handle, 0x101adf98u);
    if (hasHandle != 0u) {
        u8* const pos = callPtr(0x030e3c50u, handle);
        callVoid(0x02b41a80u, self, pos);
    }
    callVoid(0x031f9d70u, handle, 2u);
}

void updateGameStateMode02c20b0c(u8* self) {
    u8* const mgr = readGuestPtr(0x1047b054u);
    const u32 mode = readU32(mgr + 0x78u);
    if (mode == 2u) {
        callVoid(0x02c209c8u, self);
    }
    if (callU32(0x035ff100u, mgr) == 0u) {
        return;
    }

    writeU8(self + 0x22au, (mode == 5u) ? 1u : 0u);
    callVoid(0x030bb668u, self + 0xccu);

    if (mode > 3u && mode < 8u) {
        writeU32(self + 0x2bcu, static_cast<u32>(readGuestU8(0x101c1230u + mode)));
    }
    if (readU32(readGuestPtr(0x10463ffcu) + 0x2654u) == 1u) {
        u8* const screenObj = getIndexedGlobalSlot(0x61u);
        u8* const rtti = getGuardedRtti(0x10490b18u, 0x10490b1cu, 0x101c0f8cu);
        if (screenObj != nullptr && vcallAt<u32>(screenObj, 0x0cu, 0x14u, rtti) != 0u) {
            callVoid(0x03a3fc14u, screenObj, 1u);
        }
    }

    callVoid(0x030bb69cu, self + 0xccu);
    callVoid(0x035ff120u, mgr);
    callVoid(0x02c204e0u, self, 4u);
}

u32 readLinkedActorPos02e5a258(const u8* handleSpec, u8* outVec) {
    return readLinkedActorVec3<0x030e3c50u>(handleSpec, outVec);
}

u32 readLinkedActorExtraVec02e5a564(const u8* handleSpec, u8* outVec) {
    return readLinkedActorVec3<0x030e4088u>(handleSpec, outVec);
}

void updatePaneItemLabel02f7cce8(u8* self, u32 slotIdx, s32 itemIdx, u32 visible) {
    u8* paneArr = self + 0x1b7cu;
    u8* const pane = (slotIdx < 3u) ? readPtr(paneArr + slotIdx * 4u) : readPtr(paneArr);
    if (pane != nullptr) {
        u8* const targetPane = (slotIdx < 3u) ? readPtr(paneArr + slotIdx * 4u) : readPtr(paneArr);
        vcallAt<void>(targetPane, 0x10u, 0x64u, visible);
    }

    if (visible == 0u || itemIdx == -1 || readPtr(self + 0x18u) == nullptr) {
        return;
    }

    u8* textBoxArr = self + 0x1b70u;
    u8* const textBox = (slotIdx < 3u) ? readPtr(textBoxArr + slotIdx * 4u) : readPtr(textBoxArr);
    if (textBox == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x08>> keySafeBuf{};
    botw::GuestLocal<std::array<u8, 0x08>> outStrBuf{};
    botw::GuestLocal<std::array<u8, 0x50>> fmtStrBuf{};
    u8* const keySafe = keySafeBuf.ptr()->data();
    u8* const outStr = outStrBuf.ptr()->data();
    u8* const fmtStr = fmtStrBuf.ptr()->data();

    callVoid(0x02f7df8cu, fmtStr, guestPtr(0x10232c78u), itemIdx);
    callVoid(0x03a38bf4u, outStr);
    callVoid(0x03082c70u, guestPtr(0x1053f3e4u), fmtStr, outStr);

    u8* const targetBox = (slotIdx < 3u) ? readPtr(textBoxArr + slotIdx * 4u) : readPtr(textBoxArr);
    initSafeString(keySafe, 0x10232c80u);
    callVoid(0x03082d88u, targetBox, keySafe, outStr);
}

} // namespace ksys

BOTW_EXPORT(0x03318364, &ksys::syncActorLinkHandle03318364);
BOTW_EXPORT(0x0362aee8, &ksys::cleanupEffectAndAudio0362aee8);
BOTW_EXPORT(0x037f6d6c, &ksys::tryLoadResourceFile037f6d6c);
BOTW_EXPORT(0x03369d7c, &ksys::getLinkedActorXLink03369d7c);
BOTW_EXPORT(0x0366e2c0, &ksys::destroyEnvNode0366e2c0);
BOTW_EXPORT(0x03796ed8, &ksys::dispatchActorEventMode03796ed8);
BOTW_EXPORT(0x033ae870, &ksys::syncSubActorHandle033ae870);
BOTW_EXPORT(0x0314aab4, &ksys::prepareActorActionRequest0314aab4);
BOTW_EXPORT(0x03415af8, &ksys::updateSceneTickAndDispatch03415af8);
BOTW_EXPORT(0x031f8258, &ksys::resolveActorXLink031f8258);
BOTW_EXPORT(0x0378ffac, &ksys::dumpArchiveDebugLog0378ffac);
BOTW_EXPORT(0x03155d50, &ksys::removeQueuedNode03155d50);
BOTW_EXPORT(0x03397414, &ksys::checkActorActionReady03397414);
BOTW_EXPORT(0x0312d884, &ksys::processPendingActorMsg0312d884);
BOTW_EXPORT(0x0397a0a4, &ksys::renderScenePass0397a0a4);
BOTW_EXPORT(0x0331671c, &ksys::applyHorseMane0331671c);
BOTW_EXPORT(0x03316b30, &ksys::applyHorseReins03316b30);
BOTW_EXPORT(0x03316dc4, &ksys::applyHorseSaddle03316dc4);
BOTW_EXPORT(0x03395d00, &ksys::checkActorTagGroup03395d00);
BOTW_EXPORT(0x03984b04, &ksys::createShaderProgramObj03984b04);
BOTW_EXPORT(0x02b5881c, &ksys::isPlayerStateInactive02b5881c);
BOTW_EXPORT(0x030df8c0, &ksys::constructWorkerThread030df8c0);
BOTW_EXPORT(0x02b6c710, &ksys::bindRigidBodyTarget02b6c710);
BOTW_EXPORT(0x02e32220, &ksys::resetLinkedActorState02e32220);
BOTW_EXPORT(0x02b585bc, &ksys::queryPlayerStatus02b585bc);
BOTW_EXPORT(0x02b74860, &ksys::getLinkedRigidBody02b74860);
BOTW_EXPORT(0x02c0a0b0, &ksys::releaseLinkedActor02c0a0b0);
BOTW_EXPORT(0x02d456c8, &ksys::checkSubActorLinked02d456c8);
BOTW_EXPORT(0x02f67a64, &ksys::updateScreenPauseState02f67a64);
BOTW_EXPORT(0x0307dafc, &ksys::updatePauseMenuBlur0307dafc);
BOTW_EXPORT(0x02b38c4c, &ksys::sendLinkedActorUiMsg02b38c4c);
BOTW_EXPORT(0x02b41b24, &ksys::applyLinkedActorPos02b41b24);
BOTW_EXPORT(0x02c20b0c, &ksys::updateGameStateMode02c20b0c);
BOTW_EXPORT(0x02e5a258, &ksys::readLinkedActorPos02e5a258);
BOTW_EXPORT(0x02e5a564, &ksys::readLinkedActorExtraVec02e5a564);
BOTW_EXPORT(0x02f7cce8, &ksys::updatePaneItemLabel02f7cce8);
