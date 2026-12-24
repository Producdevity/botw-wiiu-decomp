#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kOsTlsGetValueAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kGhsArrayConstructAddr = 0x0420cbd8u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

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

[[maybe_unused]] inline void initZeroPair(u8* pair) {
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
}

[[maybe_unused]] inline void initZeroTriple(u8* triple) {
    writeU32(triple + 0x04u, 0u);
    writeU32(triple + 0x00u, 0u);
    writeU32(triple + 0x08u, 0u);
}

[[maybe_unused]] inline void initSelfLinkedList(u8* node) {
    writePtr(node + 0x04u, node);
    writeU32(node + 0x08u, 0u);
    writePtr(node + 0x00u, node);
    writeU32(node + 0x0cu, 0xffffffffu);
}

[[maybe_unused]] inline void initFixedSafeString(u8* strObj, u32 bufSize, u32 innerVtbl,
                                                 u32 outerVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x08u, bufSize);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, innerVtbl);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, outerVtbl);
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

[[maybe_unused]] inline s32 resolveActorHandle(const u8* handleSpec, u8* handleBuf, u32 rttiAddr) {
    initZeroHandle(handleBuf);
    const s32 id = readS32(handleSpec + 0x04u);
    if (id == -1) {
        callVoid(0x031f9dc0u, handleBuf, nullptr);
        return 0;
    }
    u8* const lock = callPtr(0x0378d87cu, readPtr(handleSpec + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(handleSpec + 0x00u), id, readU8(handleSpec + 0x08u));
    s32 valid = 0;
    if (actor != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, rttiAddr);
        if (vcallAt<u32>(actor, 0xe8u, 0x0cu, rtti) == 0u) {
            actor = nullptr;
        }
        valid = callS32(0x031f9dc0u, handleBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return valid;
}

[[maybe_unused]] inline u32 queryActorHandleSimple(const u8* handleSpec, u32 rttiAddr,
                                                   u32 queryFnAddr) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandle(handleSpec, handleBuf.ptr()->data(), rttiAddr);
    const u32 result = callU32(queryFnAddr, handleBuf.ptr()->data());
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return result;
}

[[maybe_unused]] inline void dispatchActorHandleMessage(const u8* handleSpec, u32 fnAddr, u8* val_1,
                                                        u8* val_2) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    const s32 valid = resolveActorHandle(handleSpec, handleBuf.ptr()->data(), 0x102ae000u);
    if (valid != 0) {
        callVoid(0x032ef6fcu, handleBuf.ptr()->data(), 0u);
        callVoid(fnAddr, handleBuf.ptr()->data(), val_1, val_2);
    }
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
}

[[maybe_unused]] inline void releaseXlinkTrackIfMatched(u8* self, u32 trackOff, u32 idOff,
                                                        u32 labelAddr) {
    u8* const track = readPtr(self + trackOff);
    if (track != nullptr && readU32(track + 0x0cu) == readU32(self + idOff)) {
        u8* const logObj = readPtr(track + 0x10u);
        callVoid(0x03b9f470u, logObj, guestPtr(labelAddr), readPtr(readPtr(track + 0x14u)));
        u8* const trackAgain = readPtr(self + trackOff);
        callVoid(0x03ba12a8u, logObj, trackAgain, guestPtr(labelAddr),
                 readPtr(readPtr(trackAgain + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + trackOff), 0xffffffffu);
    }
}

[[maybe_unused]] inline void updateAabbBounds(u8* box, const u8* pt) {
    const f32 px = readF32(pt + 0x00u);
    const f32 py = readF32(pt + 0x04u);
    const f32 pz = readF32(pt + 0x08u);
    if (px < readF32(box + 0x00u)) {
        writeF32(box + 0x00u, px);
    }
    if (py < readF32(box + 0x04u)) {
        writeF32(box + 0x04u, py);
    }
    if (pz < readF32(box + 0x08u)) {
        writeF32(box + 0x08u, pz);
    }
    if (readF32(box + 0x0cu) < px) {
        writeF32(box + 0x0cu, px);
    }
    if (readF32(box + 0x10u) < py) {
        writeF32(box + 0x10u, py);
    }
    if (readF32(box + 0x14u) < pz) {
        writeF32(box + 0x14u, pz);
    }
}

[[maybe_unused]] inline void appendActionQueueEntry(u8* self, u8* entry) {
    if (entry != nullptr) {
        const s32 count = readS32(self + 0x460u);
        const s32 cap = readS32(self + 0x464u);
        if (count < cap) {
            writePtr(readPtr(self + 0x468u) + static_cast<u32>(count) * 4u, entry);
            writeS32(self + 0x460u, count + 1);
        }
    }
}

[[maybe_unused]] inline void dispatchSlotIfActive(u8* target, u8* param, u32 slotIdx) {
    if (target == nullptr) {
        return;
    }
    const u32 activeIdx = readU32(target + 0x3cu);
    const u8* const entries = target + 0x40u;
    const u8* const entry = (activeIdx < 2u) ? readPtr(entries + activeIdx * 4u) : readPtr(entries);
    if (entry != nullptr && readPtr(entry + 0x1cu) != nullptr) {
        u8* slotPtr = readPtr(entry + 0x1cu);
        if (slotIdx < readU32(entry + 0x18u)) {
            slotPtr += slotIdx * 4u;
        }
        if (readPtr(slotPtr) != nullptr) {
            callVoid(0x03b9fb60u, target, param, slotIdx);
        }
    }
}

[[maybe_unused]] inline void initEmbeddedResourceNode(u8* node, u32 strVtblInner, u32 strVtblOuter,
                                                      u32 subVtbl1C, u32 subVtbl4C, u32 val50,
                                                      u32 val54, u32 nodeVtbl1C, u32 nodeVtbl4C) {
    writeU32(node + 0x08u, 0u);
    writePtr(node + 0x0cu, node);
    writeU32(node + 0x00u, 0u);
    writeU32(node + 0x10u, 0u);
    callVoid(0x030a594cu, node + 0x10u);
    writeU32(node + 0x4cu, 0x1027a5dcu);
    writeU32(node + 0x1cu, 0x1027a614u);

    u8* const strObj = node + 0x20u;
    initFixedSafeString(strObj, 0x20u, strVtblInner, strVtblOuter);

    writeU32(node + 0x4cu, 0x1027a624u);
    writeU32(node + 0x1cu, 0x1027a664u);
    writeU32(node + 0x1cu, subVtbl1C);
    writeU32(node + 0x50u, val50);
    writeU32(node + 0x4cu, subVtbl4C);
    writeU32(node + 0x54u, val54);
    writeU32(node + 0x4cu, nodeVtbl4C);
    writeU32(node + 0x1cu, nodeVtbl1C);
}

[[maybe_unused]] inline u8* createParamObjWrapperCommon(u8* paramName, u8* heapParam,
                                                        u32 typeNameAddr, u32 vtbl20, u32 vtbl18C,
                                                        u32 vtbl220, u32 vtbl238) {
    u8* const heap = callPtr(0x037d36f8u, paramName);
    u32 prevHeap = 1u;
    if (heap != nullptr) {
        prevHeap = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), heap);
    }

    botw::GuestLocal<std::array<u8, 4>> allocOut;
    u8* const raw = callPtr(0x0308e5f8u, 0x27cu, heap, heapParam, allocOut.ptr()->data());
    u8* result = nullptr;
    if (raw != nullptr) {
        botw::GuestLocal<GuestSafeString> typeStr;
        typeStr->cstr = typeNameAddr;
        typeStr->vtbl = kSafeStringVtblAddr;
        callVoid(0x03ad3140u, raw, typeStr.ptr(), 0u);
        writeU32(raw + 0x190u, 0x1cu);
        writeU32(raw + 0x20u, 0x1030c550u);
        writeU32(raw + 0x18cu, 0x1030beb8u);
        initFixedSafeString(raw + 0x194u, 0x80u, 0x1030bd08u, 0x1030bd38u);

        callVoid(0x037e591cu, raw + 0x220u);
        writeU32(raw + 0x20u, vtbl20);
        writeU32(raw + 0x238u, vtbl238);
        writeU32(raw + 0x18cu, vtbl18C);
        writeU32(raw + 0x220u, vtbl220);

        callVoid(0x03ad4ed0u, raw + 0x240u);
        writeU32(raw + 0x258u, 0x1030c5c0u);
        callVoid(0x03acfe58u, raw + 0x25cu);
        writeU32(raw + 0x264u, 0x1030c238u);
        initZeroPair(raw + 0x26cu);
        initZeroPair(raw + 0x274u);
        result = raw + 0x220u;
    }

    if (prevHeap != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), guestPtr(prevHeap));
    }
    return result;
}

} // namespace

namespace ksys {

u32 registerAllSubSlots_03720438(u8* target, u8* config, u8* context) {
    struct Entry {
        u32 fnAddr;
        u32 slotId;
    };
    static constexpr std::array<Entry, 20> kSteps = {{
        {0x0373db28u, 0x01u}, {0x0373de98u, 0x17u}, {0x0373e208u, 0x02u}, {0x0373e578u, 0x07u},
        {0x0373e8e8u, 0x0bu}, {0x0373ec58u, 0x03u}, {0x0373efc8u, 0x04u}, {0x0373f338u, 0x05u},
        {0x0373f6a8u, 0x06u}, {0x0373fa18u, 0x0au}, {0x0373fd88u, 0x0cu}, {0x037400f8u, 0x0du},
        {0x03740468u, 0x11u}, {0x037407d8u, 0x12u}, {0x03740b48u, 0x13u}, {0x03740eb8u, 0x14u},
        {0x03741228u, 0x08u}, {0x03741598u, 0x15u}, {0x03741908u, 0x16u}, {0x03741c78u, 0x18u},
    }};
    botw::GuestLocal<botw::be<u32>> slotState(1u);
    for (const auto& step : kSteps) {
        if (callS32(step.fnAddr, target, config, slotState.ptr(), step.slotId, context) == 0) {
            return 0u;
        }
    }
    return 1u;
}

u32 evaluateTargetLock_033431d0(u8* self, u8* targetEntry, u32 hasLineOfSight) {
    if (callS32(0x0334311cu, self, targetEntry) != 0) {
        return 0u;
    }

    u32 result = 0u;
    if (readS32(self + 0x10u) == 4) {
        if (hasLineOfSight == 0u) {
            callVoid(0x03342168u, self, targetEntry, 5u);
            return 0u;
        }
        return 0u;
    }

    u8* const actorObj = readPtr(targetEntry + 0x04u);
    const u16 actorFlags = readU16(actorObj + 0xe6u);
    if (((actorFlags >> 4u) & 1u) != 0u) {
        callVoid(0x03342168u, self, targetEntry, 2u);
        return 0u;
    }

    u8* const subData = readPtr(targetEntry + 0x08u);
    if (((actorFlags >> 2u) & 1u) != 0u && readU8(actorObj + 0x158u) == 1u) {
        if (((readU32(subData + 0x34u) >> 27u) & 1u) == 0u || readU8(self + 0x11du) == 0u) {
            callVoid(0x03342168u, self, targetEntry, 2u);
            return 0u;
        }
    }

    writeU32(subData + 0x50u, readU32(readPtr(self + 0x1d0u)));
    callVoid(0x03357800u, subData, targetEntry + 0x70u);

    if (hasLineOfSight == 0u || (((readU32(subData + 0x34u) >> 6u) & 1u) != 0u &&
                                 readGuestF32(0x102b402cu) < readF32(targetEntry + 0x14u))) {
        callVoid(0x03342168u, self, targetEntry, 4u);
        return 0u;
    }

    if (readU8(self + 0x12du) == 0u) {
        const s32 hitKind = callS32(0x03342978u, self, targetEntry + 0x10u, targetEntry + 0x28u,
                                    readU8(targetEntry + 0x1fu));
        if (hitKind != 0) {
            const u32 subFlags = readU32(subData + 0x34u);
            if ((hitKind == 5 && readU8(self + 0x12cu) != 0u) ||
                (((subFlags >> 2u) & 1u) == 0u &&
                 (hitKind != 6 || ((subFlags >> 22u) & 1u) == 0u))) {
                callVoid(0x03342168u, self, targetEntry, static_cast<u32>(hitKind));
            } else {
                callVoid(0x03341228u, self, 4u, 1u);
                callVoid(0x03c6fe5cu, targetEntry + 0x70u, self + 0x20u);
                const f32 remainDist =
                    static_cast<f32>(readGuestF32(0x102b4030u) - readF32(subData + 0xa0u));
                callVoid(0x03713060u, remainDist, readPtr(readPtr(self + 0x00u) + 0x394u), 0x0fu,
                         0u);
                result = 1u;
                callVoid(0x03351788u, subData, 1u);
                if (((readU32(subData + 0x34u) >> 3u) & 1u) != 0u) {
                    callVoid(0x0344a830u, readPtr(targetEntry + 0x04u), 1u);
                }
            }
        }
    }
    return result;
}

u8* createParamObjWrapperA_0372a7e4(u8* unused, u8* paramName, u8* heapParam) {
    (void)unused;
    return createParamObjWrapperCommon(paramName, heapParam, 0x1030bc98u, 0x102f18f4u, 0x102f198cu,
                                       0x102f19acu, 0x102f199cu);
}

u8* createParamObjWrapperB_0372b65c(u8* unused, u8* paramName, u8* heapParam) {
    (void)unused;
    return createParamObjWrapperCommon(paramName, heapParam, 0x1030bca8u, 0x1033e7fcu, 0x1033e894u,
                                       0x1033e8b4u, 0x1033e8a4u);
}

u8* constructSoundSysCore_0378e548(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1144u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU8(self + 0x14u, 0u);
    writeU8(self + 0x15u, 7u);
    writeU8(self + 0x16u, 8u);
    writeU8(self + 0x17u, 0u);
    writeU32(self + 0x00u, 0x10319ce0u);
    callVoid(0x030bb49cu, self + 0x18u);

    initSelfLinkedList(self + 0x54u);
    initZeroPair(self + 0x64u);
    callVoid(0x04211384u, self + 0x6cu, 4u);
    writeU32(self + 0x6cu, 0u);
    initSelfLinkedList(self + 0x70u);

    callVoid(0x030bb49cu, self + 0x80u);
    callVoid(0x030bb49cu, self + 0xbcu);

    writeU32(self + 0xf8u, 0u);
    writeU32(self + 0xfcu, 0u);
    writeU32(self + 0x100u, 0u);
    writeU32(self + 0x104u, 0u);

    writeU8(self + 0x111u, 0u);
    writeU8(self + 0x113u, 0u);
    writeU8(self + 0x115u, 0u);
    writeU8(self + 0x117u, 0u);
    writeU32(self + 0x108u, 0u);
    writeU8(self + 0x116u, 0u);
    writeU32(self + 0x10cu, 0u);
    writeU8(self + 0x112u, 0u);
    writeU8(self + 0x114u, 0u);
    writeU8(self + 0x110u, 0u);
    writeU16(self + 0x118u, 0u);

    writeU32(self + 0x120u, 0u);
    writeU32(self + 0x124u, 0u);
    writeU32(self + 0x11cu, 0u);
    writeU32(self + 0x128u, 0u);

    callVoid(0x04211384u, self + 0x12cu, 0x1018u);
    callVoid(kGhsArrayConstructAddr, self + 0x12cu, 2u, 0x80cu, 0x03790bc0u);
    writeU32(self + 0x60u, 0xa4u);
    writeU32(self + 0x7cu, 0xacu);
    return self;
}

u8* constructResLoadTask_037e0714(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x13cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x037e591cu, self);
    writeU32(self + 0x00u, 0x1031eda8u);
    writeU32(self + 0x20u, 0x1031ee38u);
    writeU32(self + 0x18u, 0x1031ee28u);
    writeU8(self + 0x24u, 1u);

    initZeroTriple(self + 0x28u);
    writeU8(self + 0x25u, 0u);

    u8* const listNode = self + 0x34u;
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writePtr(listNode + 0x00u, listNode);

    callVoid(0x030bb588u, self + 0x40u, 0u, 2u);
    callVoid(0x030bb588u, self + 0x7cu, 0u, 2u);
    callVoid(0x030bb588u, self + 0xb8u, 0u, 2u);

    initSelfLinkedList(self + 0xf4u);
    initSelfLinkedList(self + 0x104u);

    u8* const subObj = self + 0x114u;
    callVoid(0x034fc358u, subObj);
    writePtr(subObj + 0x10u, self);
    writeU32(subObj + 0x0cu, 0x1031ee60u);

    writeU32(self + 0x128u, 0u);
    writeU32(self + 0x12cu, 0u);
    initZeroTriple(self + 0x130u);
    writeU32(self + 0x100u, 4u);
    writeU32(self + 0x110u, 8u);
    return self;
}

u8* constructMeshRenderEntry_03941884(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1a8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03999278u, self);
    writeU32(self + 0x8cu, 0u);
    writeU32(self + 0x74u, 0x1033f200u);
    writeU32(self + 0x90u, 0u);
    writeU32(self + 0x84u, 0u);
    writeU32(self + 0x88u, 0u);
    initZeroPair(self + 0x94u);
    initZeroPair(self + 0x9cu);
    writeU32(self + 0xa4u, 0u);
    initZeroPair(self + 0xa8u);
    writeU32(self + 0xb0u, 0u);
    writeU32(self + 0xb4u, 0u);
    initZeroPair(self + 0xb8u);
    initZeroPair(self + 0xc0u);

    initSelfLinkedList(self + 0xc8u);
    callVoid(kGhsArrayConstructAddr, self + 0xd8u, 3u, 0x2cu, 0x03a83618u);
    callVoid(0x03a83618u, self + 0x15cu);

    writeU32(self + 0x188u, 0u);
    writeU32(self + 0x18cu, 0u);
    writeU32(self + 0x190u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x194u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x198u, readGuestU32(0x10549dd8u));
    writeU32(self + 0x19cu, 0u);
    writeU32(self + 0x1a0u, 0u);
    writeU8(self + 0x1a4u, 0u);
    writeU32(self + 0xd4u, 0x11b4u);
    writeU8(self + 0x1a4u, static_cast<u8>(readU8(self + 0x1a4u) | 9u));
    return self;
}

u8* constructActorPhysicsState_033be59c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xf8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102bb884u);
    initZeroPair(self + 0x04u);
    initZeroPair(self + 0x0cu);
    initZeroPair(self + 0x14u);
    initZeroPair(self + 0x1cu);

    u8* const entryA = self + 0x24u;
    callVoid(0x037e5ec0u, entryA);
    writeU32(entryA + 0x30u, 0u);
    initZeroPair(entryA + 0x34u);
    writeU32(entryA + 0x40u, 0xffffffffu);
    writeU32(entryA + 0x3cu, 0xffffffffu);

    u8* const entryB = self + 0x68u;
    callVoid(0x037e5ec0u, entryB);
    initZeroPair(entryB + 0x30u);
    writeU32(entryB + 0x38u, 0xffffffffu);

    writeU32(self + 0xa4u, 0u);
    writeU32(self + 0xa8u, 0u);
    writeU32(self + 0xacu, 0u);

    const u32 defaultFloat = readGuestU32(0x102bb6f0u);
    writeU32(self + 0xd4u, 0xffffffffu);
    writeU32(self + 0xd0u, 0xffffffffu);
    writeU32(self + 0xe0u, defaultFloat);
    writeU32(self + 0xe4u, defaultFloat);
    writeU32(self + 0xc8u, 0xffffffffu);
    writeU32(self + 0xb4u, 0xffffffffu);
    writeU32(self + 0xc0u, 0xffffffffu);
    writeU32(self + 0xccu, 0xffffffffu);
    writeU32(self + 0xb8u, 0xffffffffu);
    writeU32(self + 0xc4u, 0xffffffffu);
    writeU32(self + 0xb0u, 0u);
    writeU32(self + 0xbcu, 0xffffffffu);
    writeU32(self + 0xd8u, 0xffffffffu);
    writeU32(self + 0xe8u, 0xffffffffu);
    writeU32(self + 0xdcu, readGuestU32(0x102bb2e4u));

    if (toGuestAddr(self) + 0xecu == 0u) {
        callPtr(0x0308e578u, 0x0cu);
    }
    return self;
}

u8* constructActorRefStrings_031ef76c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xf0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0xecu, 0x10294dbcu);
    initZeroPair(self + 0x00u);
    initZeroPair(self + 0x08u);
    initFixedSafeString(self + 0x14u, 0x40u, 0x10294944u, 0x10294974u);
    initFixedSafeString(self + 0x60u, 0x80u, 0x102949acu, 0x102949dcu);
    writeU8(self + 0x10u, 0u);
    return self;
}

u8* constructCameraParamObj_0363b3dc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x118u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03670ef0u, self);
    writeU32(self + 0x0cu, 0x102ff150u);
    writeU32(self + 0x08u, 0x102ff160u);

    static constexpr std::array<u32, 8> kParamOffsets = {
        0x20u, 0x30u, 0x40u, 0x50u, 0x60u, 0x70u, 0x84u, 0x94u,
    };
    for (const u32 off : kParamOffsets) {
        u8* const param = self + off;
        callVoid(0x03acfe58u, param);
        writeU32(param + 0x08u, 0x102feeb8u);
    }

    callVoid(0x03ad4ed0u, self + 0xa4u);
    writeU32(self + 0xbcu, 0x102fef48u);

    if (toGuestAddr(self) + 0xf4u == 0u) {
        callPtr(0x0308e578u, 8u);
    }
    if (toGuestAddr(self) + 0xfcu == 0u) {
        callPtr(0x0308e578u, 8u);
    }

    callVoid(0x0363b05cu, self);
    callVoid(0x0363b13cu);
    return self;
}

u8* constructSoundSeqList_038a0bf0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x88u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1032f9e4u);
    initZeroTriple(self + 0x04u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x10u, 0u);
    initZeroTriple(self + 0x18u);
    initZeroTriple(self + 0x24u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x30u, 0u);
    initFixedSafeString(self + 0x38u, 0x40u, 0x1032f954u, 0x1032f984u);
    writeU32(self + 0x84u, 0u);
    return self;
}

void dispatchEffectChannel_03829598(u8* self, u8* param, u32 slotIdx) {
    dispatchSlotIfActive(readPtr(self + 0x40u), param, slotIdx);
    dispatchSlotIfActive(readPtr(self + 0x44u), param, slotIdx);
}

u8* constructPhysicsShapeBox_03452964(u8* self, u8* shapeSpec) {
    if (self == nullptr) {
        const u8* const tls = callPtr(kOsTlsGetValueAddr, guestPtr(0x1045cc14u));
        u8* const alloc = readPtr(readPtr(tls) + 0x2cu);
        self = vcallAt<u8*>(alloc, 0x00u, 0x14u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x04211384u, self, 8u);
    writeU32(self + 0x00u, 0x103fe8a4u);
    writeU32(self + 0x04u, 0xffff0001u);

    writePtr(self + 0x08u, shapeSpec);
    writeU32(self + 0x00u, 0x102c800cu);
    writeU32(self + 0x0cu, readGuestU32(0x102c7fb0u));

    if (toGuestAddr(self) + 0x10u == 0u) {
        callPtr(0x0308e578u, 0x0cu);
    }
    if (toGuestAddr(self) + 0x1cu == 0u) {
        callPtr(0x0308e578u, 0x0cu);
    }

    writeU8(self + 0x28u, 0u);
    const u32 zx = readGuestU32(0x10549dd0u);
    const u32 zy = readGuestU32(0x10549dd4u);
    const u32 zz = readGuestU32(0x10549dd8u);
    for (u32 off = 0x2cu; off <= 0x44u; off += 0x0cu) {
        writeU32(self + off + 0x00u, zx);
        writeU32(self + off + 0x04u, zy);
        writeU32(self + off + 0x08u, zz);
    }
    return self;
}

void sendActorMessageA_0331687c(const u8* self, u8* msgType, u8* msgArg) {
    dispatchActorHandleMessage(self + 0x10u, 0x032ef048u, msgType, msgArg);
}

void sendActorMessageB_03316f24(const u8* self, u8* msgType, u8* msgArg) {
    dispatchActorHandleMessage(self + 0x10u, 0x032ef4c0u, msgType, msgArg);
}

u32 sendActorMessageRet_0339c384(u8* msgArg, const u8* handleSpec) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandle(handleSpec, handleBuf.ptr()->data(), 0x102b9304u);
    const u32 result = callU32(0x030e1d1cu, handleBuf.ptr()->data(), msgArg);
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return result;
}

u32 requestGlobalResource_03592c7c(const u8* self, u8* outRes, u8* resName, u8* resExt,
                                   u8* loadArg) {
    u8* ext = resExt;
    if (ext == nullptr) {
        ext = readPtr(self + 0x0cu);
    }

    botw::GuestLocal<std::array<u8, 0x58>> reqBuf;
    u8* const req = reqBuf.ptr()->data();
    callVoid(0x037e5bfcu, req);
    writeU32(req + 0x50u, 0u);
    callVoid(0x030b0cb8u, req + 0x48u, resName);
    writeU8(req + 0x16u, 1u);
    writePtr(req + 0x20u, loadArg);
    writePtr(req + 0x50u, ext);

    u8* const res = callPtr(0x037f0eb8u, readGuestPtr(0x1047c3c8u), req);
    getGuardedRtti(0x10485eecu, 0x104868ecu, 0x102e6bb4u);
    if (res == nullptr || vcallAt<s32>(res, 0x00u, 0x0cu) == 0) {
        callVoid(0x037e5be8u, req, 0u);
        return 0u;
    }

    writePtr(outRes, res);
    callVoid(0x037e5be8u, req, 0u);
    return 1u;
}

void resetActorLinkSubState_033ad3d0(u8* self) {
    if (callS32(0x0378da88u, self + 0x54cu) != 0 && callS32(0x0378da88u, self + 0x540u) != 0) {
        writeU8(self + 0x5d8u, 0u);
        const u8* const actor = callPtr(0x0378de50u, self + 0x540u, 0u, 0u);
        getGuardedRtti(0x10485cd8u, 0x10485cdcu, 0x102ba314u);
        if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu) != 0 &&
            readU8(actor + 0x54u) == 2u) {
            callVoid(0x0378a24cu, self, 0u);
        }
    }

    writeU16(self + 0x53cu, 0u);
    const u32 initVal = readGuestU32(0x102ba334u);
    writeU8(self + 0x53eu, 0u);
    writeU32(self + 0x608u, initVal);
    writeU32(self + 0x610u, initVal);
    writeU32(self + 0x60cu, initVal);
    writeU32(self + 0x618u, initVal);
    writeU8(self + 0x61cu, 0u);
    writeU32(self + 0x614u, initVal);
}

void loadNamedResourceForNode_03593fb8(const u8* self, u8* mgr, u8* arg, u8* targetNode) {
    botw::GuestLocal<std::array<u8, 0x58>> reqBuf;
    u8* const req = reqBuf.ptr()->data();
    callVoid(0x037e5bfcu, req);

    botw::GuestLocal<botw::be<u32>> outMode(0u);
    botw::GuestLocal<GuestSafeString> defaultName;
    defaultName->cstr = 0x102e7100u;
    defaultName->vtbl = kSafeStringVtblAddr;

    callVoid(0x030b0cb8u, req + 0x08u, defaultName.ptr());
    writeU32(req + 0x38u, readU32(self + 0x10u));
    writeU32(req + 0x20u, 0x80u);
    writeU8(req + 0x1au, 0u);
    writePtr(req + 0x3cu, arg);

    u8* const res = callPtr(0x037e6210u, mgr, targetNode, req, outMode.ptr());
    getGuardedRtti(0x10486c60u, 0x10495410u, 0x102e6c6cu);
    if (res != nullptr && vcallAt<s32>(res, 0x00u, 0x0cu) != 0 &&
        static_cast<u32>(*outMode) == 4u) {
        callVoid(0x03592204u, res, targetNode);
    }
    callVoid(0x037e5be8u, req, 0u);
}

void destroyAudioEmitterNode_03916534(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    u8* const child = readPtr(self + 0x30u);
    writeU32(self + 0x08u, 0x10339018u);
    if (child != nullptr) {
        vcallAt<void>(child, 0x0cu, 0x0cu, 3u);
        writeU32(self + 0x30u, 0u);
    }

    releaseXlinkTrackIfMatched(self, 0x38u, 0x3cu, 0x10338e94u);

    u8* const globalAudio = readGuestPtr(0x1046d7acu);
    if (globalAudio != nullptr) {
        callVoid(0x03323e10u, readGuestF32(0x10338eacu), globalAudio, readPtr(self + 0x2cu) + 0x04u,
                 readU32(self + 0x34u));
    }

    callVoid(0x0329ef80u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 appendCommandWord_03255e44(u8* self, u8* cmdHeader, u8* valueObj) {
    if (readU32(cmdHeader + 0x08u) == 0u) {
        writeU32(cmdHeader + 0x08u, readU32(self + 0x928u));
    }
    if (callS32(0x0325d580u, self, valueObj) == 0) {
        return 0u;
    }

    botw::GuestLocal<botw::be<u32>> wordBuf(vcallAt<u32>(valueObj, 0x00u, 0x8cu));
    const u32 curOff = readU32(self + 0x928u);
    const u8 useAltBuf = readU8(self + 0x938u);
    const u32 cap = (useAltBuf == 0u) ? readU32(self + 0x924u) : readU32(self + 0x940u);
    if (curOff + 4u >= cap) {
        return 0u;
    }

    u8* const dstBase = (useAltBuf == 0u) ? readPtr(self + 0x920u) : readPtr(self + 0x93cu);
    callVoid(kOsBlockMoveAddr, dstBase + curOff, wordBuf.ptr(), 4u, 0u);
    writeU32(self + 0x928u, readU32(self + 0x928u) + 4u);
    return 1u;
}

u32 queryActorStatusA_03396390(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03393850u);
}

u32 queryActorStatusB_033969b8(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03393a68u);
}

u32 queryActorStatusC_03397248(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x0339713cu);
}

u32 queryActorStatusD_03397b64(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x033979fcu);
}

u32 queryActorStatusE_03397f74(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03397f50u);
}

u32 queryActorStatusF_0339822c(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03394164u);
}

u32 queryActorStatusG_03398658(const u8* handleSpec) {
    return queryActorHandleSimple(handleSpec, 0x102b9304u, 0x03398558u);
}

u32 queryLinkedActorStateA_033ad638(const u8* self) {
    return queryActorHandleSimple(self + 0x54cu, 0x102ba314u, 0x033bbaecu);
}

u32 queryLinkedActorStateB_033ad870(const u8* self) {
    return queryActorHandleSimple(self + 0x54cu, 0x102ba314u, 0x033bbbf0u);
}

s32 unloadOrCheckResource_037f5bb4(u8* self, u8* param) {
    u8* const res = readPtr(self + 0x20u);
    if (res == nullptr) {
        return 0;
    }

    getGuardedRtti(0x10485f08u, 0x1048b0d8u, 0x10320160u);
    if (vcallAt<s32>(res, 0x00u, 0x0cu) == 0) {
        writeU32(self + 0x0cu, 0x0eu);
        return 1;
    }

    if (param != nullptr) {
        callVoid(0x037e5990u, res, param);
    }
    const s32 status = callS32(0x037e59f4u, res, param);
    writeU32(self + 0x0cu, (status != 0) ? 0x0eu : 0x0fu);
    return status;
}

void initVertexStreamBuffers_035a1d20(u8* self, s32 count, u8* heap) {
    writeS32(self + 0x94u, count);
    if (count > 0) {
        u8* allocHeap = heap;
        if (allocHeap == nullptr) {
            allocHeap = callPtr(0x030aa1acu, readGuestPtr(0x1046c8b0u));
        }
        u8* const buf = vcallAt<u8*>(allocHeap, 0x0cu, 0x34u, static_cast<u32>(count) << 4u, 4u);
        if (buf != nullptr) {
            writePtr(self + 0x9cu, buf);
            writeS32(self + 0x98u, count);
        }
    }

    callVoid(0x03a837f4u, self + 0x3cu, 1u, heap);
    callVoid(0x03a83d34u, self + 0x3cu, 6u, 1u, 0u, 1u);
    callVoid(0x03a83958u, self + 0x3cu, heap, 2u, 1u);

    callVoid(0x03a837f4u, self + 0x68u, 1u, heap);
    callVoid(0x03a83d34u, self + 0x68u, 6u, readU32(self + 0x94u), 0u, 1u);
    callVoid(0x03a83958u, self + 0x68u, heap, 2u, 1u);
}

void syncPhysicsColliderFromRes_034cd27c(u8* unused, u8* resHandle) {
    (void)unused;
    if (callS32(0x037e5f50u, resHandle) == 0) {
        return;
    }
    if (callS32(0x037e7300u, resHandle) != 0) {
        callVoid(0x037e6bb0u, resHandle, 0u);
    }

    u8* const res = callPtr(0x037e61a8u, resHandle);
    getGuardedRtti(0x10493cfcu, 0x10493d00u, 0x102ccf68u);
    if (res != nullptr && vcallAt<s32>(res, 0x00u, 0x0cu) != 0) {
        u8* const collider = readPtr(res + 0x24u);
        if (collider != nullptr && callS32(0x03485c18u, collider) != 0) {
            callVoid(0x03485f68u, collider);
            return;
        }
    }
    callVoid(0x037e5f68u, resHandle);
}

} // namespace ksys

BOTW_EXPORT(0x03720438, &ksys::registerAllSubSlots_03720438);
BOTW_EXPORT(0x033431d0, &ksys::evaluateTargetLock_033431d0);
BOTW_EXPORT(0x0372a7e4, &ksys::createParamObjWrapperA_0372a7e4);
BOTW_EXPORT(0x0372b65c, &ksys::createParamObjWrapperB_0372b65c);
BOTW_EXPORT(0x0378e548, &ksys::constructSoundSysCore_0378e548);
BOTW_EXPORT(0x037e0714, &ksys::constructResLoadTask_037e0714);
BOTW_EXPORT(0x03941884, &ksys::constructMeshRenderEntry_03941884);
BOTW_EXPORT(0x033be59c, &ksys::constructActorPhysicsState_033be59c);
BOTW_EXPORT(0x031ef76c, &ksys::constructActorRefStrings_031ef76c);
BOTW_EXPORT(0x0363b3dc, &ksys::constructCameraParamObj_0363b3dc);
BOTW_EXPORT(0x038a0bf0, &ksys::constructSoundSeqList_038a0bf0);
BOTW_EXPORT(0x03829598, &ksys::dispatchEffectChannel_03829598);
BOTW_EXPORT(0x03452964, &ksys::constructPhysicsShapeBox_03452964);
BOTW_EXPORT(0x0331687c, &ksys::sendActorMessageA_0331687c);
BOTW_EXPORT(0x03316f24, &ksys::sendActorMessageB_03316f24);
BOTW_EXPORT(0x0339c384, &ksys::sendActorMessageRet_0339c384);
BOTW_EXPORT(0x03592c7c, &ksys::requestGlobalResource_03592c7c);
BOTW_EXPORT(0x033ad3d0, &ksys::resetActorLinkSubState_033ad3d0);
BOTW_EXPORT(0x03593fb8, &ksys::loadNamedResourceForNode_03593fb8);
BOTW_EXPORT(0x03916534, &ksys::destroyAudioEmitterNode_03916534);
BOTW_EXPORT(0x03255e44, &ksys::appendCommandWord_03255e44);
BOTW_EXPORT(0x03396390, &ksys::queryActorStatusA_03396390);
BOTW_EXPORT(0x033969b8, &ksys::queryActorStatusB_033969b8);
BOTW_EXPORT(0x03397248, &ksys::queryActorStatusC_03397248);
BOTW_EXPORT(0x03397b64, &ksys::queryActorStatusD_03397b64);
BOTW_EXPORT(0x03397f74, &ksys::queryActorStatusE_03397f74);
BOTW_EXPORT(0x0339822c, &ksys::queryActorStatusF_0339822c);
BOTW_EXPORT(0x03398658, &ksys::queryActorStatusG_03398658);
BOTW_EXPORT(0x033ad638, &ksys::queryLinkedActorStateA_033ad638);
BOTW_EXPORT(0x033ad870, &ksys::queryLinkedActorStateB_033ad870);
BOTW_EXPORT(0x037f5bb4, &ksys::unloadOrCheckResource_037f5bb4);
BOTW_EXPORT(0x035a1d20, &ksys::initVertexStreamBuffers_035a1d20);
BOTW_EXPORT(0x034cd27c, &ksys::syncPhysicsColliderFromRes_034cd27c);
