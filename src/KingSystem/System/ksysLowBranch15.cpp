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

[[maybe_unused]] constexpr u32 kGx2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kOsGetTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kOsGetThreadSpecificAddr = 0x040050c0u;
[[maybe_unused]] constexpr u32 kMemsetAddr = 0x040052a8u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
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

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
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

[[maybe_unused]] inline void writeS64(u8* p, s64 v) { *reinterpret_cast<botw::be<s64>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline s64 callS64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ll;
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

[[maybe_unused]] inline void initListHead(u8* head) {
    writePtr(head + 0x04u, head);
    writeU32(head + 0x08u, 0u);
    writePtr(head + 0x00u, head);
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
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

[[maybe_unused]] inline void initDelegateSlot(u8* slot, u8* owner, u32 baseVtbl, u32 fnAddr,
                                              u32 finalVtbl) {
    writePtr(slot + 0x04u, owner);
    writeU32(slot + 0x00u, baseVtbl);
    writeU16(slot + 0x08u, 0u);
    writeU16(slot + 0x0au, 0xffffu);
    writeU32(slot + 0x0cu, fnAddr);
    writeU32(slot + 0x00u, finalVtbl);
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline u32 quantizeGridCoord(f32 coord, f32 cellSize, f64 biasDouble,
                                              f32 zeroThresh) {
    const f32 scaled = coord / cellSize;
    u32 truncated = static_cast<u32>(ppcFctiwz(static_cast<f64>(scaled)));
    const u64 bits =
        (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(truncated ^ 0x80000000u);
    const f32 roundTrip = static_cast<f32>(std::bit_cast<f64>(bits) - biasDouble);
    if (roundTrip != scaled && scaled < zeroThresh) {
        truncated -= 1u;
    }
    return truncated;
}

[[maybe_unused]] inline const u8* resolveRelOffset(const u8* fieldPtr) {
    const s32 rel = readS32(fieldPtr);
    return rel != 0 ? (fieldPtr + rel) : nullptr;
}

struct GdtFieldSpec {
    u32 callAddr;
    u32 fieldOffset;
    u32 nameAddr;
};

[[maybe_unused]] inline bool readGdtFieldGroup(u8* self, u32 tablePtrOffset, u32 index,
                                               const GdtFieldSpec* specs, size_t count) {
    bool allOk = true;
    botw::GuestLocal<std::array<u8, 8>> keyStr{};
    for (size_t i = 0; i < count; ++i) {
        initSafeString(keyStr.ptr()->data(), specs[i].nameAddr);
        u8* const gdtMgr = readGuestPtr(0x1046d5b0u);
        const u32 ok = callU32(specs[i].callAddr, readPtr(readPtr(gdtMgr + tablePtrOffset)),
                               self + specs[i].fieldOffset, keyStr.ptr()->data(), index,
                               readU8(gdtMgr + 0x714u), 1u);
        if (ok != 1u) {
            allOk = false;
        }
    }
    return allOk;
}

[[maybe_unused]] inline void initShaderParamNodeBody(u8* mem, u32 ctorNameAddr, u32 vtbl20,
                                                     u32 vtbl18c, u32 innerStrVtbl,
                                                     u32 outerStrVtbl) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeString(nameStr.ptr()->data(), ctorNameAddr);
    callVoid(0x03ad3140u, mem, nameStr.ptr()->data(), 0u);
    writeU32(mem + 0x190u, 0x1cu);
    writeU32(mem + 0x20u, vtbl20);
    writeU32(mem + 0x18cu, vtbl18c);
    initFixedSafeString(mem + 0x194u, 0x80u, innerStrVtbl, outerStrVtbl);
}

[[maybe_unused]] inline void initAglParamWithNode(u8* paramObj, u32 paramVtbl, u32 nameAddr,
                                                  u32 descAddr, u32 typeAddr, u8* paramOwner) {
    callVoid(0x03acfe58u, paramObj);
    writeU32(paramObj + 0x08u, paramVtbl);
    botw::GuestLocal<std::array<u8, 24>> strs{};
    u8* const s = strs.ptr()->data();
    initSafeString(s + 0x00u, nameAddr);
    initSafeString(s + 0x08u, descAddr);
    initSafeString(s + 0x10u, typeAddr);
    callVoid(0x03acfdfcu, paramObj, s + 0x00u, s + 0x08u, s + 0x10u, paramOwner);
}

[[maybe_unused]] inline void initAglParamSameNameDesc(u8* paramObj, u32 paramVtbl, u32 nameAddr,
                                                      u32 typeAddr, u8* paramOwner) {
    callVoid(0x03acfe58u, paramObj);
    writeU32(paramObj + 0x08u, paramVtbl);
    botw::GuestLocal<std::array<u8, 16>> strs{};
    u8* const s = strs.ptr()->data();
    initSafeString(s + 0x00u, nameAddr);
    initSafeString(s + 0x08u, typeAddr);
    callVoid(0x03acfdfcu, paramObj, s + 0x00u, s + 0x00u, s + 0x08u, paramOwner);
}

[[maybe_unused]] inline u8* resolveIndexedEntry(u8* basePtr, u32 count, u32 idx, u32 stride) {
    return (idx < count) ? (basePtr + idx * stride) : basePtr;
}

[[maybe_unused]] inline void sleepWorkerMs(u64 timerFreq) {
    const s64 ticks = callS64(0x04211df0u, static_cast<s64>(timerFreq * 500ull), 1000ll);
    botw::GuestLocal<botw::be<s64>> ticksBuf(ticks);
    callVoid(0x030bc01cu, ticksBuf.ptr());
}

[[maybe_unused]] inline bool checkFlagBySplitId(u8* gdtMgr, u8* outFlag, u32 flagId,
                                                u32 tablePtrOffset) {
    const u32 modeBits = readU32(gdtMgr + 0x730u);
    if (((modeBits >> 0xfu) & 1u) != 1u && flagId != 0xffffffffu) {
        callVoid(0x0320f994u, readPtr(readPtr(gdtMgr + tablePtrOffset)), outFlag, flagId,
                 readU8(gdtMgr + 0x704u + (tablePtrOffset - 0x700u)));
        return true;
    }
    if ((flagId >> 0x18u) == readU32(gdtMgr + 0x740u)) {
        callVoid(0x0320f994u, readPtr(readPtr(gdtMgr + tablePtrOffset)), outFlag,
                 flagId & 0xffffffu, readU8(gdtMgr + 0x704u + (tablePtrOffset - 0x700u)));
        return true;
    }
    return false;
}

[[maybe_unused]] inline void resetXLinkEffectSlot(u8* slotObj, u32 strAddr) {
    u8* const inst = readPtr(slotObj + 0x10u);
    u8* const userPtr = readPtr(slotObj + 0x14u);
    callVoid(0x03b9f470u, inst, guestPtr(strAddr), readU32(userPtr));
    callVoid(0x03ba12a8u, inst, slotObj, guestPtr(strAddr), readU32(userPtr));
    callVoid(0x03b95524u, slotObj);
}

[[maybe_unused]] inline void updateStageFlagSlot(u8* gdtMgr, u32 val, u32 flagId) {
    const u32 modeBits = readU32(gdtMgr + 0x730u);
    if (((modeBits >> 0xfu) & 1u) != 1u && flagId != 0xffffffffu) {
        if (readU8(gdtMgr + 0x706u) == 0u) {
            if (callU32(0x03210a70u, readPtr(readPtr(gdtMgr + 0x6fcu)), val, flagId,
                        readU8(gdtMgr + 0x704u), 0u) != 0u &&
                readU8(gdtMgr + 0x705u) != 0u) {
                callVoid(0x03210a70u, readPtr(readPtr(gdtMgr + 0x700u)), val, flagId,
                         readU8(gdtMgr + 0x704u), 0u);
            }
        }
        return;
    }
    if ((flagId >> 0x18u) == readU32(gdtMgr + 0x740u) && readU8(gdtMgr + 0x706u) == 0u) {
        const u32 maskedId = flagId & 0xffffffu;
        if (callU32(0x03210a70u, readPtr(readPtr(gdtMgr + 0x6fcu)), val, maskedId,
                    readU8(gdtMgr + 0x704u), 0u) != 0u &&
            readU8(gdtMgr + 0x705u) != 0u) {
            callVoid(0x03210a70u, readPtr(readPtr(gdtMgr + 0x700u)), val, maskedId,
                     readU8(gdtMgr + 0x704u), 0u);
        }
    }
}

[[maybe_unused]] inline void bindShaderParamSlot(u8* shaderProg, u32 slotIndex, u8* drawCtx,
                                                 const u8* srcData) {
    u8* slotPtr = readPtr(shaderProg + 0x34u);
    if (slotIndex < readU32(shaderProg + 0x30u)) {
        slotPtr += slotIndex * 0x0cu;
    }
    if (readS32(slotPtr) != -1) {
        callVoid(0x03a788f8u, slotPtr, drawCtx, 4u, srcData);
    }
}

} // namespace

namespace ksys {

bool checkAllParamsGroupA0330e498(u8* self, u32 index) {
    static constexpr std::array<GdtFieldSpec, 11> kSpecs = {{
        {0x0320ffc0u, 0x00u, 0x102ae32cu},
        {0x0320fed8u, 0x18u, 0x102ae368u},
        {0x0320fe64u, 0x1cu, 0x102ae398u},
        {0x0320fe64u, 0x20u, 0x102ae3b0u},
        {0x0320ffc0u, 0x04u, 0x102ae3c4u},
        {0x0320ffc0u, 0x08u, 0x102ae340u},
        {0x0320ffc0u, 0x0cu, 0x102ae3d8u},
        {0x0320ffc0u, 0x10u, 0x102ae3f0u},
        {0x0320ffc0u, 0x14u, 0x102ae314u},
        {0x0320fe64u, 0x24u, 0x102ae380u},
        {0x0320fe64u, 0x28u, 0x102ae354u},
    }};
    return readGdtFieldGroup(self, 0x70cu, index, kSpecs.data(), kSpecs.size());
}

bool checkAllParamsGroupB0330f160(u8* self, u32 index) {
    static constexpr std::array<GdtFieldSpec, 11> kSpecs = {{
        {0x0320ffc0u, 0x00u, 0x102ae5c4u},
        {0x0320fed8u, 0x18u, 0x102ae600u},
        {0x0320fe64u, 0x1cu, 0x102ae630u},
        {0x0320fe64u, 0x20u, 0x102ae648u},
        {0x0320ffc0u, 0x04u, 0x102ae65cu},
        {0x0320ffc0u, 0x08u, 0x102ae5d8u},
        {0x0320ffc0u, 0x0cu, 0x102ae670u},
        {0x0320ffc0u, 0x10u, 0x102ae688u},
        {0x0320ffc0u, 0x14u, 0x102ae5acu},
        {0x0320fe64u, 0x24u, 0x102ae618u},
        {0x0320fe64u, 0x28u, 0x102ae5ecu},
    }};
    return readGdtFieldGroup(self, 0x710u, index, kSpecs.data(), kSpecs.size());
}

u32 queryGridCellFlag035b9548(u8* self, u8* outFlag, const u8* pos) {
    u8* const lockObj = self + 0x04u;
    callVoid(0x030bb668u, lockObj);

    const f32 cellSize = readGuestF32(0x102e9584u);
    const f64 biasDouble = readGuestF64(0x102e9318u);
    const f32 zeroThresh = readGuestF32(0x102e9310u);

    const f32 scaledX = readF32(pos + 0x00u) / cellSize;
    const u32 gridX = quantizeGridCoord(readF32(pos + 0x00u), cellSize, biasDouble, zeroThresh);
    const f32 scaledZ = readF32(pos + 0x04u) / cellSize;
    const u32 gridZ = quantizeGridCoord(readF32(pos + 0x04u), cellSize, biasDouble, zeroThresh);

    s32 localX = static_cast<s32>(gridX - readU32(self + 0xdf88u)) + 0x17;
    if (localX < 0) {
        localX = 0;
    } else if (localX > 0x2e) {
        localX = 0x2e;
    }
    const s32 baseRow = readS32(self + 0xdf84u);

    s32 localZ = static_cast<s32>(gridZ - readU32(self + 0xdf8cu)) + 0x17;
    s32 rowIdx = 0;
    if (localZ < 0) {
        rowIdx = baseRow % 0x2f;
    } else {
        if (localZ > 0x2e) {
            localZ = 0x2e;
        }
        rowIdx = (localZ + baseRow) % 0x2f;
    }
    const s32 colIdx = (localX + readS32(self + 0xdf80u)) % 0x2f;
    u8* const cell = self + 0x1068u + rowIdx * 0x468 + colIdx * 0x18;
    const u32 cellFlags = readU32(cell + 0x08u);

    if ((cellFlags & 1u) == 0u || ((cellFlags >> 2u) & 1u) != 1u) {
        callVoid(0x030bb69cu, lockObj);
        return 0u;
    }

    const u64 bitsX =
        (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(gridX ^ 0x80000000u);
    const u64 bitsZ =
        (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(gridZ ^ 0x80000000u);
    const f32 fracX = scaledX - static_cast<f32>(std::bit_cast<f64>(bitsX) - biasDouble);
    const f32 fracZ = scaledZ - static_cast<f32>(std::bit_cast<f64>(bitsZ) - biasDouble);

    const s32 subX = ppcFctiwz(static_cast<f64>(fracX * cellSize));
    const s32 subZ = ppcFctiwz(static_cast<f64>(fracZ * cellSize));
    s32 subIdx = subX + subZ * 3;
    const u16 mask = readU16(readPtr(cell + 0x0cu) + 0x10u);
    if (subIdx < 0) {
        writeU8(outFlag, (mask & 1u) != 0u ? 1u : 0u);
    } else {
        if (subIdx > 8) {
            subIdx = 8;
        }
        const u32 bit = (1u << (static_cast<u32>(subIdx) & 0x3fu)) & 0xffffu;
        writeU8(outFlag, (static_cast<u32>(mask) & bit) != 0u ? 1u : 0u);
    }

    callVoid(0x030bb69cu, lockObj);
    return 1u;
}

u8* constructLensFlareParamObj0397bbf4(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x224u)) == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 8>> baseNameStr{};
    initSafeString(baseNameStr.ptr()->data(), 0x10348f44u);
    callVoid(0x03ad3140u, self, baseNameStr.ptr()->data(), 0u);
    writeU32(self + 0x20u, 0x103491e8u);
    writeU32(self + 0x18cu, 0x10349250u);

    u8* const paramOwner = self + 0x190u;
    callVoid(0x03ad4ed0u, paramOwner);

    u8* const paramBool = self + 0x1acu;
    initAglParamWithNode(paramBool, 0x103489e4u, 0x10348f54u, 0x10348f5cu, 0x103487d1u, paramOwner);
    writeU8(paramBool + 0x0cu, 0u);

    u8* const paramInt = self + 0x1bcu;
    callVoid(0x03acfe58u, paramInt);
    writeU32(paramInt + 0x08u, 0x10348a74u);

    writeU8(self + 0x1e0u, 0u);
    writeU32(self + 0x1d8u, 0u);
    writeU32(self + 0x1dcu, 1u);

    u8* const paramFloatA = self + 0x1e4u;
    initAglParamWithNode(paramFloatA, 0x10348b04u, 0x10348fa0u, 0x10348facu, 0x103487d4u,
                         paramOwner);
    writeU32(paramFloatA + 0x0cu, readGuestU32(0x10348f3cu));

    u8* const paramColor = self + 0x1f4u;
    callVoid(0x03acfe58u, paramColor);
    writeU32(paramColor + 0x08u, 0x10348c24u);
    const u32 whiteRgb = readGuestU32(0x1027b338u);
    writeU32(paramColor + 0x0cu, whiteRgb);
    writeU32(paramColor + 0x10u, whiteRgb);
    writeU32(paramColor + 0x14u, whiteRgb);
    writeU32(paramColor + 0x18u, readGuestU32(0x1027b334u));
    {
        botw::GuestLocal<std::array<u8, 24>> strs{};
        u8* const s = strs.ptr()->data();
        initSafeString(s + 0x00u, 0x10348f4cu);
        initSafeString(s + 0x08u, 0x10348fc4u);
        initSafeString(s + 0x10u, 0x103487d6u);
        callVoid(0x03acfdfcu, paramColor, s + 0x00u, s + 0x08u, s + 0x10u, paramOwner);
    }
    writeU32(paramColor + 0x0cu, readGuestU32(0x1054a51cu));
    writeU32(paramColor + 0x10u, readGuestU32(0x1054a520u));
    writeU32(paramColor + 0x14u, readGuestU32(0x1054a524u));
    writeU32(paramColor + 0x18u, readGuestU32(0x1054a528u));

    u8* const paramFloatB = self + 0x210u;
    initAglParamWithNode(paramFloatB, 0x10348b04u, 0x10348fd0u, 0x10348f6cu, 0x103487d4u,
                         paramOwner);
    writeU32(paramFloatB + 0x0cu, readGuestU32(0x10348f40u));

    const f32 dist = readF32(self + 0x21cu);
    writeF32(self + 0x220u, dist * dist);

    botw::GuestLocal<std::array<u8, 8>> regStr{};
    initSafeString(regStr.ptr()->data(), 0x10348f64u);
    callVoid(0x03ad425cu, self, paramOwner, regStr.ptr()->data());
    return self;
}

u8* constructDebugParamGroup03758130(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x70u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x1030e3ccu);
    u8* const paramOwner = self + 0x04u;
    callVoid(0x03ad4ed0u, paramOwner);
    writeU32(self + 0x1cu, 0x1030f0b8u);
    writeU32(self + 0x00u, 0x1030e7c4u);

    for (u32 off = 0x20u; off <= 0x60u; off += 0x10u) {
        callVoid(0x03acfe58u, self + off);
        writeU32(self + off + 0x08u, 0x1030ef08u);
    }

    struct DebugFloatSpec {
        u32 off;
        u32 nameAddr;
        u32 defaultAddr;
    };
    static constexpr std::array<DebugFloatSpec, 5> kDebugFloats = {{
        {0x20u, 0x10312380u, 0x1030ffecu},
        {0x30u, 0x10312390u, 0x10312360u},
        {0x40u, 0x10312374u, 0x10312364u},
        {0x50u, 0x1031239cu, 0x10312368u},
        {0x60u, 0x103123acu, 0x1031236cu},
    }};
    for (const auto& spec : kDebugFloats) {
        botw::GuestLocal<std::array<u8, 24>> strs{};
        u8* const s = strs.ptr()->data();
        initSafeString(s + 0x00u, spec.nameAddr);
        initSafeString(s + 0x08u, 0x10312370u);
        initSafeString(s + 0x10u, 0x1030e2e6u);
        callVoid(0x03acfdfcu, self + spec.off, s + 0x00u, s + 0x08u, s + 0x10u, paramOwner);
        writeU32(self + spec.off + 0x0cu, readGuestU32(spec.defaultAddr));
    }
    return self;
}

u8* constructWorldWeatherCtrl03688eac(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x29e8u)) == nullptr) {
        return nullptr;
    }

    static constexpr std::array<u32, 7> kLayerOffsets = {
        0x0000u, 0x046cu, 0x08d8u, 0x161cu, 0x1a88u, 0x1ef4u, 0x2360u,
    };
    for (size_t i = 0; i < 3; ++i) {
        const u32 off = kLayerOffsets[i];
        callVoid(0x04211384u, self + off, 0x46cu);
        callVoid(0x03683084u, self + off);
        callVoid(0x0367d028u, self + off + 0x18u);
    }
    callVoid(0x0420cc28u, self + 0xd44u, 2u, 0x46cu, 0x03693554u, 0u);
    for (size_t i = 3; i < kLayerOffsets.size(); ++i) {
        const u32 off = kLayerOffsets[i];
        callVoid(0x04211384u, self + off, 0x46cu);
        callVoid(0x03683084u, self + off);
        callVoid(0x0367d028u, self + off + 0x18u);
    }

    writeU32(self + 0x27ccu, readGuestU32(0x10549dd0u));
    writeU32(self + 0x27d0u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x27d4u, readGuestU32(0x10549dd8u));

    const f32 fillVal = readGuestF32(0x103041f4u);
    writeF32(self + 0x27d8u, fillVal);
    writeF32(self + 0x27e0u, fillVal);
    writeF32(self + 0x27dcu, fillVal);

    writeU32(self + 0x27e4u, 0u);
    writeU32(self + 0x27f0u, 0u);
    writeU32(self + 0x27ecu, 0u);
    writeU32(self + 0x27e8u, 0u);

    callVoid(0x04211384u, self + 0x27f4u, 0x4cu);
    callVoid(0x04211384u, self + 0x2840u, 0x98u);
    callVoid(0x04211384u, self + 0x28d8u, 0x98u);

    writeU32(self + 0x2970u, 0u);
    initZeroPair(self + 0x2974u);
    initZeroPair(self + 0x297cu);
    initZeroPair(self + 0x2984u);

    callVoid(0x04211384u, self + 0x298cu, 8u);
    writeU32(self + 0x2994u, 0u);
    callVoid(0x030bb49cu, self + 0x2998u);
    writeU64(self + 0x29d8u, callU64(kOsGetTimeAddr));
    writeU32(self + 0x29e0u, 0u);

    writeU8(self + 0x298cu, 0u);
    writeU8(self + 0x298eu, 0u);
    writeU8(self + 0x2991u, 0xffu);
    writeU8(self + 0x2993u, 0xffu);
    writeU8(self + 0x298fu, 0u);
    writeU8(self + 0x2992u, 0xffu);
    writeU8(self + 0x298du, 0x13u);
    writeU8(self + 0x2990u, 0xffu);
    return self;
}

u8* constructEnvEffectParamObj0397c9a8(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x74u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x03ad4ed0u, self);
    writeU32(self + 0x18u, 0x103492a8u);

    struct IntParamSpec {
        u32 off;
        u32 nameAddr;
        u32 initVal;
    };
    static constexpr std::array<IntParamSpec, 4> kIntParams = {{
        {0x1cu, 0x103490d4u, 0u},
        {0x2cu, 0x103490dcu, 0u},
        {0x3cu, 0x1034910cu, 0u},
        {0x4cu, 0x103490ecu, 0x1bu},
    }};
    for (const auto& spec : kIntParams) {
        u8* const paramObj = self + spec.off;
        initAglParamSameNameDesc(paramObj, 0x10348a74u, spec.nameAddr, 0x103487d2u, self);
        writeU32(paramObj + 0x0cu, spec.initVal);
    }

    u8* const strParam = self + 0x5cu;
    initAglParamSameNameDesc(strParam, 0x10348cb4u, 0x10349100u, 0x103487d7u, self);
    writeU32(strParam + 0x0cu, 0u);
    writeU8(strParam + 0x14u, 0u);
    writeU32(strParam + 0x10u, 0u);
    writeU32(strParam + 0x08u, 0x10348d44u);
    return self;
}

void dispatchStateTransition03370114(u8* self, u8* stateObj, u8* context) {
    u32 state = readU32(stateObj + 0x7cu);
    if (state == 3u) {
        if (readU32(stateObj + 0x78u) == 3u) {
            state = 5u;
        }
    } else if (state == 4u && ((readU8(stateObj + 0x9cu) >> 4u) & 1u) == 0u) {
        state = 3u;
    }

    if (state > 4u) {
        if (state == 5u || state == 8u) {
            callVoid(0x0336f988u, self, stateObj, context, guestPtr(0x102b6a90u));
            callVoid(0x03370090u, self, stateObj);
            return;
        }
        if (state == 9u) {
            callVoid(0x0336f8acu, self, stateObj, readPtr(self + 0x08u), guestPtr(0x102b6a90u));
            callVoid(0x0336f988u, self, stateObj);
            return;
        }
        return;
    }

    if (state == 1u) {
        callVoid(0x0336f8acu, self, stateObj, readPtr(self + 0x08u), guestPtr(0x102b6a84u));
        return;
    }
    if (state != 3u) {
        return;
    }

    u32 bitIdx = 2u;
    const u32 prevState = readU32(stateObj + 0x78u);
    if (prevState == 5u || prevState == 8u) {
        bitIdx = 3u;
    }
    const u8 bitMask = static_cast<u8>(1u << bitIdx);
    u8 flags = readU8(self + 0xb8u);
    if ((flags & bitMask) == 0u) {
        callVoid(0x0336f8acu, self, stateObj, readPtr(self + 0x08u), guestPtr(0x102b6a90u));
        callVoid(0x0336f964u, self, stateObj);
        flags = readU8(self + 0xb8u);
    }
    writeU8(self + 0xb8u, static_cast<u8>(flags | bitMask));
}

void processWorkerCommand038deb94(u8* self, u32 command) {
    bool isInvoke = false;
    if (command == 0x66696e6cu) {
        if (callU32(0x038de810u, self) != 0u) {
            writeU8(self + 0x98u, 0u);
            sleepWorkerMs(readGuestU64(0x1054ab18u));
            return;
        }
    } else if (command == 0x696e6974u) {
        if (callU32(0x038de6e4u, self) != 0u) {
            writeU8(self + 0x98u, 1u);
            const u64 now = callU64(kOsGetTimeAddr);
            const u64 timerFreq = readGuestU64(0x1054ab18u);
            const s64 diff = static_cast<s64>(now - readU64(self + 0xa0u));
            const s64 elapsed = callS64(0x04211df0u, diff, static_cast<s64>(timerFreq));
            if (elapsed > 300ll) {
                callVoid(0x038de8ecu, self, self + 0xb4u);
                writeU64(self + 0xa0u, callU64(kOsGetTimeAddr));
            }
            sleepWorkerMs(timerFreq);
            return;
        }
    } else if (command == 0x696e766bu) {
        isInvoke = true;
    }

    if (readU8(self + 0x98u) == 0u) {
        sleepWorkerMs(readGuestU64(0x1054ab18u));
        return;
    }

    const u64 now = callU64(kOsGetTimeAddr);
    const u64 timerFreq = readGuestU64(0x1054ab18u);
    const s64 diff = static_cast<s64>(now - readU64(self + 0xa0u));
    const s64 elapsed = callS64(0x04211df0u, diff, static_cast<s64>(timerFreq));
    if (elapsed > 300ll || isInvoke) {
        callVoid(0x038de8ecu, self, self + 0xb4u);
        writeU64(self + 0xa0u, callU64(kOsGetTimeAddr));
    }
    sleepWorkerMs(timerFreq);
}

void initTimeZoneState03661870(u8* self) {
    writeU8(self + 0x12bu, 0u);
    writeU8(self + 0x12cu, 0xffu);
    const u32 valA = readGuestU32(0x10301844u);
    const u32 valB = readGuestU32(0x10301848u);
    writeU32(self + 0xa4u, valA);
    writeU8(self + 0x129u, 0u);
    writeU8(self + 0x12au, 0u);
    writeU32(self + 0xacu, valB);

    callVoid(0x03660e8cu, self);

    u8* const gdtMgr = readGuestPtr(0x1046d5b0u);
    const u32 flagA = readU32(self + 0xc8u);
    if (flagA != 0xffffffffu) {
        checkFlagBySplitId(gdtMgr, self + 0x12du, flagA, 0x700u);
        if (readU8(self + 0x12du) == 0u) {
            const u32 flagB = readU32(self + 0xccu);
            checkFlagBySplitId(readGuestPtr(0x1046d5b0u), self + 0x12du, flagB, 0x700u);
        }
    }

    const u32 flagC = readU32(self + 0xd0u);
    if (flagC != 0xffffffffu) {
        checkFlagBySplitId(readGuestPtr(0x1046d5b0u), self + 0x12eu, flagC, 0x700u);
    }

    callVoid(0x0365e14cu, self + 0x80u);
    writeU8(self + 0x130u, 0u);
}

u8* createGenericParamNode03725f60(u8* unusedCtx, u8* nameArg, u8* heapArg) {
    (void)unusedCtx;
    u8* const resolvedName = callPtr(0x037d36f8u, nameArg);
    u32 prevHeap = 1u;
    if (resolvedName != nullptr) {
        prevHeap = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), resolvedName);
    }

    botw::GuestLocal<std::array<u8, 4>> allocInfo{};
    u8* const mem = callPtr(0x0308e5f8u, 0x244u, resolvedName, heapArg, allocInfo.ptr()->data());
    u8* result = nullptr;
    if (mem != nullptr) {
        initShaderParamNodeBody(mem, 0x1030c14cu, 0x1030c550u, 0x1030beb8u, 0x1030bd08u,
                                0x1030bd38u);
        callVoid(0x037e591cu, mem + 0x220u);
        writeU32(mem + 0x18cu, 0x10339d1cu);
        writeU32(mem + 0x20u, 0x10339c8cu);
        result = mem + 0x220u;
        writeU32(mem + 0x220u, 0x10339d3cu);
        writeU32(mem + 0x238u, 0x10339d2cu);
        writeU32(mem + 0x240u, 0u);
    }

    if (prevHeap != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), prevHeap);
    }
    return result;
}

u8* createPhysicsParamNode03724230(u8* unusedCtx, u8* nameArg, u8* heapArg) {
    (void)unusedCtx;
    u8* const resolvedName = callPtr(0x037d36f8u, nameArg);
    u32 prevHeap = 1u;
    if (resolvedName != nullptr) {
        prevHeap = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), resolvedName);
    }

    botw::GuestLocal<std::array<u8, 4>> allocInfo{};
    u8* const mem = callPtr(0x0308e5f8u, 0x324u, resolvedName, heapArg, allocInfo.ptr()->data());
    u8* result = nullptr;
    if (mem != nullptr) {
        initShaderParamNodeBody(mem, 0x1030bc74u, 0x1030c550u, 0x1030beb8u, 0x1030bd08u,
                                0x1030bd38u);
        callVoid(0x037e591cu, mem + 0x220u);
        writeU32(mem + 0x238u, 0x10318a4cu);
        writeU32(mem + 0x20u, 0x103189a4u);
        writeU32(mem + 0x18cu, 0x10318a3cu);
        result = mem + 0x220u;
        writeU32(result, 0x10318a5cu);
        callVoid(0x034c89e4u, mem + 0x240u);
    }

    if (prevHeap != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), prevHeap);
    }
    return result;
}

void finalizeArchiveSection038e26a4(u8* self, u8* header) {
    constexpr u32 kOuterMagic = 0xad000d1eu;
    constexpr u32 kInnerMagic = 0xd15ab1edu;

    if (header == nullptr || readU32(header) != kOuterMagic) {
        callVoid(0x038e0780u, self, self + 0x2ff4u);
        callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
    }

    callVoid(0x038e2204u, self, header);
    callVoid(0x038e1004u, self, header);

    const s32 nextOff = readS32(header + 0x08u);
    u8* nextHdr = (nextOff != 0) ? (header + nextOff) : nullptr;
    if (nextHdr == nullptr) {
        callVoid(0x038e0780u, self, self + 0x2ff4u);
        callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
        if (readU32(nextHdr) == kInnerMagic) {
            callVoid(0x038e2204u, self, nextHdr);
            callVoid(0x038e2528u, self, header);
            header = nextHdr;
        }
    } else {
        const u32 nextMagic = readU32(nextHdr);
        if (nextMagic != kOuterMagic) {
            if (nextMagic != kInnerMagic) {
                callVoid(0x038e0780u, self, self + 0x2ff4u);
                callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
            }
            if (readU32(nextHdr) == kInnerMagic) {
                callVoid(0x038e2204u, self, nextHdr);
                callVoid(0x038e2528u, self, header);
                header = nextHdr;
            }
        }
    }

    const s32 childOff = readS32(header + 0x04u);
    u8* const childHdr = (childOff != 0) ? (header + childOff) : nullptr;
    if (childHdr == nullptr) {
        callVoid(0x038e0780u, self, self + 0x2ff4u);
        callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
        if (readU32(childHdr) == kInnerMagic) {
            callVoid(0x038e2204u, self, childHdr);
            callVoid(0x038e2528u, self, childHdr);
        }
    } else {
        const u32 childMagic = readU32(childHdr);
        if (childMagic != kOuterMagic) {
            if (childMagic != kInnerMagic) {
                callVoid(0x038e0780u, self, self + 0x2ff4u);
                callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
            }
            if (readU32(childHdr) == kInnerMagic) {
                callVoid(0x038e2204u, self, childHdr);
                callVoid(0x038e2528u, self, childHdr);
            }
        }
    }

    if (readU32(header) != kInnerMagic) {
        callVoid(0x038e0780u, self, self + 0x2ff4u);
        callVoid(0x038e0b44u, self, self + 0x2ff4u, 1u);
    }
    callVoid(0x038e1620u, self, header);
}

u8* constructMapDataBuffer03149694(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x6bcu)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x10286464u);
    initFixedSafeString(self + 0x04u, 0x40u, 0x10286320u, 0x10286350u);
    callVoid(0x037e5ec0u, self + 0x50u);
    writeU32(self + 0x80u, 0u);
    callVoid(0x04211384u, self + 0x84u, 0x600u);
    callVoid(0x0420cbd8u, self + 0x84u, 0x20u, 0x30u, 0x037dda70u);

    writeU8(self + 0x68au, 0u);
    writeU8(self + 0x68bu, 0u);
    writeU16(self + 0x684u, 0u);
    writeU16(self + 0x688u, 0u);
    writeU16(self + 0x686u, 0u);

    callVoid(0x036293f8u, self + 0x68cu);
    writeU32(self + 0x6a8u, 0u);
    if (self + 0x6acu == nullptr) {
        callVoid(0x0308e578u, 8u);
    }
    if (self + 0x6b4u == nullptr) {
        callVoid(0x0308e578u, 8u);
    }

    const u32 valA = readGuestU32(0x10549db0u);
    const u32 valB = readGuestU32(0x10549db4u);
    writeU32(self + 0x6b4u, valA);
    writeU32(self + 0x6acu, valA);
    writeU32(self + 0x6b8u, valB);
    writeU32(self + 0x6b0u, valB);
    return self;
}

u8* constructTaskHandle037b5750(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x98u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x94u, 0x1031b570u);
    initListHead(self + 0x18u);
    writeU32(self + 0x24u, 0xffffffffu);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x30u, 0u);

    initDelegateSlot(self + 0x34u, self, 0x1031b48cu, 0x037b7140u, 0x1031b4a4u);
    initDelegateSlot(self + 0x44u, self, 0x1031b4bcu, 0x037b6508u, 0x1031b4d4u);

    callVoid(0x030bb49cu, self + 0x54u);
    writeU32(self + 0x90u, 0u);
    writeU8(self + 0x2du, 0u);
    writeU8(self + 0x2cu, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x24u, 0x4f4u);
    writeU32(self + 0x14u, 0u);
    writeU8(self + 0x2eu, 1u);
    return self;
}

u8* constructNavParamNode0392b864(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x24cu)) == nullptr) {
        return nullptr;
    }

    initShaderParamNodeBody(self, 0x10339f54u, 0x10339e84u, 0x10339ddcu, 0x10339decu, 0x10339e1cu);
    callVoid(0x037e591cu, self + 0x220u);
    writeU32(self + 0x20u, 0x10339f60u);
    writeU32(self + 0x238u, 0x1033a008u);
    writeU32(self + 0x18cu, 0x10339ff8u);
    writeU32(self + 0x220u, 0x1033a018u);
    initZeroPair(self + 0x240u);
    writeU32(self + 0x248u, 0u);
    return self;
}

u8* constructRagdollParamNode0393e568(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x244u)) == nullptr) {
        return nullptr;
    }

    initShaderParamNodeBody(self, 0x1033ea6cu, 0x1033e9fcu, 0x1033e954u, 0x1033e964u, 0x1033e994u);
    callVoid(0x037e591cu, self + 0x220u);
    writeU32(self + 0x20u, 0x1033ea74u);
    writeU32(self + 0x238u, 0x1033eb24u);
    writeU32(self + 0x18cu, 0x1033eb14u);
    writeU32(self + 0x220u, 0x1033eb34u);
    writeU32(self + 0x240u, 0u);
    return self;
}

void bindUniformSlots033f906c(u8* self, u8* shaderProgram, const u8* params) {
    writePtr(self + 0x04u, shaderProgram);
    callVoid(0x03a7ad10u, shaderProgram, readPtr(self + 0x00u), 1u);

    static constexpr std::array<u32, 7> kBindOrder = {
        1u, 2u, 0u, 3u, 4u, 5u, 6u,
    };
    static constexpr std::array<u32, 7> kParamOffsets = {
        0x20u, 0x30u, 0x10u, 0x40u, 0x50u, 0x60u, 0x70u,
    };
    for (size_t i = 0; i < kBindOrder.size(); ++i) {
        bindShaderParamSlot(readPtr(self + 0x04u), kBindOrder[i], readPtr(self + 0x00u),
                            params + kParamOffsets[i]);
    }
}

u8* constructResourceLoader03965e98(u8* self, u8* val_1, u8* val_2, u8* val_3) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xd8u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x039651a4u, self, val_1, val_2, val_3);
    writeU32(self + 0x0cu, 0xffffffffu);
    writeU32(self + 0x00u, 0x10344700u);
    initFixedSafeString(self + 0x10u, 0x80u, 0x10344660u, 0x10344690u);

    u8* const sub = self + 0x9cu;
    callVoid(0x030a594cu, sub);
    writeU32(sub + 0x0cu, 0x103446d8u);
    writeU32(sub + 0x14u, 0u);
    writePtr(sub + 0x18u, sub);
    writeU32(sub + 0x10u, 0u);
    writeU32(sub + 0x1cu, 0u);
    writeU8(sub + 0x38u, 0u);
    writeU32(sub + 0x20u, 0u);
    return self;
}

u8* constructAudioChannelCtrl03513dc8(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xa4u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x102d4bb4u);
    callVoid(0x03511b58u, self + 0x04u);

    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x74u, 0u);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x00u, 0x102d4c30u);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x7cu, readGuestU32(0x102d4c1cu));
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0x78u, 0u);
    writeU8(self + 0x80u, 0u);

    initDelegateSlot(self + 0x84u, self, 0x102d4b84u, 0x03514760u, 0x102d4b9cu);
    initDelegateSlot(self + 0x94u, self, 0x102d4b84u, 0x03514b34u, 0x102d4b9cu);
    return self;
}

u32 evaluateAreaConditionFlags0365edf4(const u8* self) {
    u32 result = 0u;
    u8* const worldMgr = readGuestPtr(0x1047be88u);
    if (readU8(worldMgr + 0x651u) == 0u || readS32(worldMgr + 0x530u) != 1) {
        result = 1u;
    }

    u8* const gdtMgr = readGuestPtr(0x1046d5b0u);
    if (gdtMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 2>> flagOut{};
        u8* const out = flagOut.ptr()->data();

        writeU8(out + 0x00u, 0u);
        if (checkFlagBySplitId(gdtMgr, out + 0x00u, readU32(self + 0x108u), 0x710u) &&
            readU8(out + 0x00u) != 0u) {
            result = 1u;
        }

        writeU8(out + 0x01u, 0u);
        if (checkFlagBySplitId(gdtMgr, out + 0x01u, readU32(self + 0x10cu), 0x710u) &&
            readU8(out + 0x01u) != 0u) {
            result = 1u;
        }
    }

    if (callU32(0x0365ed58u, self) != 0u) {
        result = 1u;
    }
    return result;
}

u8* constructAsyncJobNode034d8c8c(u8* self, const u8* nameRef, u8* val_2, u8* val_3, u8* val_4) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x58u)) == nullptr) {
        return nullptr;
    }

    initSafeString(self + 0x00u, readU32(nameRef));
    writeU32(self + 0x30u, 0x102cd9a4u);
    writeU32(self + 0x08u, 0u);
    callVoid(0x04211384u, self + 0x0cu, 8u);
    callVoid(0x0420cbd8u, self + 0x0cu, 2u, 4u, 0x034d93c8u);
    callVoid(0x04211384u, self + 0x14u, 8u);
    callVoid(0x0420cbd8u, self + 0x14u, 2u, 4u, 0x034d93c8u);

    writeU32(self + 0x2cu, 0u);
    writePtr(self + 0x1cu, val_2);
    writePtr(self + 0x24u, val_4);
    writeU32(self + 0x28u, 0u);
    writePtr(self + 0x20u, val_3);

    writeU32(self + 0x30u, 0x102cd9c0u);
    initZeroPair(self + 0x34u);
    initZeroTriple(self + 0x3cu);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x50u, 2u);
    return self;
}

void emitWorldTransitionEffects03663c0c(u8* self, u8* effectCtx, u8* triggerArg) {
    if (readPtr(self + 0x30u) != nullptr) {
        callVoid(0x0348da08u, readPtr(self + 0x30u), triggerArg, 1u);
    }
    if (readPtr(self + 0x34u) != nullptr) {
        callVoid(0x0348da08u, readPtr(self + 0x34u), triggerArg, 1u);
    }

    if (((readU8(self + 0x74u) >> 2u) & 1u) != 1u) {
        u8* const mgr = readGuestPtr(0x1047c390u);
        if (mgr != nullptr && readPtr(mgr + 0x1cu) != nullptr) {
            u8* const target = callPtr(0x0355ef40u, readPtr(mgr + 0x1cu));
            if (target != nullptr) {
                callVoid(0x0356fe7cu, target, effectCtx);
            }
        }
    }

    if (readGuestU8(0x1047be44u) != 0u && effectCtx != nullptr && triggerArg != nullptr) {
        u8* const slotA = readPtr(self + 0x3cu);
        if (slotA != nullptr && readU32(slotA + 0x0cu) == readU32(self + 0x40u)) {
            resetXLinkEffectSlot(slotA, 0x10301c3cu);
        }
        u8* const slotB = readPtr(self + 0x44u);
        if (slotB != nullptr && readU32(slotB + 0x0cu) == readU32(self + 0x48u)) {
            resetXLinkEffectSlot(slotB, 0x10301c3cu);
        }
    }
}

u8* constructModelAssetEntry037d1aac(u8* self, u8* initArg) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x11cu)) == nullptr) {
        return nullptr;
    }

    callVoid(0x0309d500u, self, initArg, guestPtr(0x1031cbd0u));
    writeU32(self + 0x70u, 0x1031cbe4u);
    writeU32(self + 0x20u, 0x1031cc9cu);
    writeU32(self + 0xc8u, 0x1031ccacu);
    writeU8(self + 0xccu, 0u);

    u8* const sub = self + 0xd0u;
    writeU32(sub + 0x30u, 0x1031cae0u);
    writeU32(sub + 0x10u, 0u);
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x0cu, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU32(sub + 0x14u, 0xffffffffu);

    initListHead(sub + 0x18u);
    writeU32(sub + 0x28u, 0u);
    writeU32(sub + 0x24u, 0u);
    writeU32(sub + 0x2cu, 0u);

    writeU32(sub + 0x38u, 0u);
    writeU32(sub + 0x34u, 0u);
    writeU32(sub + 0x30u, 0x1031caf8u);

    u8* const item = sub + 0x3cu;
    writeU32(item + 0x0cu, 0u);
    writeU16(item + 0x08u, 0u);
    writeU32(item + 0x00u, 0x1031cb58u);
    writeU16(item + 0x0au, 0u);
    writeU32(item + 0x04u, 0u);
    writeU32(sub + 0x3cu, 0x1031cb70u);
    return self;
}

u8* constructRegionTracker03482054(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x178u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x00u, 0x102c9a30u);
    initZeroPair(self + 0x04u);
    initFixedSafeString(self + 0x0cu, 0x100u, 0x102c9988u, 0x102c99b8u);
    callVoid(0x030bb49cu, self + 0x118u);

    const u32 minBound = readGuestU32(0x10549c38u);
    const u32 maxBound = readGuestU32(0x10549c3cu);
    writeU32(self + 0x154u, minBound);
    writeU32(self + 0x158u, maxBound);
    writeU32(self + 0x15cu, minBound);
    writeU32(self + 0x160u, maxBound);
    writeU32(self + 0x164u, minBound);
    writeU32(self + 0x168u, maxBound);
    writeU32(self + 0x16cu, 0xffffffffu);
    writeU32(self + 0x170u, 0xffffffffu);
    writeU8(self + 0x174u, 0u);
    return self;
}

u8* constructRequestItem034e0928(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0xa0u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x00u, 0x102ceb3cu);
    writeU32(self + 0x18u, 0u);
    callVoid(0x04211384u, self + 0x20u, 0x10u);

    writeU32(self + 0x30u, 0u);
    initZeroTriple(self + 0x34u);

    writeU8(self + 0x44u, 0u);
    writeU8(self + 0x40u, 0u);
    writeU8(self + 0x41u, 0u);
    writeU8(self + 0x45u, 0u);
    writeU8(self + 0x47u, 0u);
    writeU8(self + 0x43u, 0u);
    writeU8(self + 0x42u, 0u);
    writeU8(self + 0x48u, 0u);
    writeU8(self + 0x46u, 0u);

    callVoid(0x037e5ec0u, self + 0x4cu);
    initZeroTriple(self + 0x7cu);
    writeU32(self + 0x8cu, 0u);
    writeU32(self + 0x88u, 0u);
    writeU32(self + 0x90u, 0u);
    writeU16(self + 0x94u, 0u);
    writeU32(self + 0x98u, 0u);
    writeU32(self + 0x9cu, 0xffffffffu);
    writeU32(self + 0x18u, 6u);
    writeU32(self + 0x14u, 6u);
    writeU32(self + 0x1cu, 0u);
    writeU16(self + 0x94u, 0u);
    return self;
}

void setBoneWorldOffset032a5394(u8* self, u32 kind, const u8* vec3) {
    u8* const actorLink = readPtr(self + 0x04u);
    if (actorLink == nullptr) {
        return;
    }
    if (((readU32(self + 0x18u) >> 1u) & 1u) != 0u) {
        return;
    }

    u32 boneNameAddr = 0u;
    if (kind == 3u) {
        boneNameAddr = 0x102a362cu;
    } else if (kind == 0xbu) {
        boneNameAddr = 0x102a3648u;
    } else if (kind == 0xcu) {
        boneNameAddr = 0x102a3664u;
    } else {
        return;
    }

    const u32 boneType = callU32(0x0383e83cu, actorLink, kind);
    u8* targetMgr = nullptr;
    if (boneType == 2u || boneType == 1u) {
        targetMgr = readPtr(self + 0x04u);
    } else {
        targetMgr = readPtr(readGuestPtr(0x1046dd70u) + 0x1cu);
    }

    const u64 lookup = callU64(0x0359baa8u, targetMgr, guestPtr(boneNameAddr), 0u);
    u8* const node = guestPtr(static_cast<u32>(lookup >> 32u));
    const u32 token = static_cast<u32>(lookup);
    if (node != nullptr && readU32(node + 0x0cu) == token && vec3 != nullptr) {
        const u32 vx = readU32(vec3 + 0x00u);
        const u32 vy = readU32(vec3 + 0x04u);
        const u32 vz = readU32(vec3 + 0x08u);
        writeU32(node + 0x7cu, vx);
        writeU32(node + 0x80u, vy);
        writeU16(node + 0x54u, static_cast<u16>(readU16(node + 0x54u) | 0x100u));
        writeU32(node + 0x84u, vz);
        writeU16(node + 0x56u, static_cast<u16>(readU16(node + 0x56u) | 0x100u));
    }
}

void updateGridTileCoord03484130(u8* self, const u8* pos) {
    if (readU8(self + 0x174u) != 0u) {
        return;
    }

    u8* const lockObj = self + 0x118u;
    callVoid(0x030bb668u, lockObj);

    u8* const basePtr = readPtr(self + 0x08u);
    if (basePtr != nullptr && (readS32(self + 0x164u) != 0 || readS32(self + 0x168u) != 0)) {
        const s32 posX = ppcFctiwz(static_cast<f64>(readF32(pos + 0x00u)));
        s32 tileX = (posX - readS32(self + 0x154u)) / readS32(self + 0x15cu);
        const s32 maxX = readS32(self + 0x164u) - 1;
        if (tileX < 0) {
            tileX = 0;
        } else if (tileX > maxX) {
            tileX = maxX;
        }

        const s32 posZ = ppcFctiwz(static_cast<f64>(readF32(pos + 0x08u)));
        s32 tileZ = (posZ - readS32(self + 0x158u)) / readS32(self + 0x160u);
        const s32 maxZ = readS32(self + 0x168u) - 1;
        if (tileZ < 0) {
            tileZ = 0;
        } else if (tileZ > maxZ) {
            tileZ = maxZ;
        }

        u8* const tileObj = (readU32(self + 0x04u) > 9u) ? (basePtr + 0x21cu) : nullptr;
        if (callU32(0x037e5f50u, tileObj) == 0u ||
            (static_cast<u32>(tileX) == readU32(tileObj + 0x30u) &&
             static_cast<u32>(tileZ) == readU32(tileObj + 0x34u))) {
            writeS32(tileObj + 0x30u, tileX);
            writeS32(tileObj + 0x34u, tileZ);
            callVoid(0x03482840u, self, tileObj);
        }
    }

    callVoid(0x030bb69cu, lockObj);
}

u32 queryMeshVertexMaterial038304b8(const u8* self, s32 boneIdx, u8* outInfo) {
    u8* const modelOwner = readPtr(self + 0x04u);
    u8* const coll = readPtr(modelOwner + 0x330u);
    if (coll == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> boneName{};
    initSafeString(boneName.ptr()->data(),
                   readU32(readPtr(self + 0x68u) + static_cast<s32>(boneIdx * 4)));
    const s32 packed = callS32(0x03985f28u, coll, boneName.ptr()->data());
    const s32 meshIdx = packed >> 16;
    const s16 subIdx = static_cast<s16>(packed);
    if (meshIdx == -1 || subIdx == -1) {
        return 0u;
    }

    u8* const meshPtr = (static_cast<u32>(meshIdx) < readU32(coll + 0x1cu))
                            ? readPtr(readPtr(coll + 0x24u) + meshIdx * 4)
                            : nullptr;
    botw::GuestLocal<std::array<u8, 60>> matOut{};
    u8* const matData = matOut.ptr()->data();
    vcallAt<void>(readPtr(meshPtr), 0x74u, 0x74u, matData, static_cast<s32>(subIdx));

    writeU32(outInfo + 0x00u, readU32(matData + 0x0cu));
    writeU32(outInfo + 0x04u, readU32(matData + 0x1cu));
    writeU32(outInfo + 0x08u, readU32(matData + 0x2cu));

    if (((readU16(self + 0x0eu) >> 0xcu) & 1u) != 0u) {
        const f32 limit = readGuestF32(0x1047c520u);
        const f32 normalY = readF32(outInfo + 0x04u);
        if (normalY > limit || normalY < -limit) {
            return 0u;
        }
    }

    u8* const owner = readPtr(self + 0x04u);
    u8* const stateObj = callPtr(0x037966a8u, owner);
    if (stateObj != nullptr) {
        callVoid(0x0344a538u, stateObj, outInfo + 0x0cu);
    }

    u8* const xlinkMgr = readPtr(readPtr(self + 0x04u) + 0x398u);
    if (xlinkMgr != nullptr) {
        u8* const userInst = readPtr(xlinkMgr + 0x44u);
        if (userInst != nullptr) {
            u8* const nameSpan = readPtr(userInst + 0x38u);
            u8* const namePtr = readPtr(nameSpan + 0x00u);
            botw::GuestLocal<std::array<u8, 12>> maskStr{};
            callVoid(0x0333b900u, maskStr.ptr()->data(), namePtr);
            writeU32(outInfo + 0x1cu, 0u);
            writeU32(outInfo + 0x18u, readU32(maskStr.ptr()->data()));
            writeU32(outInfo + 0x24u,
                     toGuestAddr(readPtr(nameSpan + 0x04u)) - toGuestAddr(namePtr));
            callVoid(0x0333bcecu, maskStr.ptr()->data(), 2u);
            return 1u;
        }
    }
    return 0u;
}

u32 dispatchActorTagEvent03127004(u8* unused0, u8* unused1, u8* tagArg) {
    (void)unused0;
    (void)unused1;
    u8* const mgr = callPtr(0x03126a74u);
    if (mgr == nullptr) {
        return 0u;
    }

    if (callU32(0x0378da88u, mgr + 0x10u) == 0u ||
        callU32(0x0378daccu, mgr + 0x10u, tagArg) != 0u) {
        callVoid(0x0378dc60u, mgr + 0x10u, tagArg);
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    writeU8(handle + 0x08u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x00u, 0u);

    if (readS32(mgr + 0x14u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
    } else {
        u8* const lockObj = callPtr(0x0378d87cu, readPtr(mgr + 0x10u));
        u8* actor =
            callPtr(0x0378d8dcu, readPtr(mgr + 0x10u), readU32(mgr + 0x14u), readU8(mgr + 0x18u));
        if (actor != nullptr) {
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cd8u, 1u);
                writeGuestU32(0x10485cdcu, 0x1028415cu);
            }
            if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0u) {
                actor = nullptr;
            }
            callVoid(0x031f9dc0u, handle, actor);
        }
        if (lockObj != nullptr) {
            callVoid(0x030bb69cu, lockObj);
        }
    }

    callVoid(0x031f9d70u, handle, 2u);
    return 0u;
}

void startEffectInstance0358fb94(u8* self, u8* emitterHandle, u8* nameStr, s32 suffixIdx) {
    u8* const effectMgr = readPtr(self + 0x08u);
    if (effectMgr == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 16>> handleArg{};
    callVoid(0x03bdd5d4u, handleArg.ptr()->data());

    if (suffixIdx < 1) {
        if (callU32(0x035a00b8u, readPtr(self + 0x04u), handleArg.ptr()->data(), emitterHandle,
                    nameStr) == 0u) {
            if (suffixIdx < 0) {
                return;
            }
        } else {
            callVoid(0x0358f9f0u, self);
            botw::GuestLocal<std::array<u8, 12>> spawnParams{};
            u8* const params = spawnParams.ptr()->data();
            writeU32(params + 0x04u, 0u);
            writeU16(params + 0x08u, 3u);
            writeU32(params + 0x00u, 0u);
            u8* const ctx = callPtr(0x03bb14d8u);
            if (ctx != nullptr) {
                writeU32(params + 0x00u, callU32(0x03bc154cu, ctx, guestPtr(0x10557d40u)));
            }
            writeU64(self + 0x0cu, callU64(0x03ba90e0u, readPtr(self + 0x08u),
                                           handleArg.ptr()->data(), params, 0u));
            callVoid(0x0358fa40u, self, self + 0x0cu, 1u, readGuestF32(0x102e6674u));
            return;
        }
    }

    if (readGuestU32(0x10557db4u) == 0u) {
        writeGuestU32(0x10557db4u, 1u);
        writeGuestU32(0x10557d6cu, kBufferedSafeStringVtblAddr);
        writeGuestU32(0x10557d68u, 0x10557d74u);
        writeGuestU32(0x10557d70u, 0x40u);
        callVoid(0x030b0fbcu, guestPtr(0x10557d68u));
        writeGuestU8(readGuestU32(0x10557d68u), readGuestU8(kNullCharAddr));
        writeGuestU32(0x10557d6cu, 0x102e6580u);
        callVoid(0x0420ce6cu, guestPtr(0x104724e8u));
    }

    vcallAt<void>(nameStr, 0x04u, 0x1cu);
    callVoid(0x030b0e10u, guestPtr(0x10557d68u), guestPtr(0x102e667cu), readPtr(nameStr + 0x00u),
             suffixIdx);
    if (callU32(0x035a00b8u, readPtr(self + 0x04u), handleArg.ptr()->data(), emitterHandle,
                guestPtr(0x10557d68u)) == 0u) {
        return;
    }

    callVoid(0x0358f9f0u, self);
    botw::GuestLocal<std::array<u8, 12>> spawnParams{};
    u8* const params = spawnParams.ptr()->data();
    writeU32(params + 0x04u, 0u);
    writeU16(params + 0x08u, 3u);
    writeU32(params + 0x00u, 0u);
    u8* const ctx = callPtr(0x03bb14d8u);
    if (ctx != nullptr) {
        writeU32(params + 0x00u, callU32(0x03bc154cu, ctx, guestPtr(0x10557d40u)));
    }
    writeU64(self + 0x0cu,
             callU64(0x03ba90e0u, readPtr(self + 0x08u), handleArg.ptr()->data(), params, 0u));
    callVoid(0x0358fa40u, self, self + 0x0cu, 1u, readGuestF32(0x102e6674u));
}

void initRigidBodyShape034bf418(u8* self, u8* heap) {
    u8* const shapeSrc = callPtr(0x037e61a8u, readPtr(self + 0x80u));
    if (readGuestU32(0x10485eecu) == 0u) {
        writeGuestU32(0x10485eecu, 1u);
        writeGuestU32(0x104868ecu, 0x102cc43cu);
    }

    if (shapeSrc != nullptr && vcallAt<u32>(shapeSrc, 0x00u, 0x0cu, guestPtr(0x104868ecu)) != 0u) {
        if (readPtr(self + 0x88u) == nullptr) {
            writeU32(self + 0x10u, readU32(self + 0x10u) | 0x40u);
            u8* const shapeMem = callPtr(0x0308e5a0u, 0x2cu, heap, 4u);
            u8* const shapeObj = (shapeMem != nullptr) ? callPtr(0x0381f36cu, shapeMem) : nullptr;
            writePtr(self + 0x88u, shapeObj);

            botw::GuestLocal<std::array<u8, 8>> descPair{};
            writeU32(descPair.ptr()->data() + 0x00u, 0x102cc494u);
            writePtr(descPair.ptr()->data() + 0x04u, shapeSrc);
            if (callU32(0x038207ecu, shapeObj, readPtr(self + 0x18u), 0u, heap,
                        descPair.ptr()->data()) == 0u) {
                callVoid(0x034bd8bcu, self);
                return;
            }

            u8* const builtShape = readPtr(self + 0x88u);
            u8* const elems = readPtr(builtShape + 0x18u);
            writeU8(elems + 0x21u, 0u);
            u8* const elem1 = (readU32(builtShape + 0x14u) > 1u) ? (elems + 0x24u) : elems;
            writeU8(elem1 + 0x21u, 0u);
        }

        u8* const bodyMem = callPtr(0x0308e5a0u, 0x30u, heap, 4u);
        u8* const bodyObj = (bodyMem != nullptr) ? callPtr(0x03818d98u, bodyMem) : nullptr;
        writePtr(self + 0x84u, bodyObj);
        if (readPtr(self + 0x88u) != nullptr &&
            callU32(0x03819758u, bodyObj, readPtr(self + 0x88u), shapeSrc, heap) != 0u) {
            return;
        }
    }

    callVoid(0x034bde54u, self);
}

} // namespace ksys

BOTW_EXPORT(0x0330e498, &ksys::checkAllParamsGroupA0330e498);
BOTW_EXPORT(0x0330f160, &ksys::checkAllParamsGroupB0330f160);
BOTW_EXPORT(0x035b9548, &ksys::queryGridCellFlag035b9548);
BOTW_EXPORT(0x0397bbf4, &ksys::constructLensFlareParamObj0397bbf4);
BOTW_EXPORT(0x03758130, &ksys::constructDebugParamGroup03758130);
BOTW_EXPORT(0x03688eac, &ksys::constructWorldWeatherCtrl03688eac);
BOTW_EXPORT(0x0397c9a8, &ksys::constructEnvEffectParamObj0397c9a8);
BOTW_EXPORT(0x03370114, &ksys::dispatchStateTransition03370114);
BOTW_EXPORT(0x038deb94, &ksys::processWorkerCommand038deb94);
BOTW_EXPORT(0x03661870, &ksys::initTimeZoneState03661870);
BOTW_EXPORT(0x03725f60, &ksys::createGenericParamNode03725f60);
BOTW_EXPORT(0x03724230, &ksys::createPhysicsParamNode03724230);
BOTW_EXPORT(0x038e26a4, &ksys::finalizeArchiveSection038e26a4);
BOTW_EXPORT(0x03149694, &ksys::constructMapDataBuffer03149694);
BOTW_EXPORT(0x037b5750, &ksys::constructTaskHandle037b5750);
BOTW_EXPORT(0x0392b864, &ksys::constructNavParamNode0392b864);
BOTW_EXPORT(0x0393e568, &ksys::constructRagdollParamNode0393e568);
BOTW_EXPORT(0x033f906c, &ksys::bindUniformSlots033f906c);
BOTW_EXPORT(0x03965e98, &ksys::constructResourceLoader03965e98);
BOTW_EXPORT(0x03513dc8, &ksys::constructAudioChannelCtrl03513dc8);
BOTW_EXPORT(0x0365edf4, &ksys::evaluateAreaConditionFlags0365edf4);
BOTW_EXPORT(0x034d8c8c, &ksys::constructAsyncJobNode034d8c8c);
BOTW_EXPORT(0x03663c0c, &ksys::emitWorldTransitionEffects03663c0c);
BOTW_EXPORT(0x037d1aac, &ksys::constructModelAssetEntry037d1aac);
BOTW_EXPORT(0x03482054, &ksys::constructRegionTracker03482054);
BOTW_EXPORT(0x034e0928, &ksys::constructRequestItem034e0928);
BOTW_EXPORT(0x032a5394, &ksys::setBoneWorldOffset032a5394);
BOTW_EXPORT(0x03484130, &ksys::updateGridTileCoord03484130);
BOTW_EXPORT(0x038304b8, &ksys::queryMeshVertexMaterial038304b8);
BOTW_EXPORT(0x03127004, &ksys::dispatchActorTagEvent03127004);
BOTW_EXPORT(0x0358fb94, &ksys::startEffectInstance0358fb94);
BOTW_EXPORT(0x034bf418, &ksys::initRigidBodyShape034bf418);
