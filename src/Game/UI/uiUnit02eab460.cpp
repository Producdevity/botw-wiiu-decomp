#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"
#include "container/seadListImpl.h"
#include "prim/seadSafeString.h"

#include <array>
#include <cstdint>
#include <utility>

namespace detail_02eab460 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kWorldMapMgrVtblAddr = 0x1021b470u;
constexpr u32 kFixedStr64VtblInitAddr = 0x10218dccu;
constexpr u32 kFixedStr64VtblFinalAddr = 0x10218dfcu;
constexpr u32 kAllocTagAddr = 0x10218db8u;

constexpr u32 kFloatZeroAddr = 0x1021952cu;
constexpr u32 kFloatOneAddr = 0x10219538u;
constexpr u32 kDefaultVecXAddr = 0x1021962cu;
constexpr u32 kDefaultVecYAddr = 0x10219630u;
constexpr u32 kDefaultVecZAddr = 0x10219634u;
constexpr u32 kDefaultScaleAddr = 0x10219638u;
constexpr u32 kDefaultZoomAddr = 0x1021963cu;
constexpr u32 kDefaultBoundsAddr = 0x10219640u;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;
constexpr u32 kSubConfigAAddr = 0x10549db0u;
constexpr u32 kSubConfigBAddr = 0x10549db4u;

constexpr u32 kScreenTypeNameAddr = 0x10219004u;
constexpr u32 kMainFieldSceneAddr = 0x10219abcu;
constexpr u32 kAltSceneAddr = 0x10219ac8u;

constexpr u32 kUiSingletonMgrGlobalAddr = 0x1047e650u;
constexpr u32 kGameModeMgrGlobalAddr = 0x1046cd60u;
constexpr u32 kHudFlagMgrGlobalAddr = 0x1046d5b0u;
constexpr u32 kPinListMgrGlobalAddr = 0x1046bdd8u;
constexpr u32 kTrailBlockFlagGlobalAddr = 0x10463ffcu;

constexpr u32 kMapScreen0GlobalAddr = 0x10469908u;
constexpr u32 kMapScreen1GlobalAddr = 0x1046990cu;
constexpr u32 kMapScreen3GlobalAddr = 0x10469910u;

constexpr u32 kSlot46TypeInitGuardAddr = 0x10491830u;
constexpr u32 kSlot46TypeNamePtrAddr = 0x10491834u;
constexpr u32 kSlot42TypeInitGuardAddr = 0x10486710u;
constexpr u32 kSlot42TypeNamePtrAddr = 0x104917f0u;

constexpr u32 kRttiRootGuardAddr = 0x104866c0u;
constexpr u32 kRttiParentGuardAddr = 0x104866d0u;
constexpr u32 kRttiBaseGuardAddr = 0x10486704u;
constexpr u32 kRttiDerived0GuardAddr = 0x1048670cu;
constexpr u32 kRttiDerived1GuardAddr = 0x1049183cu;
constexpr u32 kRttiDerived2GuardAddr = 0x10491844u;

constexpr u32 kRttiRootAddr = 0x10491724u;
constexpr u32 kRttiParentAddr = 0x1049173cu;
constexpr u32 kRttiBaseAddr = 0x10491738u;
constexpr u32 kRttiDerived0Addr = 0x10491838u;
constexpr u32 kRttiDerived1Addr = 0x10491840u;
constexpr u32 kRttiDerived2Addr = 0x10491848u;

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kOperatorNewArrayHeapAddr = 0x0308e60cu;
constexpr u32 kOperatorDeleteArrayAddr = 0x0308e6d4u;
constexpr u32 kPtrArrayAllocBufferAddr = 0x0308eaccu;
constexpr u32 kPtrArrayFreeBufferAddr = 0x0308ead0u;
constexpr u32 kVecPreInitAddr = 0x04211384u;
constexpr u32 kVecNewAddr = 0x0420cbd8u;
constexpr u32 kCriticalSectionCtorAddr = 0x030bb49cu;

constexpr u32 kEntryACtorAddr = 0x02e9ce74u;
constexpr u32 kEntryBCtorAddr = 0x02eac004u;
constexpr u32 kEntryCCtorAddr = 0x02e9d144u;
constexpr u32 kEntryDCtorAddr = 0x02e9d410u;
constexpr u32 kEntryECtorAddr = 0x02e9086cu;
constexpr u32 kSubControllerCtorAddr = 0x02e90a28u;
constexpr u32 kSubFilterCtorAddr = 0x02e9dc64u;
constexpr u32 kIsFilterCategoryEnabledAddr = 0x02e92344u;
constexpr u32 kRestoreTargetVecAddr = 0x02e92394u;

constexpr u32 kIsScreenActiveAddr = 0x03a3e4dcu;
constexpr u32 kFlushMapFocusAddr = 0x02ea4664u;
constexpr u32 kIsZoomLockedAddr = 0x0383f634u;
constexpr u32 kGetCurrentSceneNameAddr = 0x02c4fe8cu;
constexpr u32 kQueryPlayerPosAddr = 0x02e1ae4cu;
constexpr u32 kSetMapTargetPosAddr = 0x02ea2438u;
constexpr u32 kUpdateMapFocusPosAddr = 0x02ea24e0u;
constexpr u32 kUpdateMapStateAddr = 0x02ea4884u;
constexpr u32 kNoopVirtualAddr = 0x02ea48f0u;
constexpr u32 kIsPinEntryActiveAddr = 0x02e1db70u;
constexpr u32 kQueryFallbackPosAddr = 0x02e1a4d0u;
constexpr u32 kIsTrailPausedAddr = 0x02ea48dcu;
constexpr u32 kIsEventBlockedAddr = 0x02daed70u;
constexpr u32 kQueryMainFieldTrailPosAddr = 0x03078eb4u;
constexpr u32 kQueryAltTrailPosAddr = 0x02ea48f4u;
constexpr u32 kRecordMapTrailPointAAddr = 0x0306551cu;
constexpr u32 kRecordMapTrailPointBAddr = 0x03065878u;
constexpr u32 kGetMapScreenAddr = 0x03605c54u;

constexpr u32 kWorldMapMgrAllocSize = 0x31fcu;
constexpr u32 kCategoryCount = 34u;
constexpr u32 kMaxBoundedStringLen = 0x80000u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u32 guestAddrOf(const u8* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* ptrAdd(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* ptrAddConst(const u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<botw::be<u16>*>(ptr) = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writePtr(u8* ptr, const u8* val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = guestAddrOf(val);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return guestPtr(botw::abi::call<u32>(target, std::forward<Args>(args)...));
}

template <typename Ret, typename... Args> inline Ret vcallAt(u8* vtbl, u32 offset, Args&&... args) {
    return botw::abi::call<Ret>(readU32(ptrAdd(vtbl, static_cast<s32>(offset))),
                                std::forward<Args>(args)...);
}

inline void copyVec3Raw(u8* dst, const u8* src) {
    writeU32(ptrAdd(dst, 0x00), readU32(ptrAddConst(src, 0x00)));
    writeU32(ptrAdd(dst, 0x04), readU32(ptrAddConst(src, 0x04)));
    writeU32(ptrAdd(dst, 0x08), readU32(ptrAddConst(src, 0x08)));
}

inline void initZeroPtrArray(u8* ptr) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x0cu);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x04), 0u);
        writeU32(ptrAdd(ptr, 0x00), 0u);
        writeU32(ptrAdd(ptr, 0x08), 0u);
    }
}

inline void initZero4Words(u8* ptr) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x10u);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x04), 0u);
        writeU32(ptrAdd(ptr, 0x08), 0u);
        writeU32(ptrAdd(ptr, 0x00), 0u);
        writeU32(ptrAdd(ptr, 0x0c), 0u);
    }
}

inline void initVec2Bits(u8* ptr, u32 bits) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x08u);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x04), bits);
        writeU32(ptrAdd(ptr, 0x00), bits);
    }
}

inline void initVec3Bits(u8* ptr, u32 bits) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x0cu);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x04), bits);
        writeU32(ptrAdd(ptr, 0x00), bits);
        writeU32(ptrAdd(ptr, 0x08), bits);
    }
}

inline void initVec4Bits(u8* ptr, u32 bits) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x10u);
    }
    if (ptr != nullptr) {
        writeU32(ptrAdd(ptr, 0x08), bits);
        writeU32(ptrAdd(ptr, 0x04), bits);
        writeU32(ptrAdd(ptr, 0x00), bits);
        writeU32(ptrAdd(ptr, 0x0c), bits);
    }
}

inline void initObjList(u8* ptr) {
    if (ptr == nullptr) {
        ptr = callPtr(kOperatorNewAddr, 0x18u);
    }
    if (ptr == nullptr) {
        return;
    }
    const u32 selfAddr = guestAddrOf(ptr);
    writeU32(ptrAdd(ptr, 0x04), selfAddr);
    writeU32(ptrAdd(ptr, 0x08), 0u);
    writeU32(ptrAdd(ptr, 0x00), selfAddr);
    writeU32(ptrAdd(ptr, 0x10), 0u);
    writeU32(ptrAdd(ptr, 0x0c), 0u);
    writeU32(ptrAdd(ptr, 0x14), 0u);
}

inline void initFixedObjList5(u8* pool) {
    if (pool == nullptr) {
        pool = callPtr(kOperatorNewAddr, 0x64u);
    }
    if (pool == nullptr) {
        return;
    }
    initZeroPtrArray(pool);
    writeU32(ptrAdd(pool, 0x10), 0u);
    writeU32(ptrAdd(pool, 0x0c), 0u);

    u8* const firstNode = ptrAdd(pool, 0x14);
    writePtr(ptrAdd(pool, 0x0c), firstNode);
    for (u32 i = 0u; i < 4u; ++i) {
        u8* const cur = ptrAdd(firstNode, static_cast<s32>(i * 0x0cu));
        u8* const next = ptrAdd(cur, 0x0c);
        writePtr(cur, next);
    }
    writeU32(ptrAdd(firstNode, 0x30), 0u);
    writePtr(ptrAdd(pool, 0x10), firstNode);
    botw::abi::call<void>(0x0308ea24u, pool, 5, ptrAdd(firstNode, 0x3c));
}

inline void initFixedSafeString64(u8* dst) {
    if (dst == nullptr) {
        dst = callPtr(kOperatorNewAddr, 0x4cu);
    }
    if (dst == nullptr) {
        return;
    }
    writePtr(ptrAdd(dst, 0x00), ptrAdd(dst, 0x0c));
    writeU32(ptrAdd(dst, 0x04), kSafeStringVtblAddr);
    writeU32(ptrAdd(dst, 0x04), kBufferedSafeStringVtblAddr);
    writeU32(ptrAdd(dst, 0x08), 0x40u);
    reinterpret_cast<sead::BufferedSafeString*>(dst)->assureTerminationImpl_();
    writeU32(ptrAdd(dst, 0x04), kFixedStr64VtblInitAddr);
    writeU8(readPtr(ptrAdd(dst, 0x00)), readGuestU8(kNullCharAddr));
    writeU32(ptrAdd(dst, 0x04), kFixedStr64VtblFinalAddr);
}

inline void initColorAnimParams(u8* dst, u32 zeroBits, u32 oneBits) {
    if (dst == nullptr) {
        dst = callPtr(kOperatorNewAddr, 0x18u);
    }
    if (dst == nullptr) {
        return;
    }
    initVec3Bits(dst, zeroBits);
    writeU32(ptrAdd(dst, 0x10), oneBits);
    writeU32(ptrAdd(dst, 0x0c), zeroBits);
    writeU8(ptrAdd(dst, 0x14), 0u);
}

inline s32 getCategoryCount(const u8* counts, u32 idx) {
    if (idx < kCategoryCount) {
        return readS32(ptrAddConst(counts, static_cast<s32>(idx * 4u)));
    }
    return readS32(counts);
}

inline void allocObjListPool(u8* list, s32 capacity, u8* heap) {
    const u32 bytes = static_cast<u32>(capacity) * 0x0cu;
    u8* const buf = callPtr(kOperatorNewArrayHeapAddr, bytes, heap, 4u, kAllocTagAddr);
    if (buf == nullptr) {
        return;
    }
    writePtr(ptrAdd(list, 0x0c), buf);
    for (s32 i = 0; i < capacity - 1; ++i) {
        u8* const cur = ptrAdd(buf, static_cast<s32>(static_cast<u32>(i) * 0x0cu));
        u8* const next = ptrAdd(cur, 0x0c);
        writePtr(cur, next);
    }
    writeU32(ptrAdd(buf, static_cast<s32>(bytes - 0x0cu)), 0u);
    writePtr(ptrAdd(list, 0x10), buf);
    writeU32(ptrAdd(list, 0x14), static_cast<u32>(capacity));
}

inline void resetPtrArray(u8* arr) {
    writeU32(ptrAdd(arr, 0x00), 0u);
    callVoid(kPtrArrayFreeBufferAddr, arr);
}

inline void destroyPtrArrayElements(u8* arr) {
    const u32 count = readU32(ptrAdd(arr, 0x00));
    u8* cur = readPtr(ptrAdd(arr, 0x08));
    u8* const end = ptrAdd(cur, static_cast<s32>(count << 2));
    while (cur != end) {
        u8* const elem = readPtr(cur);
        if (elem != nullptr) {
            vcallAt<void>(readPtr(ptrAdd(elem, 0x3c)), 0x1cu, elem, 3u);
        }
        cur = ptrAdd(cur, 4);
    }
    resetPtrArray(arr);
}

inline void drainListNodes(u8* list) {
    u8* node = readPtr(ptrAdd(list, 0x04));
    while (node != list) {
        u8* const next = readPtr(ptrAdd(node, 0x04));
        reinterpret_cast<sead::ListNode*>(node)->erase();
        writeU32(ptrAdd(list, 0x08), readU32(ptrAdd(list, 0x08)) - 1u);
        u8* const elem = ptrAdd(node, -4);
        writeU32(elem, readU32(ptrAdd(list, 0x0c)));
        writePtr(ptrAdd(list, 0x0c), elem);
        node = next;
    }
}

inline void clearObjList(u8* list) {
    drainListNodes(list);
    if (readPtr(ptrAdd(list, 0x10)) != nullptr) {
        drainListNodes(list);
        callVoid(kOperatorDeleteArrayAddr, readPtr(ptrAdd(list, 0x10)));
        writeU32(ptrAdd(list, 0x0c), 0u);
        writeU32(ptrAdd(list, 0x14), 0u);
        writeU32(ptrAdd(list, 0x10), 0u);
    }
}

inline u8* getSingletonSlot(u32 slotIdx) {
    u8* const mgr = readGuestPtr(kUiSingletonMgrGlobalAddr);
    u8* slots = readPtr(ptrAdd(mgr, 0x18));
    if (readU32(ptrAdd(mgr, 0x14)) > slotIdx) {
        slots = ptrAdd(slots, static_cast<s32>(slotIdx << 2));
    }
    return readPtr(slots);
}

inline bool isSafeStringEqual(u8* sceneStr, u32 rodataStrAddr) {
    botw::GuestLocal<std::array<u8, 0x08>> target;
    writeU32(ptrAdd(target.ptr()->data(), 0x00), rodataStrAddr);
    writeU32(ptrAdd(target.ptr()->data(), 0x04), kSafeStringVtblAddr);

    vcallAt<void>(readPtr(ptrAdd(sceneStr, 0x04)), 0x1cu, sceneStr, rodataStrAddr, 1u);
    vcallAt<void>(readPtr(ptrAdd(sceneStr, 0x04)), 0x1cu, sceneStr);
    vcallAt<void>(readPtr(ptrAdd(target.ptr()->data(), 0x04)), 0x1cu, target.ptr()->data());

    const u32 lhsAddr = readU32(ptrAdd(sceneStr, 0x00));
    const u32 rhsAddr = readU32(ptrAdd(target.ptr()->data(), 0x00));
    if (lhsAddr == rhsAddr) {
        return true;
    }
    const u8 nul = readGuestU8(kNullCharAddr);
    u8* const lhs = guestPtr(lhsAddr);
    u8* const rhs = guestPtr(rhsAddr);
    for (u32 i = 0u; i <= kMaxBoundedStringLen; ++i) {
        const u8 chL = readU8(ptrAdd(lhs, static_cast<s32>(i)));
        const u8 chR = readU8(ptrAdd(rhs, static_cast<s32>(i)));
        if (chL != chR) {
            return false;
        }
        if (chL == nul) {
            return true;
        }
    }
    return false;
}

inline void callListVirtual2C(u8* arr) {
    const u32 count = readU32(ptrAdd(arr, 0x00));
    u8* cur = readPtr(ptrAdd(arr, 0x08));
    u8* const end = ptrAdd(cur, static_cast<s32>(count << 2));
    while (cur != end) {
        u8* const item = readPtr(cur);
        vcallAt<void>(readPtr(ptrAdd(item, 0x3c)), 0x2cu, item);
        cur = ptrAdd(cur, 4);
    }
}

inline void ensureBaseRtti() {
    if (readGuestU32(kRttiBaseGuardAddr) != 0u) {
        return;
    }
    writeGuestU32(kRttiBaseGuardAddr, 1u);
    if (readGuestU32(kRttiParentGuardAddr) == 0u) {
        writeGuestU32(kRttiParentGuardAddr, 1u);
        if (readGuestU32(kRttiRootGuardAddr) == 0u) {
            writeGuestU32(kRttiRootGuardAddr, 1u);
            writeGuestU32(kRttiRootAddr, 0u);
        }
        writeGuestU32(kRttiBaseAddr, kRttiParentAddr);
        writeGuestU32(kRttiParentAddr, kRttiRootAddr);
    } else {
        writeGuestU32(kRttiBaseAddr, kRttiParentAddr);
    }
}

inline void ensureDerivedRtti(u32 guardAddr, u32 rttiAddr) {
    if (readGuestU32(guardAddr) != 0u) {
        return;
    }
    writeGuestU32(guardAddr, 1u);
    ensureBaseRtti();
    writeGuestU32(rttiAddr, kRttiBaseAddr);
}

inline u8* dynamicCastScreen(u8* obj, u32 targetRttiAddr) {
    if (obj == nullptr) {
        return nullptr;
    }
    u32 rttiAddr = vcallAt<u32>(readPtr(ptrAdd(obj, 0x10)), 0x14u, obj);
    while (rttiAddr != 0u) {
        if (rttiAddr == targetRttiAddr) {
            return obj;
        }
        rttiAddr = readGuestU32(rttiAddr);
    }
    return nullptr;
}

#endif

} // namespace detail_02eab460

namespace uking {

u8* constructWorldMapMgr_02e9dd64(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02eab460;

    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, kWorldMapMgrAllocSize);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(ptrAdd(self, 0x00), kWorldMapMgrVtblAddr);
    writeU8(ptrAdd(self, 0x14), 0u);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x18), 0xb4u);
    callVoid(kVecNewAddr, ptrAdd(self, 0x18), 0x0fu, 0x0cu, kEntryACtorAddr);
    writeU32(ptrAdd(self, 0xcc), 0u);
    writeU8(ptrAdd(self, 0xd8), 0u);
    writeU32(ptrAdd(self, 0xd4), 0xffffffffu);
    writeU32(ptrAdd(self, 0xd0), 0u);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0xdc), 0x88u);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x164), 0x88u);

    initZeroPtrArray(ptrAdd(self, 0x1ec));
    initObjList(ptrAdd(self, 0x1f8));
    initObjList(ptrAdd(self, 0x210));
    initObjList(ptrAdd(self, 0x228));
    initZeroPtrArray(ptrAdd(self, 0x240));
    initZeroPtrArray(ptrAdd(self, 0x24c));
    initZeroPtrArray(ptrAdd(self, 0x258));
    initZeroPtrArray(ptrAdd(self, 0x264));

    for (s32 off = 0x270; off <= 0x28c; off += 4) {
        writeU32(ptrAdd(self, off), 0u);
    }
    initZeroPtrArray(ptrAdd(self, 0x290));
    for (s32 off = 0x29c; off <= 0x2a8; off += 4) {
        writeU32(ptrAdd(self, off), 0u);
    }
    initZeroPtrArray(ptrAdd(self, 0x2ac));
    writeU32(ptrAdd(self, 0x2b8), 0u);
    writeU8(ptrAdd(self, 0x2bc), 0u);
    initFixedObjList5(ptrAdd(self, 0x2c0));

    initZeroPtrArray(ptrAdd(self, 0x324));
    initZeroPtrArray(ptrAdd(self, 0x330));
    initZeroPtrArray(ptrAdd(self, 0x33c));
    writeU32(ptrAdd(self, 0x348), 0u);
    writeU32(ptrAdd(self, 0x34c), 0u);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x350), 0x10u);
    initZero4Words(ptrAdd(self, 0x350));

    writeU8(ptrAdd(self, 0x368), 0u);
    const u32 zeroBits = readGuestU32(kFloatZeroAddr);
    writeU32(ptrAdd(self, 0x364), 0u);
    writeU32(ptrAdd(self, 0x360), 0u);
    initVec3Bits(ptrAdd(self, 0x36c), zeroBits);

    writeU8(ptrAdd(self, 0x37c), 0u);
    writeU8(ptrAdd(self, 0x378), 0u);
    writeU16(ptrAdd(self, 0x37a), 0u);
    writeU8(ptrAdd(self, 0x37e), 0u);
    writeU8(ptrAdd(self, 0x37d), 0u);
    u8* const defaultVec = ptrAdd(self, 0x380);
    if (defaultVec == nullptr) {
        u8* const allocated = callPtr(kOperatorNewAddr, 0x0cu);
        if (allocated != nullptr) {
            writeU32(ptrAdd(allocated, 0x08), readGuestU32(kDefaultVecZAddr));
            writeU32(ptrAdd(allocated, 0x00), readGuestU32(kDefaultVecXAddr));
            writeU32(ptrAdd(allocated, 0x04), readGuestU32(kDefaultVecYAddr));
        }
    } else {
        writeU32(ptrAdd(defaultVec, 0x08), readGuestU32(kDefaultVecZAddr));
        writeU32(ptrAdd(defaultVec, 0x00), readGuestU32(kDefaultVecXAddr));
        writeU32(ptrAdd(defaultVec, 0x04), readGuestU32(kDefaultVecYAddr));
    }

    initFixedSafeString64(ptrAdd(self, 0x38c));
    initFixedSafeString64(ptrAdd(self, 0x3d8));
    writeU32(ptrAdd(self, 0x424), readGuestU32(kDefaultScaleAddr));

    initZeroPtrArray(ptrAdd(self, 0x428));
    initObjList(ptrAdd(self, 0x434));
    initObjList(ptrAdd(self, 0x44c));
    writeU8(ptrAdd(self, 0x464), 0u);
    initZeroPtrArray(ptrAdd(self, 0x468));
    initObjList(ptrAdd(self, 0x474));
    writeU32(ptrAdd(self, 0x48c), 0u);
    initZeroPtrArray(ptrAdd(self, 0x490));
    initObjList(ptrAdd(self, 0x49c));
    writeU32(ptrAdd(self, 0x4b4), 0u);
    initObjList(ptrAdd(self, 0x4b8));
    writeU32(ptrAdd(self, 0x4d0), 0u);
    initVec4Bits(ptrAdd(self, 0x4d4), zeroBits);

    writeU8(ptrAdd(self, 0x4ec), 0u);
    const u32 oneBits = readGuestU32(kFloatOneAddr);
    writeU32(ptrAdd(self, 0x4e8), 0xffffffffu);
    writeU32(ptrAdd(self, 0x4e4), 0u);
    initColorAnimParams(ptrAdd(self, 0x4f0), zeroBits, oneBits);

    writeU32(ptrAdd(self, 0x508), 0u);
    writeU32(ptrAdd(self, 0x50c), 0u);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x510), 0xb4u);
    callVoid(kVecNewAddr, ptrAdd(self, 0x510), 0x0fu, 0x0cu, kEntryBCtorAddr);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x5c4), 0x3cu);
    writeU32(ptrAdd(self, 0x600), 0u);
    callVoid(kCriticalSectionCtorAddr, ptrAdd(self, 0x604));
    writeU32(ptrAdd(self, 0x640), 0u);
    writeU32(ptrAdd(self, 0x644), 0u);
    callVoid(kSubControllerCtorAddr, ptrAdd(self, 0x648));
    writeU8(ptrAdd(self, 0x6dc), 0u);
    writeU8(ptrAdd(self, 0x6dd), 0u);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x6e0), 0x3c0u);
    callVoid(kVecNewAddr, ptrAdd(self, 0x6e0), 0x0cu, 0x50u, kEntryCCtorAddr);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0xaa0), 0x2684u);
    callVoid(kVecNewAddr, ptrAdd(self, 0xaa0), 0x05u, 0x7b4u, kEntryDCtorAddr);
    writeU32(ptrAdd(self, 0x3124), 4u);
    callVoid(kSubFilterCtorAddr, ptrAdd(self, 0x3128));

    u8* const flagShort = ptrAdd(self, 0x3158);
    if (flagShort != nullptr) {
        writeU16(flagShort, 0u);
    } else if (u8* const allocated = callPtr(kOperatorNewAddr, 2u); allocated != nullptr) {
        writeU16(allocated, 0u);
    }
    u8* const flagWord = ptrAdd(self, 0x315c);
    if (flagWord != nullptr) {
        writeU32(flagWord, 0u);
    } else if (u8* const allocated = callPtr(kOperatorNewAddr, 4u); allocated != nullptr) {
        writeU32(allocated, 0u);
    }

    initVec2Bits(ptrAdd(self, 0x3160), zeroBits);
    initVec2Bits(ptrAdd(self, 0x3168), zeroBits);
    initVec2Bits(ptrAdd(self, 0x3170), zeroBits);

    writeU8(ptrAdd(self, 0x317c), 1u);
    writeU32(ptrAdd(self, 0x3180), 3u);
    writeU8(ptrAdd(self, 0x317d), 1u);
    writeU32(ptrAdd(self, 0x3178), readGuestU32(kDefaultZoomAddr));
    initColorAnimParams(ptrAdd(self, 0x3184), zeroBits, oneBits);

    writeU8(ptrAdd(self, 0x31a6), 0u);
    writeU8(ptrAdd(self, 0x31a4), 0u);
    writeU8(ptrAdd(self, 0x31a5), 0u);
    writeU32(ptrAdd(self, 0x319c), 0xffffffffu);
    writeU32(ptrAdd(self, 0x31a0), 2u);
    callVoid(kVecPreInitAddr, ptrAdd(self, 0x31a8), 0x18u);
    callVoid(kVecNewAddr, ptrAdd(self, 0x31a8), 3u, 8u, kEntryECtorAddr);

    writeU32(ptrAdd(self, 0x31c0), 0xffffffffu);
    writeU32(ptrAdd(self, 0x31c4), 2u);
    writeU32(ptrAdd(self, 0x31c8), 0xffffffffu);
    u8* const triState = ptrAdd(self, 0x31cc);
    u8* const triTarget = triState != nullptr ? triState : callPtr(kOperatorNewAddr, 0x0cu);
    if (triTarget != nullptr) {
        writeU32(ptrAdd(triTarget, 0x08), 0xffffffffu);
        writeU32(ptrAdd(triTarget, 0x04), 5u);
        writeU32(ptrAdd(triTarget, 0x00), 0xffffffffu);
    }

    writeU8(ptrAdd(self, 0x31e4), 0u);
    writeU32(ptrAdd(self, 0x31e0), 2u);
    writeU32(ptrAdd(self, 0x31d8), 1u);
    writeU32(ptrAdd(self, 0x31dc), 2u);
    writeU8(ptrAdd(self, 0x31e5), 10u);
    writeU32(ptrAdd(self, 0x31e8), readGuestU32(kSubConfigAAddr));
    writeU32(ptrAdd(self, 0x31ec), readGuestU32(kSubConfigBAddr));

    u8* const tailVec = ptrAdd(self, 0x31f0);
    u8* const tailTarget = tailVec != nullptr ? tailVec : callPtr(kOperatorNewAddr, 8u);
    if (tailTarget != nullptr) {
        const u32 boundBits = readGuestU32(kDefaultBoundsAddr);
        writeU32(ptrAdd(tailTarget, 0x04), boundBits);
        writeU32(ptrAdd(tailTarget, 0x00), boundBits);
    }

    writeU32(ptrAdd(self, 0x31f8), 100u);
    for (u32 i = 0u; i < kCategoryCount; ++i) {
        writeU32(ptrAdd(self, static_cast<s32>(0xdcu + i * 4u)), 0u);
    }
    for (u32 i = 0u; i < kCategoryCount; ++i) {
        writeU32(ptrAdd(self, static_cast<s32>(0x164u + i * 4u)), 0u);
    }
    for (u32 i = 0u; i < 15u; ++i) {
        writeU32(ptrAdd(self, static_cast<s32>(0x5c4u + i * 4u)), 0xffffffffu);
    }
    return self;
#else
    return self;
#endif
}

void allocWorldMapBuffers_02e9f418(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02eab460;

    u8* const counts = ptrAdd(self, 0xdc);
    s32 totalBase = 0;
    for (u32 idx = 0u; idx < kCategoryCount; ++idx) {
        if (idx == 28u || idx == 29u) {
            continue;
        }
        totalBase = static_cast<s32>(static_cast<u32>(totalBase) +
                                     static_cast<u32>(getCategoryCount(counts, idx)));
    }

    if (totalBase > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x1ec), totalBase, heap, 4u);
        allocObjListPool(ptrAdd(self, 0x1f8), totalBase, heap);
        allocObjListPool(ptrAdd(self, 0x210), totalBase, heap);
        allocObjListPool(ptrAdd(self, 0x228), totalBase, heap);
    }

    s32 totalFiltered = 0;
    botw::GuestLocal<botw::be<u32>> idxLocal;
    for (u32 idx = 0u; idx < kCategoryCount; ++idx) {
        *idxLocal.ptr() = idx;
        if (callU32(kIsFilterCategoryEnabledAddr, self, idxLocal.ptr()) == 0u) {
            continue;
        }
        totalFiltered = static_cast<s32>(static_cast<u32>(totalFiltered) +
                                         static_cast<u32>(getCategoryCount(counts, idx)));
    }
    if (totalFiltered > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x240), totalFiltered, heap, 4u);
    }

    if (const s32 count = getCategoryCount(counts, 2u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x24c), count, heap, 4u);
    }
    if (const s32 count = getCategoryCount(counts, 17u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x258), count, heap, 4u);
    }
    if (const s32 count = getCategoryCount(counts, 3u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x264), count, heap, 4u);
    }
    if (const s32 count = getCategoryCount(counts, 18u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x290), count, heap, 4u);
    }
    if (const s32 count = getCategoryCount(counts, 22u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x2ac), count, heap, 4u);
        writeU32(ptrAdd(self, 0x2b8), 0u);
    }
    if (const s32 count = getCategoryCount(counts, 23u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x324), count, heap, 4u);
    }
    if (const s32 count = getCategoryCount(counts, 24u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x330), count, heap, 4u);
    }
    if (const s32 count = getCategoryCount(counts, 25u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x33c), count, heap, 4u);
    }

    if (const s32 count = getCategoryCount(counts, 28u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x468), count, heap, 4u);
        allocObjListPool(ptrAdd(self, 0x474), count, heap);
    }
    if (const s32 count = getCategoryCount(counts, 27u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x428), count, heap, 4u);
        allocObjListPool(ptrAdd(self, 0x434), count, heap);
        allocObjListPool(ptrAdd(self, 0x44c), count, heap);
    }
    if (const s32 count = getCategoryCount(counts, 29u); count > 0) {
        callVoid(kPtrArrayAllocBufferAddr, ptrAdd(self, 0x490), count, heap, 4u);
        allocObjListPool(ptrAdd(self, 0x49c), count, heap);
    }

    const u32 sumCombined = static_cast<u32>(getCategoryCount(counts, 28u)) +
                            static_cast<u32>(getCategoryCount(counts, 29u)) +
                            static_cast<u32>(getCategoryCount(counts, 30u));
    if (static_cast<s32>(sumCombined) > 0) {
        allocObjListPool(ptrAdd(self, 0x4b8), static_cast<s32>(sumCombined), heap);
    }
#else
    (void)self;
    (void)heap;
#endif
}

void updateWorldMapMgr_02ea4aa8(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02eab460;

    if (readU8(ptrAdd(self, 0x14)) == 0u) {
        return;
    }

    u8* const screen46 = getSingletonSlot(0x2eu);
    if (readGuestU32(kSlot46TypeInitGuardAddr) == 0u) {
        writeGuestU32(kSlot46TypeInitGuardAddr, 1u);
        writeGuestU32(kSlot46TypeNamePtrAddr, kScreenTypeNameAddr);
    }

    bool shouldFlushFocus = true;
    if (screen46 != nullptr) {
        u8* const vtbl = readPtr(ptrAdd(screen46, 0x0c));
        if (vcallAt<u32>(vtbl, 0x14u, screen46, kSlot46TypeNamePtrAddr) != 0u &&
            callU32(kIsScreenActiveAddr, screen46) == 0u) {
            shouldFlushFocus = false;
        }
    }
    if (shouldFlushFocus && readU8(ptrAdd(self, 0x378)) != 0u) {
        callVoid(kFlushMapFocusAddr, self, ptrAdd(self, 0x36c));
        writeU8(ptrAdd(self, 0x378), 0u);
    }

    const u32 zeroBits = readGuestU32(kFloatZeroAddr);
    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    if (readU8(ptrAdd(self, 0x37c)) == 0u &&
        (readU32(ptrAdd(readGuestPtr(kGameModeMgrGlobalAddr), 0x78)) >> 8) >= 2u &&
        callU32(kIsZoomLockedAddr, ptrAdd(self, 0x350)) == 0u &&
        isSafeStringEqual(callPtr(kGetCurrentSceneNameAddr), kMainFieldSceneAddr)) {
        botw::GuestLocal<std::array<u8, 0x0cu>> playerPos;
        u8* const posPtr = playerPos.ptr()->data();
        writeU32(ptrAdd(posPtr, 0x00), zeroBits);
        writeU32(ptrAdd(posPtr, 0x04), zeroBits);
        writeU32(ptrAdd(posPtr, 0x08), zeroBits);
        callVoid(kQueryPlayerPosAddr, posPtr, 0u);
        if (readF32(ptrAdd(posPtr, 0x00)) != zeroF || readF32(ptrAdd(posPtr, 0x04)) != zeroF ||
            readF32(ptrAdd(posPtr, 0x08)) != zeroF) {
            callVoid(kSetMapTargetPosAddr, self, 0x2au, posPtr, 0u);
            callVoid(kUpdateMapFocusPosAddr, self, posPtr);
            writeU8(ptrAdd(self, 0x368), 1u);
        }
    }

    callVoid(kUpdateMapStateAddr, self);
    callVoid(kNoopVirtualAddr, self);
    writeU8(ptrAdd(self, 0xd8), 0u);

    u8* const hudFlags = readPtr(readPtr(ptrAdd(readGuestPtr(kHudFlagMgrGlobalAddr), 0x710)));
    if (readU32(ptrAdd(hudFlags, 0xf4)) != 0u) {
        u8* const pinMgr = readGuestPtr(kPinListMgrGlobalAddr);
        u8* const endNode = ptrAdd(pinMgr, 0x3fa00);
        u8* cur = ptrAdd(readPtr(ptrAdd(pinMgr, 0x3fa98)), -0x94);
        while (cur != endNode) {
            const u8 nul = readGuestU8(kNullCharAddr);
            botw::GuestLocal<u8> pinActive;
            *pinActive.ptr() = 0u;
            if (readU8(readPtr(cur)) != nul &&
                callU32(kIsPinEntryActiveAddr, pinActive.ptr(), cur) != 0u) {
                writeU8(ptrAdd(self, 0xd8), 1u);
                break;
            }
            cur = ptrAdd(readPtr(ptrAdd(cur, 0x98)), -0x94);
        }
    }

    u8* screen42 = getSingletonSlot(0x2au);
    if (readGuestU32(kSlot42TypeInitGuardAddr) == 0u) {
        writeGuestU32(kSlot42TypeInitGuardAddr, 1u);
        writeGuestU32(kSlot42TypeNamePtrAddr, kScreenTypeNameAddr);
    }
    if (screen42 != nullptr) {
        u8* const vtbl = readPtr(ptrAdd(screen42, 0x0c));
        if (vcallAt<u32>(vtbl, 0x14u, screen42, kSlot42TypeNamePtrAddr) == 0u) {
            screen42 = nullptr;
        }
    }

    if (screen42 == nullptr || callU32(kIsScreenActiveAddr, screen42) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> fallbackPos;
        u8* const posPtr = fallbackPos.ptr()->data();
        writeU32(ptrAdd(posPtr, 0x00), zeroBits);
        writeU32(ptrAdd(posPtr, 0x04), zeroBits);
        writeU32(ptrAdd(posPtr, 0x08), zeroBits);
        callVoid(kQueryFallbackPosAddr, posPtr, 0u);

        u8* const target = readPtr(ptrAdd(self, 0x348));
        botw::GuestLocal<std::array<u8, 0x0cu>> savedVec;
        u8* const savedPtr = savedVec.ptr()->data();
        copyVec3Raw(savedPtr, guestPtr(kZeroVec3Addr));
        if (target != nullptr) {
            copyVec3Raw(savedPtr, ptrAdd(target, 0x18));
            vcallAt<void>(readPtr(ptrAdd(target, 0x3c)), 0xbcu, target, posPtr);
        }

        u8* const hudFlagsNow =
            readPtr(readPtr(ptrAdd(readGuestPtr(kHudFlagMgrGlobalAddr), 0x710)));
        if (readU32(ptrAdd(hudFlagsNow, 0xf4)) != 0u || readU32(ptrAdd(hudFlagsNow, 0x108)) != 0u) {
            callListVirtual2C(ptrAdd(self, 0x24c));
            callListVirtual2C(ptrAdd(self, 0x258));
        }
        callListVirtual2C(ptrAdd(self, 0x490));
        if (target != nullptr) {
            callVoid(kRestoreTargetVecAddr, target, savedPtr);
        }
    }

    if ((readU32(ptrAdd(readGuestPtr(kGameModeMgrGlobalAddr), 0x78)) >> 8) < 2u ||
        readU8(ptrAdd(self, 0x37d)) != 0u || screen42 == nullptr) {
        return;
    }
    if (callU32(kIsScreenActiveAddr, screen42) == 0u && callU32(kIsTrailPausedAddr, self) != 0u) {
        return;
    }
    if (callU32(kIsEventBlockedAddr, readGuestU32(kTrailBlockFlagGlobalAddr)) != 0u) {
        return;
    }

    if (isSafeStringEqual(callPtr(kGetCurrentSceneNameAddr), kMainFieldSceneAddr)) {
        const s16 counter = readS16(ptrAdd(self, 0x37a));
        if (counter <= 120) {
            writeU16(ptrAdd(self, 0x37a), static_cast<u16>(static_cast<u32>(counter) + 1u));
            return;
        }
        botw::GuestLocal<std::array<u8, 0x0cu>> trailPos;
        u8* const posPtr = trailPos.ptr()->data();
        writeU32(ptrAdd(posPtr, 0x00), zeroBits);
        writeU32(ptrAdd(posPtr, 0x04), zeroBits);
        writeU32(ptrAdd(posPtr, 0x08), zeroBits);
        callVoid(kQueryMainFieldTrailPosAddr, posPtr);
        if (u8* const mapData = readPtr(ptrAdd(screen42, 0x1b68)); mapData != nullptr) {
            callVoid(kRecordMapTrailPointAAddr, readF32(ptrAdd(posPtr, 0x00)),
                     readF32(ptrAdd(posPtr, 0x08)), ptrAdd(mapData, 0x8608), 0u);
        }
        writeU16(ptrAdd(self, 0x37a), 0u);
        return;
    }

    const bool usePointA = !isSafeStringEqual(callPtr(kGetCurrentSceneNameAddr), kAltSceneAddr);
    const s16 counter = readS16(ptrAdd(self, 0x37a));
    if (counter <= 120) {
        writeU16(ptrAdd(self, 0x37a), static_cast<u16>(static_cast<u32>(counter) + 1u));
        return;
    }
    botw::GuestLocal<std::array<u8, 0x0cu>> trailPos;
    u8* const posPtr = trailPos.ptr()->data();
    writeU32(ptrAdd(posPtr, 0x00), zeroBits);
    writeU32(ptrAdd(posPtr, 0x04), zeroBits);
    writeU32(ptrAdd(posPtr, 0x08), zeroBits);
    callVoid(kQueryAltTrailPosAddr, self, posPtr);
    if (u8* const mapData = readPtr(ptrAdd(screen42, 0x1b68)); mapData != nullptr) {
        const u32 recordAddr = usePointA ? kRecordMapTrailPointAAddr : kRecordMapTrailPointBAddr;
        callVoid(recordAddr, readF32(ptrAdd(posPtr, 0x00)), readF32(ptrAdd(posPtr, 0x08)),
                 ptrAdd(mapData, 0x8608), 0u);
    }
    writeU16(ptrAdd(self, 0x37a), 0u);
#else
    (void)self;
#endif
}

void resolveMapUiSingletons_02ea6d5c(u8* mgr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02eab460;

    u8* screen0 = callPtr(kGetMapScreenAddr, mgr, 0u, 0u);
    ensureBaseRtti();
    screen0 = dynamicCastScreen(screen0, kRttiBaseAddr);
    ensureDerivedRtti(kRttiDerived0GuardAddr, kRttiDerived0Addr);
    writeGuestU32(kMapScreen0GlobalAddr,
                  guestAddrOf(dynamicCastScreen(screen0, kRttiDerived0Addr)));

    u8* screen1 = callPtr(kGetMapScreenAddr, mgr, 1u, 0u);
    ensureBaseRtti();
    screen1 = dynamicCastScreen(screen1, kRttiBaseAddr);
    ensureDerivedRtti(kRttiDerived1GuardAddr, kRttiDerived1Addr);
    writeGuestU32(kMapScreen1GlobalAddr,
                  guestAddrOf(dynamicCastScreen(screen1, kRttiDerived1Addr)));

    u8* screen3 = callPtr(kGetMapScreenAddr, mgr, 3u, 0u);
    ensureBaseRtti();
    screen3 = dynamicCastScreen(screen3, kRttiBaseAddr);
    ensureDerivedRtti(kRttiDerived2GuardAddr, kRttiDerived2Addr);
    writeGuestU32(kMapScreen3GlobalAddr,
                  guestAddrOf(dynamicCastScreen(screen3, kRttiDerived2Addr)));
#else
    (void)mgr;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02e9dd64, &uking::constructWorldMapMgr_02e9dd64);
BOTW_EXPORT(0x02e9f418, &uking::allocWorldMapBuffers_02e9f418);
BOTW_EXPORT(0x02ea4aa8, &uking::updateWorldMapMgr_02ea4aa8);
BOTW_EXPORT(0x02ea6d5c, &uking::resolveMapUiSingletons_02ea6d5c);
