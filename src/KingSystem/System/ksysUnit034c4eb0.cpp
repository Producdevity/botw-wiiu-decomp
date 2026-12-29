#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace ksys {

namespace detail_034c4eb0 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnOperatorNewAligned = 0x0308e5a0u;
constexpr u32 kFnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kFnLayerBitIdx = 0x0332ebe4u;
constexpr u32 kFnLayerBitMask = 0x0332ec0cu;
constexpr u32 kFnSetNodeParamB = 0x0348db04u;
constexpr u32 kFnSetNodeParamA = 0x0348e490u;
constexpr u32 kFnCheckPortConstraint = 0x034b8e78u;
constexpr u32 kFnCheckPortExtra = 0x034b8f80u;
constexpr u32 kFnCreateCollisionGroup = 0x034cecf8u;
constexpr u32 kFnGetFilterPairKey = 0x035e96f8u;
constexpr u32 kFnGetFilterPairWeight = 0x035e9730u;
constexpr u32 kFnHandleGetResource = 0x037e61a8u;
constexpr u32 kFnAllocContactHandle = 0x037fffe0u;
constexpr u32 kFnAttachResourceBody = 0x0380e8ecu;
constexpr u32 kFnSetSub58Time = 0x0380f23cu;
constexpr u32 kFnSetSub58Param = 0x0380f720u;
constexpr u32 kFnSetSub58Group = 0x0380f754u;
constexpr u32 kFnFindSub58Node = 0x03812978u;
constexpr u32 kFnConstructFilterEntry = 0x038d2f50u;
constexpr u32 kFnInitFilterEntry = 0x038d3210u;
constexpr u32 kFnAddFilterPair = 0x038d389cu;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kCapMaskInitGuardAddr = 0x105550f0u;
constexpr u32 kCapMaskTableAddr = 0x10555100u;

constexpr u32 kRttiNameRagdollAddr = 0x102cc43cu;
constexpr u32 kFloatOneAddr = 0x102cc55cu;
constexpr u32 kStrContactTagBAddr = 0x102cc560u;
constexpr u32 kStrContactSubAddr = 0x102cc570u;
constexpr u32 kStrContactTagAAddr = 0x102cc584u;
constexpr u32 kFloatLoEpsAddr = 0x102cc5acu;
constexpr u32 kFloatHiEpsAddr = 0x102cc5b0u;
constexpr u32 kStrFilterNameAAddr = 0x102cc604u;
constexpr u32 kStrFilterNameBAddr = 0x102cc614u;
constexpr u32 kContactBodyVtblAddr = 0x102cc710u;

constexpr u32 kDefaultHeapMgrPtrAddr = 0x1046c8b0u;
constexpr u32 kPhysicsMgrPtrAddr = 0x1047c3d8u;

constexpr u32 kRttiGuardRagdollAddr = 0x10485eecu;
constexpr u32 kRttiTypeRagdollAddr = 0x104868ecu;
constexpr u32 kFilterInitObjAddr = 0x10549fecu;

constexpr s32 kMaxSafeStrLen = 0x80000;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

struct PsPair {
    f32 x;
    f32 y;
};

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeS32(u8* ptr, s32 val) { writeU32(ptr, static_cast<u32>(val)); }

inline void writeF32(u8* ptr, f32 val) { writeU32(ptr, std::bit_cast<u32>(val)); }

inline void writePtr(u8* ptr, u8* val) {
    const botw::gptr<u8> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) {
    return static_cast<u8*>(*botw::guest_to_host<botw::gptr<u8>>(addr));
}

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallAt(u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
    u8* const vtbl = readPtr(addOffset(obj, vptrOffset));
    const u32 fnAddr = readU32(addOffset(vtbl, slotOffset));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline PsPair unpackPsPair(u64 packed) {
    return PsPair{
        std::bit_cast<f32>(static_cast<u32>(packed >> 32u)),
        std::bit_cast<f32>(static_cast<u32>(packed)),
    };
}

inline PsPair readPair(const u8* ptr) {
    return PsPair{readF32(ptr), readF32(addOffset(ptr, 0x04u))};
}

inline void writePair(u8* ptr, PsPair val) {
    writeF32(ptr, val.x);
    writeF32(addOffset(ptr, 0x04u), val.y);
}

inline void copyVec4(u8* dst, const u8* src) {
    writeU32(addOffset(dst, 0x00u), readU32(addOffset(src, 0x00u)));
    writeU32(addOffset(dst, 0x04u), readU32(addOffset(src, 0x04u)));
    writeU32(addOffset(dst, 0x08u), readU32(addOffset(src, 0x08u)));
    writeU32(addOffset(dst, 0x0cu), readU32(addOffset(src, 0x0cu)));
}

inline PsPair splatPs(f32 val) { return PsPair{val, val}; }

inline f32 psNegScalar(f32 val) {
    return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u);
}

inline PsPair psNeg(PsPair val) { return PsPair{psNegScalar(val.x), psNegScalar(val.y)}; }

inline PsPair psAdd(PsPair a, PsPair b) { return PsPair{a.x + b.x, a.y + b.y}; }

inline PsPair psSub(PsPair a, PsPair b) { return PsPair{a.x - b.x, a.y - b.y}; }

inline PsPair psMul(PsPair a, PsPair b) { return PsPair{a.x * b.x, a.y * b.y}; }

inline PsPair psMulS0(PsPair a, PsPair b) { return PsPair{a.x * b.x, a.y * b.x}; }

inline f32 selectNonNeg(f32 cond, f32 ifNonNeg, f32 ifNeg) {
    return cond >= 0.0f ? ifNonNeg : ifNeg;
}

inline PsPair psSel(PsPair cond, PsPair ifNonNeg, PsPair ifNeg) {
    return PsPair{
        selectNonNeg(cond.x, ifNonNeg.x, ifNeg.x),
        selectNonNeg(cond.y, ifNonNeg.y, ifNeg.y),
    };
}

inline f32 dot3Ps(PsPair xyA, PsPair zwA, PsPair xyB, PsPair zwB) {
    const f32 xy0 = xyA.x * xyB.x;
    const f32 xy1 = xyA.y * xyB.y;
    return std::fmaf(zwA.x, zwB.x, xy0) + xy1;
}

inline f32 invSqrtOneHalf(f32 value, f32 halfConst, f32 oneConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estF = static_cast<f32>(est);
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 refine = -std::fmaf(value, estSq, -oneConst);
    return std::fmaf(refine, halfEst, estF);
}

inline f32 invRecip(f32 value, f32 oneConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 est = static_cast<f32>(1.0 / static_cast<f64>(value));
    const f32 refine = -std::fmaf(est, value, -oneConst);
    return std::fmaf(refine, est, est);
}

inline void initCapMaskTable(u32 trueBits, u32 falseBits) {
    writeGuestU32(kCapMaskInitGuardAddr, 1u);
    u8* const table = guestPtr(kCapMaskTableAddr);
    for (u32 idx = 0u; idx < 16u; ++idx) {
        const u32 off = idx * 0x10u;
        writeU32(addOffset(table, off + 0x00u), (idx & 1u) != 0u ? trueBits : falseBits);
        writeU32(addOffset(table, off + 0x04u), (idx & 2u) != 0u ? trueBits : falseBits);
        writeU32(addOffset(table, off + 0x08u), (idx & 4u) != 0u ? trueBits : falseBits);
        writeU32(addOffset(table, off + 0x0cu), (idx & 8u) != 0u ? trueBits : falseBits);
    }
}

inline void initZeroPair(u8* pair) {
    writeU32(addOffset(pair, 0x04u), 0u);
    writeU32(addOffset(pair, 0x00u), 0u);
}

inline void initZeroTriple(u8* triple) {
    writeU32(addOffset(triple, 0x04u), 0u);
    writeU32(addOffset(triple, 0x00u), 0u);
    writeU32(addOffset(triple, 0x08u), 0u);
}

inline void initListHead(u8* head) {
    writePtr(addOffset(head, 0x04u), head);
    writeU32(addOffset(head, 0x08u), 0u);
    writePtr(addOffset(head, 0x00u), head);
}

inline s32 safeStrLen(const u8* str, u8 nul) {
    for (s32 len = 0; len <= kMaxSafeStrLen; ++len) {
        if (readU8(addOffset(str, static_cast<u32>(len))) == nul) {
            return len;
        }
    }
    return 0;
}

inline bool safeStrEqual(u8* lhs, u8* rhs, u8 nul) {
    vcallAt<void>(lhs, 0x04u, 0x1cu);
    vcallAt<void>(lhs, 0x04u, 0x1cu);
    const u8* const lhsPtr = readPtr(lhs);
    vcallAt<void>(rhs, 0x04u, 0x1cu);
    const u8* const rhsPtr = readPtr(rhs);
    if (lhsPtr == rhsPtr) {
        return true;
    }

    const u8* const curLhsStart = readPtr(lhs);
    const u8* const curRhsStart = readPtr(rhs);
    for (s32 idx = 0; idx <= kMaxSafeStrLen; ++idx) {
        const u8 chLhs = readU8(addOffset(curLhsStart, static_cast<u32>(idx)));
        const u8 chRhs = readU8(addOffset(curRhsStart, static_cast<u32>(idx)));
        if (chLhs != chRhs) {
            return false;
        }
        if (chLhs == nul) {
            return true;
        }
    }
    return false;
}

inline bool safeStrContains(u8* haystack, u8* needle, u8 nul) {
    vcallAt<void>(haystack, 0x04u, 0x1cu);
    const s32 hayLen = safeStrLen(readPtr(haystack), nul);
    vcallAt<void>(needle, 0x04u, 0x1cu);
    const s32 needleLen = safeStrLen(readPtr(needle), nul);
    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0) {
        return false;
    }

    botw::GuestLocal<GuestSafeString> subStr{};
    for (s32 pos = 0; pos <= maxStart; ++pos) {
        subStr->cstr = readU32(haystack) + static_cast<u32>(pos);
        subStr->vtbl = kSafeStringVtblAddr;
        u8* const subObj = botw::guest_to_host<u8>(botw::host_to_guest(subStr.ptr()));
        vcallAt<void>(subObj, 0x04u, 0x1cu);
        vcallAt<void>(subObj, 0x04u, 0x1cu);
        const u8* const subPtr = readPtr(subObj);
        vcallAt<void>(needle, 0x04u, 0x1cu);
        const u8* const patPtr = readPtr(needle);
        if (subPtr == patPtr || needleLen <= 0) {
            return true;
        }

        const u8* const curSub = readPtr(subObj);
        const u8* const curPat = readPtr(needle);
        bool matched = true;
        for (s32 idx = 0; idx < needleLen; ++idx) {
            const u8 chSub = readU8(addOffset(curSub, static_cast<u32>(idx)));
            const u8 chPat = readU8(addOffset(curPat, static_cast<u32>(idx)));
            if (chSub != chPat) {
                matched = false;
                break;
            }
            if (chSub == nul) {
                break;
            }
        }
        if (matched) {
            return true;
        }
    }
    return false;
}

inline void setCollisionLayerBit(u8* group, u32 bitId) {
    botw::GuestLocal<botw::be<u32>> maskArg{};
    *maskArg.ptr() = bitId;
    const u32 bitMask = callU32(kFnLayerBitMask, maskArg.ptr());

    botw::GuestLocal<botw::be<u32>> wordArg{};
    *wordArg.ptr() = bitId;
    const u32 wordIdx = callU32(kFnLayerBitIdx, wordArg.ptr());

    u8* const setPtr = addOffset(group, wordIdx < 2u ? 0x0cu + wordIdx * 4u : 0x0cu);
    writeU32(setPtr, readU32(setPtr) | bitMask);
    u8* const clrPtr = addOffset(group, wordIdx < 2u ? 0x14u + wordIdx * 4u : 0x14u);
    writeU32(clrPtr, readU32(clrPtr) & ~bitMask);
}

inline bool checkFilterGroupRange(u32 maskA, u32 maskB) {
    const u32 groupA = (maskA >> 16u) & 0x3ffu;
    const u32 groupB = (maskB >> 16u) & 0x3ffu;
    if ((groupA != 0u && groupA < 16u) || (groupB != 0u && groupB < 16u)) {
        return false;
    }
    return true;
}

inline bool checkPortPairConstraints(const u8* self, u32 maskA, u32 maskB, u32 layerA, u32 layerB) {
    // 0x034b8e78 and 0x034b8f80 return their 1-byte bool result in the MSB of r3.
    if ((callU32(kFnCheckPortConstraint, self, maskA, maskB, layerA, layerB) >> 24u) == 0u) {
        return false;
    }
    if ((callU32(kFnCheckPortExtra, self, maskA, maskB, layerA, layerB) >> 24u) == 0u) {
        return false;
    }
    return true;
}
#endif

} // namespace detail_034c4eb0

u8* constructContactBody_034bbe98(u8* self, u8* nameA, u8* nameB, u8* owner) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_034c4eb0;

    if (self == nullptr) {
        self = callPtr(kFnOperatorNew, 0xe0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(addOffset(self, 0x00u), kContactBodyVtblAddr);
    writeU32(addOffset(self, 0x08u), kSafeStringVtblAddr);
    writeU32(addOffset(self, 0x04u), readU32(nameA));
    writePtr(addOffset(self, 0x0cu), owner);
    writeU32(addOffset(self, 0x10u), 0u);
    writeU32(addOffset(self, 0x14u), 0u);
    writeU32(addOffset(self, 0x18u), 0u);
    writeU32(addOffset(self, 0x1cu), readGuestU32(kFloatOneAddr));
    writeU32(addOffset(self, 0x20u), 0u);

    initZeroTriple(addOffset(self, 0x24u));
    initZeroTriple(addOffset(self, 0x30u));
    initZeroTriple(addOffset(self, 0x3cu));
    initZeroPair(addOffset(self, 0x48u));

    writeU32(addOffset(self, 0x50u), 0u);
    writeU32(addOffset(self, 0x54u), 0u);
    writeU32(addOffset(self, 0x58u), 0u);
    initZeroPair(addOffset(self, 0x5cu));

    for (u32 off = 0x64u; off <= 0x8cu; off += 4u) {
        writeU32(addOffset(self, off), 0u);
    }
    initZeroPair(addOffset(self, 0x90u));
    writeU16(addOffset(self, 0x98u), 0u);
    writeU8(addOffset(self, 0x9au), 0xffu);
    initZeroTriple(addOffset(self, 0x9cu));
    writeU32(addOffset(self, 0xa8u), 0u);
    writeU32(addOffset(self, 0xacu), 0u);
    initZeroPair(addOffset(self, 0xb0u));
    initListHead(addOffset(self, 0xb8u));
    initListHead(addOffset(self, 0xc4u));

    const u8 nul = readGuestU8(kNullCharAddr);
    botw::GuestLocal<GuestSafeString> tagStr{};
    u8* const tagObj = botw::guest_to_host<u8>(botw::host_to_guest(tagStr.ptr()));

    tagStr->cstr = kStrContactTagAAddr;
    tagStr->vtbl = kSafeStringVtblAddr;
    u32 flags = readU32(addOffset(self, 0x10u));
    if (safeStrEqual(nameB, tagObj, nul)) {
        flags |= 0x200u;
    } else {
        flags &= ~0x200u;
    }
    writeU32(addOffset(self, 0x10u), flags);

    tagStr->cstr = kStrContactTagBAddr;
    tagStr->vtbl = kSafeStringVtblAddr;
    const bool matchesTagB = safeStrEqual(nameB, tagObj, nul);
    flags = readU32(addOffset(self, 0x10u));
    if (matchesTagB) {
        flags |= 0x100u;
    } else {
        flags &= ~0x100u;
    }
    if ((flags & 0x300u) != 0u) {
        flags |= 0x80u;
    } else {
        flags &= ~0x80u;
    }
    writeU32(addOffset(self, 0x10u), flags);

    tagStr->cstr = kStrContactSubAddr;
    tagStr->vtbl = kSafeStringVtblAddr;
    const bool hasSub = safeStrContains(nameA, tagObj, nul);
    flags = readU32(addOffset(self, 0x10u));
    if (hasSub) {
        flags |= 0x400u;
    } else {
        flags &= ~0x400u;
    }
    writeU32(addOffset(self, 0x10u), flags);

    const u8* const own = readPtr(addOffset(self, 0x0cu));
    const bool skipAlloc =
        (readU8(addOffset(own, 0xccu)) == 0u) ||
        (readS32(addOffset(own, 0x6cu)) <= 0 && readU8(addOffset(own, 0x7cu)) == 0u &&
         readU8(addOffset(own, 0x8cu)) == 0u) ||
        ((flags & 0x80u) != 0u);
    if (skipAlloc) {
        writeU32(addOffset(self, 0xd0u), 0u);
        writeU32(addOffset(self, 0xd4u), 0u);
    } else {
        u8* const mgr = readGuestPtr(kPhysicsMgrPtrAddr);
        u8* const slot0 = callPtr(kFnAllocContactHandle, mgr, 0u, 0u);
        writePtr(addOffset(self, 0xd0u), slot0);
        u8* const slot1 = callPtr(kFnAllocContactHandle, mgr, 1u, 0u);
        writePtr(addOffset(self, 0xd4u), slot1);

        vcallAt<void>(nameA, 0x04u, 0x1cu);
        writeU32(addOffset(readPtr(addOffset(self, 0xd0u)), 0x00u), readU32(nameA));
        vcallAt<void>(nameA, 0x04u, 0x1cu);
        writeU32(addOffset(readPtr(addOffset(self, 0xd4u)), 0x00u), readU32(nameA));
        vcallAt<void>(nameB, 0x04u, 0x1cu);
        writeU32(addOffset(readPtr(addOffset(self, 0xd0u)), 0x04u), readU32(nameB));
        vcallAt<void>(nameB, 0x04u, 0x1cu);
        writeU32(addOffset(readPtr(addOffset(self, 0xd4u)), 0x04u), readU32(nameB));
    }

    writeU32(addOffset(self, 0xd8u), readU32(addOffset(self, 0xd0u)));
    writeU32(addOffset(self, 0xdcu), readU32(addOffset(self, 0xd4u)));
    return self;
#else
    (void)self;
    (void)nameA;
    (void)nameB;
    (void)owner;
    return nullptr;
#endif
}

bool initRagdollOrClothBody_034bed40(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_034c4eb0;

    u8* const owner = readPtr(addOffset(self, 0x0cu));
    u8* const resHolder = readPtr(addOffset(owner, 0x34u));
    if (resHolder == nullptr) {
        return false;
    }

    u8* const resObj = callPtr(kFnHandleGetResource, readPtr(addOffset(self, 0x68u)));
    if (readGuestU32(kRttiGuardRagdollAddr) == 0u) {
        writeGuestU32(kRttiGuardRagdollAddr, 1u);
        writeGuestU32(kRttiTypeRagdollAddr, kRttiNameRagdollAddr);
    }
    if (resObj == nullptr ||
        vcallAt<u32>(resObj, 0x00u, 0x0cu, guestPtr(kRttiTypeRagdollAddr)) == 0u) {
        return false;
    }
    if (callU32(kFnAttachResourceBody, readPtr(addOffset(self, 0x58u)), resHolder, resObj,
                readU32(addOffset(self, 0x18u)), heap) == 0u) {
        return false;
    }

    u8* const group =
        callPtr(kFnCreateCollisionGroup, heap, 0x80u, guestPtr(kFilterInitObjAddr), 0u, 0u, 0u);
    writePtr(addOffset(self, 0x64u), group);
    setCollisionLayerBit(readPtr(addOffset(self, 0x64u)), 8u);
    setCollisionLayerBit(readPtr(addOffset(self, 0x64u)), 2u);
    setCollisionLayerBit(readPtr(addOffset(self, 0x64u)), 10u);
    setCollisionLayerBit(readPtr(addOffset(self, 0x64u)), 9u);
    callVoid(kFnSetSub58Group, readPtr(addOffset(self, 0x58u)), readPtr(addOffset(self, 0x64u)));

    const f32 timeVal = readF32(addOffset(self, 0x1cu));
    const f32 diff = timeVal - readGuestF32(kFloatOneAddr);
    if (diff < readGuestF32(kFloatLoEpsAddr) || diff > readGuestF32(kFloatHiEpsAddr)) {
        callVoid(kFnSetSub58Time, readPtr(addOffset(self, 0x58u)), timeVal);
    }
    callVoid(kFnSetSub58Param, readPtr(addOffset(self, 0x58u)), readU32(addOffset(self, 0x20u)));

    const u8* const cfgA = readPtr(addOffset(self, 0x6cu));
    const s32 count = cfgA != nullptr ? readS32(addOffset(cfgA, 0x240u)) + 2 : 2;
    if (count > 0) {
        u8* const allocHeap =
            heap != nullptr ? heap
                            : callPtr(kFnGetCurrentHeap, readGuestPtr(kDefaultHeapMgrPtrAddr));
        u8* const arr = vcallAt<u8*>(allocHeap, 0x0cu, 0x34u, static_cast<u32>(count) << 2u, 4u);
        if (arr != nullptr) {
            writePtr(addOffset(self, 0x60u), arr);
            writeS32(addOffset(self, 0x5cu), count);
        }
    }

    for (u32 idx = 0u; static_cast<s32>(idx) < count; ++idx) {
        u8* slot = readPtr(addOffset(self, 0x60u));
        if (idx < readU32(addOffset(self, 0x5cu))) {
            slot = addOffset(slot, idx << 2u);
        }
        u8* const rawObj = callPtr(kFnOperatorNewAligned, 0x54u, heap, 4u);
        u8* const entryObj = rawObj != nullptr ? callPtr(kFnConstructFilterEntry, rawObj) : nullptr;
        writePtr(slot, entryObj);

        const u32 cap = readU32(addOffset(self, 0x5cu));
        u8* base = readPtr(addOffset(self, 0x60u));
        if (idx == 0u) {
            botw::GuestLocal<GuestSafeString> nameA{};
            botw::GuestLocal<GuestSafeString> nameB{};
            nameA->cstr = kStrFilterNameAAddr;
            nameA->vtbl = kSafeStringVtblAddr;
            nameB->cstr = kStrFilterNameAAddr;
            nameB->vtbl = kSafeStringVtblAddr;
            callVoid(kFnInitFilterEntry, readPtr(base), nameA.ptr(), nameB.ptr(),
                     readPtr(addOffset(self, 0x58u)), heap);
        } else if (idx == 1u) {
            if (cap > 1u) {
                base = addOffset(base, 4u);
            }
            botw::GuestLocal<GuestSafeString> nameA{};
            botw::GuestLocal<GuestSafeString> nameB{};
            nameA->cstr = kStrFilterNameBAddr;
            nameA->vtbl = kSafeStringVtblAddr;
            nameB->cstr = kStrFilterNameBAddr;
            nameB->vtbl = kSafeStringVtblAddr;
            callVoid(kFnInitFilterEntry, readPtr(base), nameA.ptr(), nameB.ptr(),
                     readPtr(addOffset(self, 0x58u)), heap);
        } else {
            const u32 subIdx = idx - 2u;
            if (idx < cap) {
                base = addOffset(base, idx << 2u);
            }
            u8* cfg = readPtr(addOffset(self, 0x6cu));
            const u32 cfgCount = readU32(addOffset(cfg, 0x240u));
            u8* itemA = readPtr(addOffset(cfg, 0x244u));
            if (subIdx < cfgCount) {
                itemA = addOffset(itemA, subIdx * 0x94u);
            }
            u8* itemB = readPtr(addOffset(cfg, 0x244u));
            if (subIdx < cfgCount) {
                itemB = addOffset(itemB, subIdx * 0x94u);
            }
            callVoid(kFnInitFilterEntry, readPtr(base), addOffset(itemA, 0x30u),
                     addOffset(itemB, 0x44u), readPtr(addOffset(self, 0x58u)), heap);

            cfg = readPtr(addOffset(self, 0x6cu));
            u8* itemC = readPtr(addOffset(cfg, 0x244u));
            if (subIdx < readU32(addOffset(cfg, 0x240u))) {
                itemC = addOffset(itemC, subIdx * 0x94u);
            }
            const s32 pairCount = readS32(addOffset(itemC, 0x8cu));
            for (s32 pairIdx = 0; pairIdx < pairCount; ++pairIdx) {
                u8* curSlot = readPtr(addOffset(self, 0x60u));
                if (idx < readU32(addOffset(self, 0x5cu))) {
                    curSlot = addOffset(curSlot, idx << 2u);
                }
                const u32 pairKey = callU32(kFnGetFilterPairKey, cfg, subIdx, pairIdx);
                const f32 pairWeight = callF32(kFnGetFilterPairWeight,
                                               readPtr(addOffset(self, 0x6cu)), subIdx, pairIdx);
                callVoid(kFnAddFilterPair, readPtr(curSlot), pairKey, pairWeight);
                cfg = readPtr(addOffset(self, 0x6cu));
            }
        }
    }

    u8* cfgB = readPtr(addOffset(self, 0x70u));
    if (cfgB != nullptr) {
        const s32 nodeCount = readS32(addOffset(cfgB, 0x2ccu));
        for (u32 idx = 0u; static_cast<s32>(idx) < nodeCount; ++idx) {
            u8* item = readPtr(addOffset(cfgB, 0x2d0u));
            if (idx < readU32(addOffset(cfgB, 0x2ccu))) {
                item = addOffset(item, idx * 0x50u);
            }
            u8* const node =
                callPtr(kFnFindSub58Node, readPtr(addOffset(self, 0x58u)), addOffset(item, 0x28u));
            if (node != nullptr) {
                u8* curCfg = readPtr(addOffset(self, 0x70u));
                u8* itemA = readPtr(addOffset(curCfg, 0x2d0u));
                if (idx < readU32(addOffset(curCfg, 0x2ccu))) {
                    itemA = addOffset(itemA, idx * 0x50u);
                }
                callVoid(kFnSetNodeParamA, node, readF32(addOffset(itemA, 0x3cu)));

                curCfg = readPtr(addOffset(self, 0x70u));
                u8* itemB = readPtr(addOffset(curCfg, 0x2d0u));
                if (idx < readU32(addOffset(curCfg, 0x2ccu))) {
                    itemB = addOffset(itemB, idx * 0x50u);
                }
                callVoid(kFnSetNodeParamB, node, readF32(addOffset(itemB, 0x4cu)));
            }
            cfgB = readPtr(addOffset(self, 0x70u));
        }
    }
    return true;
#else
    (void)self;
    (void)heap;
    return false;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x034bbe98, &ksys::constructContactBody_034bbe98);
BOTW_EXPORT(0x034bed40, &ksys::initRagdollOrClothBody_034bed40);
