#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_03787b1c {

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kAllocSecondaryPoolAddr = 0x030a5fa0u;
constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kCriticalSectionCtorAddr = 0x030bb49cu;
constexpr u32 kMutexObjCtorAddr = 0x030bb6a4u;
constexpr u32 kRandomGetU32Addr = 0x030c499cu;
constexpr u32 kGetActiveContextAddr = 0x03191b70u;
constexpr u32 kQueryWorldSampleAddr = 0x03294778u;
constexpr u32 kLookupQueryHandleAddr = 0x032965b8u;
constexpr u32 kQueryWaterHeightAddr = 0x033f9ba8u;
constexpr u32 kRayCastSetMaskBitAddr = 0x034c9b4cu;
constexpr u32 kRayCastSetStartAddr = 0x034c9dbcu;
constexpr u32 kRayCastSetEndAddr = 0x034c9dd8u;
constexpr u32 kRayCastGetHitPosAddr = 0x034c9f68u;
constexpr u32 kRayCastInitAddr = 0x034cc1f8u;
constexpr u32 kRayCastCleanupAddr = 0x034cc278u;
constexpr u32 kRayCastCastAddr = 0x034cc2ccu;
constexpr u32 kAllocPrimaryPoolAddr = 0x03625220u;
constexpr u32 kQueryTerrainHeightAddr = 0x036965bcu;
constexpr u32 kLookupTerrainEntryAddr = 0x0369eab4u;
constexpr u32 kPreInitSystemAddr = 0x03782290u;
constexpr u32 kLoadAndBindResourceAddr = 0x0378298cu;
constexpr u32 kFinalizeSystemInitAddr = 0x03782a74u;
constexpr u32 kFormatWarning128Addr = 0x03788250u;
constexpr u32 kSubArrayElemCtorAddr = 0x037888c8u;
constexpr u32 kInitSubMgrAddr = 0x0387f4d0u;
constexpr u32 kInitChildSystemAddr = 0x03881154u;
constexpr u32 kSetEntryModeAAddr = 0x039a87c8u;
constexpr u32 kSetEntryModeBAddr = 0x039a8878u;
constexpr u32 kRegisterPoolBufferAddr = 0x03b67478u;
constexpr u32 kPreInitGlobalMgrAddr = 0x03b8741cu;
constexpr u32 kInitGlobalMgrAddr = 0x03b875a4u;
constexpr u32 kReleaseSlotHandleAddr = 0x03b95524u;
constexpr u32 kInitNameIdListAddr = 0x03b95d74u;
constexpr u32 kSetGlobalMgrLimitAddr = 0x03b9b334u;
constexpr u32 kNotifySlotCleanupAAddr = 0x03b9f470u;
constexpr u32 kNotifySlotCleanupBAddr = 0x03ba12a8u;
constexpr u32 kVec3CrossAddr = 0x03c6fc8cu;
constexpr u32 kVec3DistanceAddr = 0x03c6fd44u;
constexpr u32 kConstructArrayAddr = 0x0420cbd8u;
constexpr u32 kApproxTanScalarAddr = 0x04210340u;
constexpr u32 kApproxSinScalarAddr = 0x04210514u;
constexpr u32 kApproxCosScalarAddr = 0x04210d48u;
constexpr u32 kZeroMemoryAddr = 0x04211384u;

constexpr u32 kCallbackStubAddr = 0x03b56730u;
constexpr u32 kCallback6e7cAddr = 0x0387c5c0u;
constexpr u32 kCallback1754Addr = 0x0387b374u;
constexpr u32 kCallback1750Addr = 0x0387b8d0u;
constexpr u32 kPoolInitCallbackAddr = 0x0387c688u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kColorRgbBitsAddr = 0x1027b338u;
constexpr u32 kColorAlphaBitsAddr = 0x1027b334u;
constexpr u32 kSubMgrVtbl0cAddr = 0x10318c5cu;
constexpr u32 kSubMgrVtbl34Addr = 0x10318c6cu;
constexpr u32 kGlobalMgrAuxVtblAddr = 0x10318cb4u;
constexpr u32 kSlotCleanupFmtAddr = 0x10318ce0u;
constexpr u32 kFloatOneAddr = 0x10318ed8u;
constexpr u32 kFloatZeroAddr = 0x10318edcu;
constexpr u32 kFloatProbeDefaultAddr = 0x10318f3cu;
constexpr u32 kFloatRayEndYOffAddr = 0x10318f40u;
constexpr u32 kFloatHalfAddr = 0x10318f44u;
constexpr u32 kFloatThreeAddr = 0x10318f48u;
constexpr u32 kFloatThresholdAddr = 0x10318fe8u;
constexpr u32 kFloatAngleStepAddr = 0x10318ffcu;
constexpr u32 kFloatAngleMaxAddr = 0x10319000u;
constexpr u32 kFloatProbeThresholdAddr = 0x10319004u;
constexpr u32 kFloatSampleStep0Addr = 0x1031900cu;
constexpr u32 kFloatMode0CapAddr = 0x1031901cu;
constexpr u32 kSystemNameStrAddr = 0x10319028u;
constexpr u32 kFloatSampleStep1Addr = 0x10319188u;
constexpr u32 kFloatSampleScale2Addr = 0x1031918cu;
constexpr u32 kFloatSampleOff2Addr = 0x10319190u;
constexpr u32 kFloatSampleOff3Addr = 0x10319194u;
constexpr u32 kFloatMode2CapAddr = 0x10319198u;
constexpr u32 kFloatBlendAddr = 0x1031919cu;
constexpr u32 kFloatDepthDenomAddr = 0x103191a0u;
constexpr u32 kFloatHitSumTargetAddr = 0x1031914cu;
constexpr u32 kFloatSubYOffAddr = 0x10319094u;
constexpr u32 kFloatInit13540Addr = 0x103190ccu;
constexpr u32 kFloatInit1ff14Addr = 0x103190d0u;
constexpr u32 kPoolNamePrimaryAddr = 0x103190dcu;
constexpr u32 kPoolNameSecondaryAddr = 0x10319128u;
constexpr u32 kBindResNameAddr = 0x1031913cu;
constexpr u32 kWarnNanFmtAddr = 0x103191a4u;
constexpr u32 kFloatProbeInitAddr = 0x103191c8u;
constexpr u32 kFloatProbeScaleAddr = 0x103191ccu;
constexpr u32 kFloatProbeDecayAddr = 0x103191d0u;
constexpr u32 kFloatProbeRandScaleAddr = 0x103191d4u;
constexpr u32 kFloatRayStartYOffAddr = 0x103191d8u;
constexpr u32 kProbeQueryKeyAddr = 0x103191dcu;
constexpr u32 kFloatFovBaseAddr = 0x103191ecu;
constexpr u32 kFloatDegToRadAddr = 0x103191f0u;
constexpr u32 kFloatWeightBlendAddr = 0x103191f4u;
constexpr u32 kFloatHeightMarginAddr = 0x103191f8u;
constexpr u32 kFloatWeightTargetAddr = 0x103191fcu;
constexpr u32 kFloatDistTriggerAddr = 0x10319200u;
constexpr u32 kFloatDistSlopeAddr = 0x10319204u;

constexpr u32 kSubArrayBaseVtblAddr = 0x1032b5f8u;
constexpr u32 kSubCsBaseVtblAddr = 0x1032b620u;
constexpr u32 kSubArrayVtbl1Addr = 0x1032b640u;
constexpr u32 kSubArrayVtbl2Addr = 0x1032b668u;
constexpr u32 kSubArrayVtbl3Addr = 0x1032b690u;
constexpr u32 kSubArrayVtbl0Addr = 0x1032b6b8u;
constexpr u32 kSubCsVtbl1Addr = 0x1032b6e0u;
constexpr u32 kSubCsVtbl2Addr = 0x1032b700u;
constexpr u32 kSubCsVtbl3Addr = 0x1032b720u;
constexpr u32 kSubMgrFinalVtblAddr = 0x1032b740u;

constexpr u32 kGlobalRandomPtrAddr = 0x1046c948u;
constexpr u32 kActiveCtxHolderAddr = 0x1046cf88u;
constexpr u32 kQueryMgrPtrAddr = 0x1046d688u;
constexpr u32 kSceneMgrPtrAddr = 0x1046f428u;
constexpr u32 kFovValueAddr = 0x1047c204u;
constexpr u32 kTerrainHolderPtrAddr = 0x1047c318u;
constexpr u32 kSystemHolderPtrAddr = 0x1047e3f0u;
constexpr u32 kGlobalMgrPtrAddr = 0x1047f018u;

constexpr u32 kInitTableOffsetsAddr = 0x10319090u;

struct CallbackTableSlot {
    u32 flag_offset;
    u32 dest_offset;
    std::array<u32, 11> words;
};

struct NameIdEntry {
    botw::be<u32> name_addr;
    botw::be<u32> id;
};
BOTW_CHECK_SIZE(NameIdEntry, 0x08);
BOTW_CHECK_OFFSET(NameIdEntry, id, 0x04);

struct NameIdList {
    botw::be<u32> count;
    botw::be<u32> capacity;
    botw::gptr<u8> items;
};
BOTW_CHECK_SIZE(NameIdList, 0x0c);
BOTW_CHECK_OFFSET(NameIdList, items, 0x08);

constexpr std::array<CallbackTableSlot, 14> kCallbackSlots = {{
    {0x12adu,
     0x1444u,
     {0u, 0x03788fb4u, 0u, 0u, 0x03789100u, 0u, 0x0378905cu, 0u, 0u, 0u, 0x03789268u}},
    {0x12aeu, 0x1470u, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x03873cc8u}},
    {0x12afu,
     0x149cu,
     {0u, 0x03870c70u, 0u, 0u, 0x03870ec8u, 0u, 0x03870decu, 0x03873914u, 0u, 0u, 0x03873924u}},
    {0x12b0u,
     0x14c8u,
     {0u, 0x03870c70u, 0u, 0u, 0x03870ec8u, 0u, 0x03870decu, 0x0387391cu, 0u, 0u, 0x0387392cu}},
    {0x12b1u, 0x14f4u, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x03873db4u}},
    {0x12b4u, 0x1578u, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x03873e5cu}},
    {0x12a4u, 0x12b8u, {0u, 0u, 0u, 0u, 0u, 0x039f8b28u, 0u, 0u, 0u, 0x039f83fcu, 0u}},
    {0x12a5u, 0x12e4u, {0u, 0u, 0u, 0u, 0u, 0x039f95dcu, 0u, 0u, 0u, 0x039f8e74u, 0u}},
    {0x12a6u, 0x1310u, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x03875754u, 0u, 0x03873e64u, 0u}},
    {0x12a7u,
     0x133cu,
     {0u, 0x03877ed8u, 0u, 0x0387803cu, 0x03879854u, 0u, 0x03877f98u, 0u, 0u, 0u, 0x03878b40u}},
    {0x12a8u, 0x1368u, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x0387aabcu, 0u}},
    {0x12a9u,
     0x1394u,
     {0u, 0u, 0u, 0u, 0u, 0x0387b210u, 0u, 0x0387af1cu, 0x0387af70u, 0x0387afd4u, 0u}},
    {0x12aau,
     0x13c0u,
     {0u, 0x03876f88u, 0u, 0u, 0u, 0x03877d74u, 0u, 0x03876fa0u, 0x03876ff8u, 0x03877008u, 0u}},
    {0x12abu,
     0x13ecu,
     {0u, 0u, 0u, 0u, 0u, 0x03876f80u, 0u, 0x0387575cu, 0x0387586cu, 0x038758b4u, 0u}},
}};

struct ListPushDesc {
    u32 name_addr;
    u32 id;
};

constexpr std::array<ListPushDesc, 4> kListEntries = {{
    {0x103190d4u, 0u},
    {0x103190ecu, 1u},
    {0x103190fcu, 2u},
    {0x1031910cu, 0x3eu},
}};

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

inline void writePtr(u8* ptr, u8* value) { *reinterpret_cast<botw::gptr<u8>*>(ptr) = value; }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline u8* guestAddrToPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* readGuestPtr(u32 addr) {
    const u32 raw = readGuestU32(addr);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
}

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline bool isNullAfterOffset(const u8* base, u32 offset) {
    return static_cast<u32>(botw::host_to_guest(base) + offset) == 0u;
}

inline void writeSafeString(u8* buf, u32 textAddr) {
    writeU32(buf + 0x00u, textAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

inline void writeVec2f(u8* buf, f32 x, f32 y) {
    writeF32(buf + 0x00u, x);
    writeF32(buf + 0x04u, y);
}

inline void writeVec3f(u8* buf, f32 x, f32 y, f32 z) {
    writeF32(buf + 0x00u, x);
    writeF32(buf + 0x04u, y);
    writeF32(buf + 0x08u, z);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallAt(u8* obj, u32 vtblPtrOffset, u32 slotOffset, Args&&... args) {
    const u32 vtbl = readU32(obj + vtblPtrOffset);
    const u32 fnAddr = readGuestU32(vtbl + slotOffset);
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline f32 invSqrt(f32 value, f32 threeConst, f32 halfConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(value)));
    const f32 halfEst = est * halfConst;
    const f32 estSq = est * est;
    const f32 refine = -std::fmaf(estSq, value, -threeConst);
    return refine * halfEst;
}

inline u8 ppcFctiwzLowByte(f32 value) {
    if (std::isnan(value) || value <= -2147483648.0f) {
        return 0x00u;
    }
    if (value >= 2147483648.0f) {
        return 0xffu;
    }
    return static_cast<u8>(static_cast<u32>(static_cast<s32>(value)) & 0xffu);
}

inline void initSubArrayMember(u8* base, u32 offset, u32 allocSize, u32 finalVtbl) {
    u8* member = isNullAfterOffset(base, offset) ? callPtr(kOperatorNewAddr, allocSize)
                                                 : addGuestOffset(base, offset);
    if (member != nullptr) {
        writeU32(member + 0x4cu, kSubArrayBaseVtblAddr);
        callVoid(kConstructArrayAddr, member, 3u, 0x10u, kSubArrayElemCtorAddr);
        writeU32(member + 0x4cu, finalVtbl);
    }
}

inline void initSubCsMember(u8* base, u32 offset) {
    u8* member = isNullAfterOffset(base, offset) ? callPtr(kOperatorNewAddr, 0x74u)
                                                 : addGuestOffset(base, offset);
    if (member != nullptr) {
        writeU32(member + 0x70u, kSubCsBaseVtblAddr);
        u8* head = member;
        if (head == nullptr) {
            head = callPtr(kOperatorNewAddr, 0x10u);
        }
        if (head != nullptr) {
            writeU32(head + 0x04u, 0u);
            writeU32(head + 0x08u, 0u);
            writeU32(head + 0x00u, 0u);
            writeU32(head + 0x0cu, 0u);
        }
        if (isNullAfterOffset(member, 0x10u)) {
            callPtr(kOperatorNewAddr, 0x0cu);
        }
        if (isNullAfterOffset(member, 0x28u)) {
            callPtr(kOperatorNewAddr, 0x0cu);
        }
        callVoid(kCriticalSectionCtorAddr, addGuestOffset(member, 0x34u));
    }
}

inline void initColorQuadSlot(u8* base, u32 offset, u32 rgbBits, u32 alphaBits) {
    u8* slot = isNullAfterOffset(base, offset) ? callPtr(kOperatorNewAddr, 0x10u)
                                               : addGuestOffset(base, offset);
    if (slot != nullptr) {
        writeU32(slot + 0x04u, rgbBits);
        writeU32(slot + 0x08u, rgbBits);
        writeU32(slot + 0x00u, rgbBits);
        writeU32(slot + 0x0cu, alphaBits);
    }
}

inline void initSampleTableArray(u8* self, u8* primaryHeap, u8* sceneEntry, u32 countOffset,
                                 u32 ptrOffset, u32 zeroBits) {
    s32 count = readS32(sceneEntry + 0x98u);
    if (count > 0) {
        u8* const arrayMem =
            vcallAt<u8*>(primaryHeap, 0x0cu, 0x34u, static_cast<u32>(count) * 0x13cu, 4u);
        const u32 rgbBits = readGuestU32(kColorRgbBitsAddr);
        const u32 alphaBits = readGuestU32(kColorAlphaBitsAddr);
        if (arrayMem != nullptr) {
            u32 remaining = static_cast<u32>(count);
            u32 elemOff = 0u;
            do {
                u8* const elem = addGuestOffset(arrayMem, elemOff);
                if (elem != nullptr) {
                    for (u32 subOff = 0u; subOff <= 0xa0u; subOff += 0x10u) {
                        if (isNullAfterOffset(elem, subOff)) {
                            callPtr(kOperatorNewAddr, 0x10u);
                        }
                    }
                    writeU32(elem + 0xbcu, 0u);
                    writeU32(elem + 0xb0u, 0u);
                    writeU32(elem + 0xb4u, 0u);
                    writeU32(elem + 0xc0u, 0u);
                    writeU32(elem + 0xc4u, zeroBits);
                    writeU32(elem + 0xc8u, zeroBits);
                    writeU32(elem + 0xb8u, 0u);
                    for (u32 colorOff = 0xccu; colorOff <= 0x10cu; colorOff += 0x10u) {
                        initColorQuadSlot(elem, colorOff, rgbBits, alphaBits);
                    }
                    if (isNullAfterOffset(elem, 0x11cu)) {
                        callPtr(kOperatorNewAddr, 0x10u);
                    }
                    if (isNullAfterOffset(elem, 0x12cu)) {
                        callPtr(kOperatorNewAddr, 0x10u);
                    }
                }
                elemOff += 0x13cu;
                --remaining;
            } while (remaining != 0u);

            writePtr(self + ptrOffset, arrayMem);
            writeU32(self + countOffset, static_cast<u32>(count));
        }
        count = readS32(sceneEntry + 0x98u);
    }

    for (s32 idx = 0; idx < count; ++idx) {
        const u32 idxU = static_cast<u32>(idx);
        const u32 curCount = readU32(sceneEntry + 0x98u);
        u8* srcItem = readPtr(sceneEntry + 0x9cu);
        if (idxU < curCount) {
            srcItem = addGuestOffset(srcItem, idxU * 0x244u);
        }
        u8* dstItem = readPtr(self + ptrOffset);
        if (idxU < readU32(self + countOffset)) {
            dstItem = addGuestOffset(dstItem, idxU * 0x13cu);
        }
        writePtr(readPtr(srcItem + 0x20cu) + 0xf2cu, dstItem);
        count = readS32(sceneEntry + 0x98u);
    }
}

inline void appendNameIdEntry(u8* listObj, u32 nameAddr, u32 id) {
    const u32 idx = readU32(listObj + 0x00u);
    u8* const items = readPtr(listObj + 0x08u);
    writeU32(addGuestOffset(items, idx * 8u + 4u), id);
    const u32 oldIdx = readU32(listObj + 0x00u);
    u8* const curItems = readPtr(listObj + 0x08u);
    writeU32(listObj + 0x00u, oldIdx + 1u);
    writeU32(addGuestOffset(curItems, oldIdx * 8u), nameAddr);
}

} // namespace detail_03787b1c
#endif

void initSystemCallbacks_037822dc() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03787b1c;
    u8* const holder = readGuestPtr(kSystemHolderPtrAddr);
    u8* const subSys = readPtr(holder + 0x14u);

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeSafeString(nameStr.ptr()->data(), kSystemNameStrAddr);
    callVoid(kSafeStringAssignAddr, addGuestOffset(holder, 0x6e58u), nameStr.ptr()->data());

    for (const auto& slot : kCallbackSlots) {
        writeU8(addGuestOffset(subSys, slot.flag_offset), 1u);
        u8* const dst = addGuestOffset(subSys, slot.dest_offset);
        for (u32 wordIdx = 0u; wordIdx < slot.words.size(); ++wordIdx) {
            writeU32(addGuestOffset(dst, wordIdx * 4u), slot.words[wordIdx]);
        }
        writeU32(dst, kCallbackStubAddr);
    }
#endif
}

void initSystem_03782ce4(u8* self, u8* primaryHeap, u8* secondaryHeap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03787b1c;
    writeU8(self + 0x6fa0u, 0u);
    writeU8(self + 0x13a74u, 0u);

    u8* const holder = readGuestPtr(kSystemHolderPtrAddr);
    writeU32(holder + 0x6e48u, readU32(holder + 0x6e48u) | 0x00100000u);

    callVoid(kPreInitSystemAddr, self, primaryHeap, secondaryHeap);

    const u32 zeroBits = readGuestU32(kFloatZeroAddr);
    writeU32(self + 0x1febcu, zeroBits);
    for (u32 idx = 0u; idx < 15u; ++idx) {
        writeU32(self + 0x1fec0u + idx * 4u, readGuestU32(kInitTableOffsetsAddr + idx * 4u));
    }

    writeU8(self + 0x6c84u, 0u);
    writeU8(self + 0x6c85u, 0u);
    writeU32(self + 0x1353cu, 0u);

    u8* const subState = addGuestOffset(self, 0x13508u);
    vcallAt<void>(primaryHeap, 0x0cu, 0x74u);
    vcallAt<void>(primaryHeap, 0x0cu, 0x7cu);
    if (secondaryHeap != nullptr) {
        vcallAt<void>(secondaryHeap, 0x0cu, 0x74u);
        vcallAt<void>(secondaryHeap, 0x0cu, 0x7cu);
    }

    callVoid(kInitChildSystemAddr, addGuestOffset(subState, 0x570u), primaryHeap, secondaryHeap);

    u8* const subMgr = callPtr(kOperatorNewHeapAddr, 0x360u, primaryHeap, 4u);
    if (subMgr != nullptr) {
        callVoid(kZeroMemoryAddr, subMgr, 0x360u);
        writeU32(subMgr + 0x34u, kSubMgrVtbl34Addr);
        writeU32(subMgr + 0x0cu, kSubMgrVtbl0cAddr);

        initSubArrayMember(subMgr, 0x38u, 0x54u, kSubArrayVtbl0Addr);
        initSubArrayMember(subMgr, 0x8cu, 0x54u, kSubArrayVtbl1Addr);
        initSubArrayMember(subMgr, 0xe0u, 0x58u, kSubArrayVtbl2Addr);
        initSubArrayMember(subMgr, 0x138u, 0x58u, kSubArrayVtbl3Addr);

        initSubCsMember(subMgr, 0x190u);
        writeU32(subMgr + 0x200u, kSubCsVtbl1Addr);
        initSubCsMember(subMgr, 0x204u);
        writeU32(subMgr + 0x274u, kSubCsVtbl2Addr);
        initSubCsMember(subMgr, 0x278u);
        writeU32(subMgr + 0x2e8u, kSubCsVtbl3Addr);
        initSubCsMember(subMgr, 0x2ecu);
        writeU32(subMgr + 0x35cu, kSubMgrFinalVtblAddr);
    }

    writePtr(subState + 0x58u, subMgr);
    callVoid(kInitSubMgrAddr, subMgr);

    writeU32(readGuestPtr(kSystemHolderPtrAddr) + 0x6e7cu, kCallback6e7cAddr);
    u8* const subSys = readPtr(readGuestPtr(kSystemHolderPtrAddr) + 0x14u);
    writeU32(subSys + 0x1754u, kCallback1754Addr);
    writeU32(subSys + 0x1750u, kCallback1750Addr);

    initSystemCallbacks_037822dc();

    callVoid(kRegisterPoolBufferAddr, subSys, 0u, 0x100u, kPoolInitCallbackAddr);
    callVoid(kRegisterPoolBufferAddr, subSys, 1u, 0x00800000u, kPoolInitCallbackAddr);
    callVoid(kRegisterPoolBufferAddr, subSys, 2u, 0x04000000u, kPoolInitCallbackAddr);

    writeU8(self + 0x6fa8u, 0u);
    writeU32(self + 0x6f78u, zeroBits);
    writeU32(self + 0x6f7cu, zeroBits);
    writeU32(self + 0x6f80u, zeroBits);
    writeU32(self + 0x6f84u, zeroBits);
    writeU32(self + 0x6f88u, zeroBits);
    writeU32(self + 0x6f8cu, zeroBits);
    writeU32(self + 0x6f90u, zeroBits);

    writeU32(subState + 0x00u, zeroBits);
    writeU32(subState + 0x04u, zeroBits);
    writeU32(subState + 0x30u, 0u);
    writeU32(subState + 0x38u, readGuestU32(kFloatInit13540Addr));
    writeU32(self + 0x1ff08u, 0u);
    writeU32(self + 0x1ff10u, zeroBits);
    writeU32(self + 0x1ff14u, readGuestU32(kFloatInit1ff14Addr));

    const u32 thresholdBits = readGuestU32(kFloatThresholdAddr);
    writeU32(subState + 0x504u, 0u);
    writeU32(subState + 0x554u, thresholdBits);
    writeU32(subState + 0x558u, thresholdBits);
    writeU32(subState + 0x55cu, thresholdBits);
    writeU32(subState + 0x560u, thresholdBits);
    writeU32(subState + 0x568u, thresholdBits);
    writeU32(subState + 0x564u, 0u);
    writeU32(subState + 0x48u, zeroBits);
    writeU32(subState + 0x4cu, zeroBits);
    writeU32(subState + 0x50u, zeroBits);
    writeU32(subState + 0x54u, 0u);

    callVoid(kPreInitGlobalMgrAddr, primaryHeap);
    u8* const globalAux = callPtr(kOperatorNewHeapAddr, 0x40u, primaryHeap, 4u);
    if (globalAux != nullptr) {
        callVoid(kZeroMemoryAddr, globalAux, 0x40u);
        writeU32(globalAux + 0x00u, kGlobalMgrAuxVtblAddr);
        callVoid(kMutexObjCtorAddr, addGuestOffset(globalAux, 0x04u));
    }

    callVoid(kInitGlobalMgrAddr, readGuestPtr(kGlobalMgrPtrAddr), subSys, primaryHeap,
             secondaryHeap, 0x180u, globalAux);
    writeU32(readGuestPtr(kGlobalMgrPtrAddr) + 0x18u, 0x40u);
    callVoid(kSetGlobalMgrLimitAddr, readGuestPtr(kGlobalMgrPtrAddr), 300u);
    writePtr(readGuestPtr(kGlobalMgrPtrAddr) + 0x6d8u, addGuestOffset(self, 0x04u));

    if (u8* const subObjA = readPtr(readGuestPtr(kGlobalMgrPtrAddr) + 0x44u); subObjA != nullptr) {
        writePtr(subObjA + 0x4c88u, addGuestOffset(self, 0x08u));
    }
    writeU8(readGuestPtr(kGlobalMgrPtrAddr) + 0x1e30u, 0u);
    if (u8* const subObjB = readPtr(readGuestPtr(kGlobalMgrPtrAddr) + 0x44u); subObjB != nullptr) {
        writeU32(subObjB + 0x4d38u, 1u);
    }
    if (u8* const subObjC = readPtr(readGuestPtr(kGlobalMgrPtrAddr) + 0x44u); subObjC != nullptr) {
        writeU32(subObjC + 0x4ce4u, 0u);
    }

    u8* poolHandle = nullptr;
    if (secondaryHeap != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> secondaryPoolName{};
        writeSafeString(secondaryPoolName.ptr()->data(), kPoolNameSecondaryAddr);
        poolHandle = callPtr(kAllocSecondaryPoolAddr, 0x000f0000u, secondaryPoolName.ptr()->data(),
                             secondaryHeap, 4u, 1u, 1u);
    }
    botw::GuestLocal<std::array<u8, 8>> primaryPoolName{};
    writeSafeString(primaryPoolName.ptr()->data(), kPoolNamePrimaryAddr);
    poolHandle = callPtr(kAllocPrimaryPoolAddr, 0x00050000u, primaryPoolName.ptr()->data(),
                         primaryHeap, poolHandle, 4u, 1u, 1u);
    writePtr(self + 0x6f08u, poolHandle);
    writePtr(readGuestPtr(kGlobalMgrPtrAddr) + 0x54u, poolHandle);

    u8* const listMem = callPtr(kOperatorNewHeapAddr, 0x0cu, primaryHeap, 4u);
    u8* const listObj =
        listMem != nullptr ? callPtr(kInitNameIdListAddr, listMem, 4u, primaryHeap) : nullptr;
    for (const auto& entry : kListEntries) {
        appendNameIdEntry(listObj, entry.name_addr, entry.id);
    }
    writePtr(readGuestPtr(kGlobalMgrPtrAddr) + 0x6dcu, listObj);

    botw::GuestLocal<std::array<u8, 8>> bindName{};
    writeSafeString(bindName.ptr()->data(), kBindResNameAddr);
    callVoid(kLoadAndBindResourceAddr, self, bindName.ptr()->data());

    u8* const sceneMgrA = readGuestPtr(kSceneMgrPtrAddr);
    u8* const sceneEntryA =
        readU32(sceneMgrA + 0xbcu) != 0u ? readPtr(readPtr(sceneMgrA + 0xc4u)) : nullptr;
    initSampleTableArray(self, primaryHeap, sceneEntryA, 0x6ec8u, 0x6eccu, zeroBits);

    u8* const sceneMgrB = readGuestPtr(kSceneMgrPtrAddr);
    u8* const sceneEntryB = readU32(sceneMgrB + 0xbcu) > 1u
                                ? readPtr(addGuestOffset(readPtr(sceneMgrB + 0xc4u), 4u))
                                : nullptr;
    initSampleTableArray(self, primaryHeap, sceneEntryB, 0x6ed0u, 0x6ed4u, zeroBits);

    writeU32(self + 0x71b8u, 0u);
    writeU32(self + 0x71bcu, 0u);
    writeU32(self + 0x1fefcu, zeroBits);
    writeU32(self + 0x1ff00u, zeroBits);
    writeU32(self + 0x1ff04u, zeroBits);
    writeU32(self + 0xc1cu, 0u);
    for (u32 idx = 0u; idx < 256u; ++idx) {
        writeU32(self + 0x1cu + idx * 0x0cu, 0u);
    }

    callVoid(kFinalizeSystemInitAddr, self, primaryHeap, secondaryHeap);

    u8* const sceneMgrC = readGuestPtr(kSceneMgrPtrAddr);
    u8* const firstEntry =
        readU32(sceneMgrC + 0xbcu) != 0u ? readPtr(readPtr(sceneMgrC + 0xc4u)) : nullptr;
    callVoid(kSetEntryModeAAddr, firstEntry, 0xffffffffu);
    callVoid(kSetEntryModeBAddr, firstEntry, 0u, 0xffffffffu);

    vcallAt<void>(primaryHeap, 0x0cu, 0x7cu);
    if (secondaryHeap != nullptr) {
        vcallAt<void>(secondaryHeap, 0x0cu, 0x7cu);
    }

    writeU32(subState + 0x3cu, 0u);
    writeU8(subState + 0x10u, 1u);
    writeU32(subState + 0x34u, readU32(subState + 0x34u) | 2u);
    writeU32(self + 0x1ffd4u, 4u);
    writeU32(self + 0x1ffd8u, 5u);
    writeU32(self + 0x1ffdcu, 3u);
    writeU32(self + 0x1ffe0u, 0u);
    writeU32(self + 0x1ffe4u, 1u);
    writeU32(self + 0x1ffe8u, 0u);
    writeU32(subState + 0xf8u, 0u);
    writeU32(subState + 0xfcu, 0u);
    writeU32(subState + 0x100u, 0u);
#else
    (void)self;
    (void)primaryHeap;
    (void)secondaryHeap;
#endif
}

void updateCleanupAndSamples_0378442c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03787b1c;
    u8* const slotBase = addGuestOffset(self, 0x71ccu);
    for (s32 idx = 0; idx < 32; ++idx) {
        const u32 idxU = static_cast<u32>(idx);
        u8* const slot = idxU < 32u ? addGuestOffset(slotBase, idxU * 0x1cu) : slotBase;
        if (readU32(slot + 0x00u) == 0u && readU8(slot + 0x18u) != 0u) {
            writeU8(slot + 0x18u, 0u);
            u8* const handle = readPtr(slot + 0x10u);
            if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x14u)) {
                u8* const target = readPtr(handle + 0x10u);
                const u32 nameArg = readU32(readPtr(handle + 0x14u));
                u8* const fmtPtr = guestAddrToPtr(kSlotCleanupFmtAddr);
                callVoid(kNotifySlotCleanupAAddr, target, fmtPtr, nameArg);
                u8* const curHandle = readPtr(slot + 0x10u);
                const u32 curNameArg = readU32(readPtr(curHandle + 0x14u));
                callVoid(kNotifySlotCleanupBAddr, target, curHandle, fmtPtr, curNameArg);
                callVoid(kReleaseSlotHandleAddr, readPtr(slot + 0x10u));
            }
        }
    }

    u8* const queryMgr = readGuestPtr(kQueryMgrPtrAddr);
    if (queryMgr == nullptr) {
        return;
    }
    u8* const activeCtx = callPtr(kGetActiveContextAddr, readGuestPtr(kActiveCtxHolderAddr));
    if (activeCtx == nullptr) {
        return;
    }

    const f32 baseX = readF32(activeCtx + 0x34u);
    const f32 baseY = readF32(activeCtx + 0x38u);
    const f32 baseZ = readF32(activeCtx + 0x3cu);

    const f32 rawDirX = readF32(activeCtx + 0x40u) - baseX;
    const f32 rawDirY = readF32(activeCtx + 0x44u) - baseY;
    const f32 rawDirZ = readF32(activeCtx + 0x48u) - baseZ;

    const f32 zeroConst = readGuestF32(kFloatZeroAddr);
    const f32 halfConst = readGuestF32(kFloatHalfAddr);
    const f32 threeConst = readGuestF32(kFloatThreeAddr);

    f32 dirX = rawDirX;
    f32 dirY = rawDirY;
    f32 dirZ = rawDirZ;
    const f32 lenSq = std::fmaf(rawDirZ, rawDirZ, std::fmaf(rawDirX, rawDirX, rawDirY * rawDirY));
    if (lenSq > zeroConst) {
        const f32 inv = invSqrt(lenSq, threeConst, halfConst);
        dirX *= inv;
        dirY *= inv;
        dirZ *= inv;
    }

    botw::GuestLocal<std::array<u8, 12>> dirBuf{};
    botw::GuestLocal<std::array<u8, 12>> crossBuf{};
    writeVec3f(dirBuf.ptr()->data(), dirX, dirY, dirZ);
    callVoid(kVec3CrossAddr, dirBuf.ptr()->data(), addGuestOffset(activeCtx, 0x4cu),
             crossBuf.ptr()->data());

    const u32 queryFlag = readU32(self + 0x1354cu);
    botw::GuestLocal<std::array<u8, 12>> samplePos{};
    botw::GuestLocal<botw::be<f32>> sampleHit0(0.0f);
    botw::GuestLocal<botw::be<f32>> sampleHit1(0.0f);
    botw::GuestLocal<botw::be<f32>> sampleHit2(0.0f);
    botw::GuestLocal<botw::be<f32>> sampleHit3(0.0f);

    const f32 step0 = readGuestF32(kFloatSampleStep0Addr);
    writeVec3f(samplePos.ptr()->data(), baseX + dirX * step0, baseY + dirY * step0,
               baseZ + dirZ * step0);
    f32 hitSum =
        zeroConst +
        static_cast<f32>(static_cast<f64>(callU32(kQueryWorldSampleAddr, queryMgr, sampleHit0.ptr(),
                                                  1u, queryFlag, samplePos.ptr()->data())));

    const f32 step1 = readGuestF32(kFloatSampleStep1Addr);
    writeVec3f(samplePos.ptr()->data(), baseX + dirX * step1, baseY + dirY * step1,
               baseZ + dirZ * step1);
    hitSum +=
        static_cast<f32>(static_cast<f64>(callU32(kQueryWorldSampleAddr, queryMgr, sampleHit1.ptr(),
                                                  1u, queryFlag, samplePos.ptr()->data())));

    const f32 scale2 = readGuestF32(kFloatSampleScale2Addr);
    const f32 off2 = readGuestF32(kFloatSampleOff2Addr);
    const f32 scaledX = dirX * scale2;
    const f32 scaledY = dirY * scale2;
    const f32 scaledZ = dirZ * scale2;
    const f32 midX = baseX + scaledX;
    const f32 midY = baseY + scaledY;
    const f32 midZ = baseZ + scaledZ;

    writeVec3f(samplePos.ptr()->data(), midX + dirX * off2, midY + dirY * off2, midZ + dirZ * off2);
    hitSum +=
        static_cast<f32>(static_cast<f64>(callU32(kQueryWorldSampleAddr, queryMgr, sampleHit2.ptr(),
                                                  1u, queryFlag, samplePos.ptr()->data())));

    const f32 off3 = readGuestF32(kFloatSampleOff3Addr);
    writeVec3f(samplePos.ptr()->data(), midX + dirX * off3, midY + dirY * off3, midZ + dirZ * off3);
    hitSum +=
        static_cast<f32>(static_cast<f64>(callU32(kQueryWorldSampleAddr, queryMgr, sampleHit3.ptr(),
                                                  1u, queryFlag, samplePos.ptr()->data())));

    u8* const outValuePtr = addGuestOffset(self, 0x13508u);
    if (hitSum == readGuestF32(kFloatHitSumTargetAddr)) {
        f32 totalDist = ((static_cast<f32>(*sampleHit0) + static_cast<f32>(*sampleHit1)) +
                         static_cast<f32>(*sampleHit2)) +
                        static_cast<f32>(*sampleHit3);
        if (std::isnan(totalDist)) {
            botw::GuestLocal<std::array<u8, 144>> warnBuf{};
            callVoid(kFormatWarning128Addr, warnBuf.ptr()->data(), guestAddrToPtr(kWarnNanFmtAddr));
        } else {
            const s32 mode = readS32(self + 0x754cu);
            if (mode == 2) {
                const f32 cap = readGuestF32(kFloatMode2CapAddr);
                if (totalDist > cap) {
                    totalDist = cap;
                }
            } else if (mode == 1) {
                if (totalDist > halfConst) {
                    totalDist = halfConst;
                }
            } else if (mode == 0) {
                const f32 cap = readGuestF32(kFloatMode0CapAddr);
                if (totalDist > cap) {
                    totalDist = cap;
                }
            }
            const f32 cur = readF32(outValuePtr);
            const f32 blend = readGuestF32(kFloatBlendAddr);
            writeF32(outValuePtr, std::fmaf(totalDist - cur, blend, cur));
        }
    }

    const f32 oneConst = readGuestF32(kFloatOneAddr);
    u8* const terrainHolder = readGuestPtr(kTerrainHolderPtrAddr);
    bool hasHeightDiff = false;
    f32 heightDiff = 0.0f;
    if (terrainHolder != nullptr) {
        u8* const terrainCtx = readPtr(terrainHolder + 0xfcu);
        if (terrainCtx != nullptr) {
            hasHeightDiff = true;
            botw::GuestLocal<botw::be<f32>> probeY(readGuestF32(kFloatProbeDefaultAddr));
            const u8 sceneMode = readU8(readGuestPtr(kSceneMgrPtrAddr) + 0xc1au);
            if (sceneMode == 0u || sceneMode == 1u) {
                botw::GuestLocal<std::array<u8, 8>> xzBuf{};
                writeVec2f(xzBuf.ptr()->data(), baseX, baseZ);
                callVoid(kQueryTerrainHeightAddr, probeY.ptr(), xzBuf.ptr()->data(), terrainCtx,
                         0xffffffffu, 0u);
            }
            heightDiff = baseY - static_cast<f32>(*probeY);
        }
    }

    const f32 heightThreshold = readGuestF32(kFloatThresholdAddr);
    f32 finalVal = readF32(outValuePtr);
    if (hasHeightDiff && heightDiff > heightThreshold) {
        const f32 denom = readGuestF32(kFloatDepthDenomAddr);
        const f32 factor = oneConst - (heightDiff - heightThreshold) / denom;
        finalVal *= factor;
        writeF32(outValuePtr, finalVal);
    }

    if (finalVal < zeroConst) {
        writeF32(outValuePtr, zeroConst);
    } else if (finalVal > oneConst) {
        writeF32(outValuePtr, oneConst);
    }
#else
    (void)self;
#endif
}

void updateProbeState_03784bc8(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03787b1c;
    u8* const queryMgr = readGuestPtr(kQueryMgrPtrAddr);
    if (queryMgr == nullptr) {
        return;
    }
    u8* const activeCtx = callPtr(kGetActiveContextAddr, readGuestPtr(kActiveCtxHolderAddr));
    if (activeCtx == nullptr) {
        return;
    }
    u8* const state = addGuestOffset(self, 0x13518u);
    if (readU8(state + 0x00u) == 0u) {
        return;
    }
    if (readGuestPtr(kTerrainHolderPtrAddr) == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr{};
    writeSafeString(keyStr.ptr()->data(), kProbeQueryKeyAddr);
    const u32 queryHandle = callU32(kLookupQueryHandleAddr, queryMgr, keyStr.ptr()->data());

    const f32 baseX = readF32(activeCtx + 0x34u);
    const f32 baseY = readF32(activeCtx + 0x38u);
    const f32 baseZ = readF32(activeCtx + 0x3cu);

    botw::GuestLocal<std::array<u8, 12>> basePos{};
    writeVec3f(basePos.ptr()->data(), baseX, baseY, baseZ);
    writeF32(state + 0x40u, readGuestF32(kFloatProbeInitAddr));

    botw::GuestLocal<botw::be<f32>> queryOut(0.0f);
    const u32 ok = callU32(kQueryWorldSampleAddr, queryMgr, queryOut.ptr(), 1u, queryHandle,
                           basePos.ptr()->data());
    const f32 zeroConst = readGuestF32(kFloatZeroAddr);
    if (ok == 0u) {
        writeF32(state + 0x3cu, zeroConst);
        writeU32(state + 0x44u, 0u);
        return;
    }

    const f32 scaledSample = static_cast<f32>(*queryOut) * readGuestF32(kFloatProbeScaleAddr);
    const f32 probeDist = static_cast<f32>(static_cast<f64>(ppcFctiwzLowByte(scaledSample)));
    writeF32(state + 0x40u, probeDist);

    if (!(probeDist < readGuestF32(kFloatProbeThresholdAddr))) {
        writeF32(state + 0x3cu, zeroConst);
        writeU32(state + 0x44u, 0u);
        return;
    }

    const f32 curTimer = readF32(state + 0x3cu);
    if (curTimer < zeroConst) {
        writeU32(state + 0x44u, 0u);
    } else {
        writeF32(state + 0x3cu, curTimer - readGuestF32(kFloatProbeDecayAddr));
    }

    u8* const terrainCtx = readPtr(readGuestPtr(kTerrainHolderPtrAddr) + 0xfcu);
    if (terrainCtx == nullptr || readPtr(terrainCtx + 0x04u) == nullptr) {
        return;
    }

    f32 angle = readF32(state + 0x38u) + readGuestF32(kFloatAngleStepAddr);
    if (angle > readGuestF32(kFloatAngleMaxAddr)) {
        angle = zeroConst;
    }
    writeF32(state + 0x38u, angle);

    const u32 rngVal = callU32(kRandomGetU32Addr, readGuestPtr(kGlobalRandomPtrAddr));
    const f32 rand01 =
        std::bit_cast<f32>((rngVal >> 9) | 0x3f800000u) - readGuestF32(kFloatOneAddr);
    const f32 radiusConst = readGuestF32(kFloatSampleScale2Addr);
    const f32 radius = std::fmaf(rand01, readGuestF32(kFloatProbeRandScaleAddr),
                                 readF32(state + 0x40u) + radiusConst);

    const f32 sinVal = static_cast<f32>(callF64(kApproxSinScalarAddr, static_cast<f64>(angle)));
    const f32 probeX = std::fmaf(radius, sinVal, baseX);
    const f32 cosVal = static_cast<f32>(callF64(kApproxCosScalarAddr, static_cast<f64>(angle)));
    const f32 probeZ = std::fmaf(radius, cosVal, baseZ);

    botw::GuestLocal<std::array<u8, 8>> probeXZ{};
    writeVec2f(probeXZ.ptr()->data(), probeX, probeZ);
    botw::GuestLocal<botw::be<u32>> outType(0u);
    botw::GuestLocal<botw::be<u32>> outSubType(0u);
    if (callU32(kLookupTerrainEntryAddr, outType.ptr(), outSubType.ptr(), probeXZ.ptr()->data(),
                terrainCtx) == 0u) {
        return;
    }

    const u32 hitType = static_cast<u32>(*outType);
    const u32 hitSubType = static_cast<u32>(*outSubType);
    const bool matched =
        (hitType == 8u && (hitSubType - 1u) < 3u) || hitType == 12u || hitType == 11u;
    if (!matched) {
        if (readF32(state + 0x3cu) < zeroConst && hitType == 8u) {
            writeU32(state + 0x44u, 5u);
        }
        return;
    }

    botw::GuestLocal<std::array<u8, 0xe0>> rayCtx{};
    botw::GuestLocal<botw::be<u32>> bitArg(15u);
    callVoid(kRayCastInitAddr, rayCtx.ptr()->data(), 0u, bitArg.ptr());
    *bitArg = 8u;
    callVoid(kRayCastSetMaskBitAddr, rayCtx.ptr()->data(), bitArg.ptr());
    *bitArg = 6u;
    callVoid(kRayCastSetMaskBitAddr, rayCtx.ptr()->data(), bitArg.ptr());
    *bitArg = 10u;
    callVoid(kRayCastSetMaskBitAddr, rayCtx.ptr()->data(), bitArg.ptr());
    *bitArg = 2u;
    callVoid(kRayCastSetMaskBitAddr, rayCtx.ptr()->data(), bitArg.ptr());

    botw::GuestLocal<std::array<u8, 12>> rayPoint{};
    writeVec3f(rayPoint.ptr()->data(), probeX + zeroConst,
               baseY + readGuestF32(kFloatRayStartYOffAddr), probeZ + zeroConst);
    callVoid(kRayCastSetStartAddr, rayCtx.ptr()->data(), rayPoint.ptr()->data());
    writeVec3f(rayPoint.ptr()->data(), probeX + zeroConst,
               baseY + readGuestF32(kFloatRayEndYOffAddr), probeZ + zeroConst);
    callVoid(kRayCastSetEndAddr, rayCtx.ptr()->data(), rayPoint.ptr()->data());

    const u32 rayHit = callU32(kRayCastCastAddr, rayCtx.ptr()->data(), 0u);
    if (rayHit != 0u && ((readU32(rayCtx.ptr()->data() + 0x58u) & 0x3fu) == hitType)) {
        u32 nextState = 0u;
        bool updateState = true;
        if (hitType == 8u) {
            if (hitSubType == 3u) {
                nextState = 2u;
            } else if (hitSubType == 2u) {
                nextState = 6u;
            } else if (hitSubType == 1u) {
                nextState = 4u;
            } else {
                updateState = false;
            }
        } else if (hitType == 12u) {
            nextState = 1u;
        } else if (hitType == 11u) {
            nextState = 3u;
        } else {
            updateState = false;
        }

        if (updateState) {
            writeU32(state + 0x44u, nextState);
            writeF32(state + 0x3cu, radiusConst);
        }
        if ((readU32(state + 0x24u) & 4u) != 0u) {
            botw::GuestLocal<std::array<u8, 12>> hitPosOut{};
            callVoid(kRayCastGetHitPosAddr, rayCtx.ptr()->data(), hitPosOut.ptr()->data());
        }
    }

    callVoid(kRayCastCleanupAddr, rayCtx.ptr()->data(), 2u);
#else
    (void)self;
#endif
}

void updateDirectionalWeights_037852e0(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03787b1c;
    u8* const state = addGuestOffset(self, 0x1353cu);
    const f32 initVal = readGuestF32(kFloatSampleStep1Addr);
    const u32 flags = readU32(state + 0x00u);
    writeF32(state + 0x520u, initVal);
    if ((flags & 0x00004000u) != 0u) {
        return;
    }

    u8* const terrainHolder = readGuestPtr(kTerrainHolderPtrAddr);
    if (terrainHolder == nullptr) {
        return;
    }
    u8* const terrainCtx = readPtr(terrainHolder + 0xfcu);
    if (terrainCtx == nullptr) {
        return;
    }
    u8* const activeCtx = callPtr(kGetActiveContextAddr, readGuestPtr(kActiveCtxHolderAddr));
    if (activeCtx == nullptr) {
        return;
    }

    const f32 baseX = readF32(activeCtx + 0x34u);
    const f32 baseY = readF32(activeCtx + 0x38u);
    const f32 baseZ = readF32(activeCtx + 0x3cu);

    const f32 zeroConst = readGuestF32(kFloatZeroAddr);
    const f32 halfConst = readGuestF32(kFloatHalfAddr);
    const f32 threeConst = readGuestF32(kFloatThreeAddr);

    f32 dirX = readF32(activeCtx + 0x40u) - baseX;
    const f32 dirY = zeroConst;
    f32 dirZ = readF32(activeCtx + 0x48u) - baseZ;
    const f32 lenSq = std::fmaf(dirX, dirX, dirZ * dirZ);
    if (lenSq > zeroConst) {
        const f32 inv = invSqrt(lenSq, threeConst, halfConst);
        dirX *= inv;
        dirZ *= inv;
    }

    botw::GuestLocal<std::array<u8, 12>> dirBuf{};
    botw::GuestLocal<std::array<u8, 12>> rightBuf{};
    writeVec3f(dirBuf.ptr()->data(), dirX, dirY, dirZ);
    callVoid(kVec3CrossAddr, dirBuf.ptr()->data(), addGuestOffset(activeCtx, 0x4cu),
             rightBuf.ptr()->data());
    const f32 rightX = readF32(rightBuf.ptr()->data() + 0x00u);
    const f32 rightY = readF32(rightBuf.ptr()->data() + 0x04u);
    const f32 rightZ = readF32(rightBuf.ptr()->data() + 0x08u);

    if ((readU32(state + 0x00u) & 0x00008000u) != 0u) {
        return;
    }

    u8* const slotIdxPtr = addGuestOffset(state, 0x530u);
    const u32 slotIdx = readU32(slotIdxPtr);
    u32 nextIdx = slotIdx + 1u;
    if (static_cast<s32>(nextIdx) >= 3) {
        nextIdx = 0u;
    }
    writeU32(slotIdxPtr, nextIdx);

    const f32 fovAngle =
        (readGuestF32(kFloatFovBaseAddr) - readGuestF32(kFovValueAddr)) * halfConst;
    const f32 angleRad = fovAngle * readGuestF32(kFloatDegToRadAddr);
    const f32 tanVal = static_cast<f32>(callF64(kApproxTanScalarAddr, static_cast<f64>(angleRad)));

    f32 rayX = 0.0f;
    f32 rayY = 0.0f;
    f32 rayZ = 0.0f;
    if (slotIdx == 0u) {
        rayX = dirX;
        rayY = dirY;
        rayZ = dirZ;
    } else if (slotIdx == 1u) {
        rayX = dirX * tanVal + rightX;
        rayY = dirY * tanVal + rightY;
        rayZ = dirZ * tanVal + rightZ;
        const f32 tLenSq = std::fmaf(rayZ, rayZ, std::fmaf(rayX, rayX, rayY * rayY));
        if (tLenSq > zeroConst) {
            const f32 inv = invSqrt(tLenSq, threeConst, halfConst);
            rayX *= inv;
            rayY *= inv;
            rayZ *= inv;
        }
    } else if (slotIdx == 2u) {
        rayX = dirX * tanVal - rightX;
        rayY = dirY * tanVal - rightY;
        rayZ = dirZ * tanVal - rightZ;
        const f32 tLenSq = std::fmaf(rayZ, rayZ, std::fmaf(rayX, rayX, rayY * rayY));
        if (tLenSq > zeroConst) {
            const f32 inv = invSqrt(tLenSq, threeConst, halfConst);
            rayX *= inv;
            rayY *= inv;
            rayZ *= inv;
        }
    }

    u8* const weights = addGuestOffset(state, 0x524u);
    const u32 safeSlot = slotIdx < 3u ? slotIdx : 0u;
    const f32 dist = readF32(addGuestOffset(weights, safeSlot * 4u));
    const f32 spanX = rayX * dist;
    const f32 spanY = rayY * dist - readGuestF32(kFloatSubYOffAddr);
    const f32 spanZ = rayZ * dist;

    const f32 farX = baseX + spanX;
    f32 farY = baseY + spanY;
    const f32 farZ = baseZ + spanZ;
    const f32 midX = baseX + spanX * halfConst;
    f32 midY = baseY + spanY * halfConst;
    const f32 midZ = baseZ + spanZ * halfConst;

    botw::GuestLocal<botw::be<f32>> farWaterY(zeroConst);
    botw::GuestLocal<botw::be<f32>> midWaterY(zeroConst);
    botw::GuestLocal<std::array<u8, 12>> probePos{};
    writeVec3f(probePos.ptr()->data(), farX, farY, farZ);
    callVoid(kQueryWaterHeightAddr, readPtr(readGuestPtr(kSceneMgrPtrAddr) + 0x858u),
             farWaterY.ptr(), probePos.ptr()->data());
    writeVec3f(probePos.ptr()->data(), midX, midY, midZ);
    callVoid(kQueryWaterHeightAddr, readPtr(readGuestPtr(kSceneMgrPtrAddr) + 0x858u),
             midWaterY.ptr(), probePos.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> probeXZ{};
    botw::GuestLocal<botw::be<f32>> farTerrainY(0.0f);
    botw::GuestLocal<botw::be<f32>> midTerrainY(0.0f);
    writeVec2f(probeXZ.ptr()->data(), farX, farZ);
    callVoid(kQueryTerrainHeightAddr, farTerrainY.ptr(), probeXZ.ptr()->data(), terrainCtx,
             0xffffffffu, 0u);
    writeVec2f(probeXZ.ptr()->data(), midX, midZ);
    callVoid(kQueryTerrainHeightAddr, midTerrainY.ptr(), probeXZ.ptr()->data(), terrainCtx,
             0xffffffffu, 0u);

    if (farY < static_cast<f32>(*farTerrainY)) {
        farY = static_cast<f32>(*farTerrainY);
    }
    if (midY < static_cast<f32>(*midTerrainY)) {
        midY = static_cast<f32>(*midTerrainY);
    }

    const f32 heightMargin = readGuestF32(kFloatHeightMarginAddr);
    const f32 weightBlend = readGuestF32(kFloatWeightBlendAddr);
    const bool blocked = (static_cast<f32>(*farWaterY) > farY + heightMargin) ||
                         (static_cast<f32>(*midWaterY) > midY + heightMargin);
    u8* const weightSlot = addGuestOffset(weights, safeSlot * 4u);
    const f32 curWeight = readF32(weightSlot);
    const f32 targetWeight =
        blocked ? readGuestF32(kFloatSampleStep0Addr) : readGuestF32(kFloatWeightTargetAddr);
    writeF32(weightSlot, std::fmaf(targetWeight - curWeight, weightBlend, curWeight));

    const f32 minBias = readGuestF32(kFloatDepthDenomAddr);
    u8* const minDistPtr = addGuestOffset(state, 0x520u);
    f32 curMin = readF32(minDistPtr);
    for (u32 idx = 0u; idx < 3u; ++idx) {
        const f32 cand = readF32(addGuestOffset(weights, idx * 4u)) - minBias;
        if (curMin > cand) {
            curMin = cand;
            writeF32(minDistPtr, curMin);
        }
        if (curMin > initVal) {
            curMin = initVal;
            writeF32(minDistPtr, curMin);
        }
    }

    u8* const nodeObj = readPtr(self + 0x71b8u);
    if (nodeObj == nullptr) {
        return;
    }
    u8* const nodeRes = vcallAt<u8*>(nodeObj, 0x00u, 0x29cu);
    u8* const distPtr = addGuestOffset(state, 0x534u);
    const f32 nodeScale = readF32(distPtr);
    const f32 nodeX = readF32(nodeRes + 0x204u) + dirX * nodeScale;
    const f32 nodeY = readF32(nodeRes + 0x214u) + dirY * nodeScale;
    const f32 nodeZ = readF32(nodeRes + 0x224u) + dirZ * nodeScale;

    const f32 oneConst = readGuestF32(kFloatOneAddr);
    f32 checkY = nodeY + oneConst;
    botw::GuestLocal<botw::be<f32>> checkWaterY(zeroConst);
    writeVec3f(probePos.ptr()->data(), nodeX, checkY, nodeZ);
    callVoid(kQueryWaterHeightAddr, readPtr(readGuestPtr(kSceneMgrPtrAddr) + 0x858u),
             checkWaterY.ptr(), probePos.ptr()->data());
    botw::GuestLocal<botw::be<f32>> checkTerrainY(0.0f);
    writeVec2f(probeXZ.ptr()->data(), nodeX, nodeZ);
    callVoid(kQueryTerrainHeightAddr, checkTerrainY.ptr(), probeXZ.ptr()->data(), terrainCtx,
             0xffffffffu, 0u);

    const f32 terrainFloor = static_cast<f32>(*checkTerrainY) + halfConst;
    if (checkY < terrainFloor) {
        checkY = terrainFloor;
    }
    const f32 waterDelta = checkY - static_cast<f32>(*checkWaterY);
    const f32 targetNodeScale = waterDelta >= 0.0f ? readGuestF32(kFloatThresholdAddr) : oneConst;
    const f32 curNodeScale = readF32(distPtr);
    const f32 newNodeScale = std::fmaf(targetNodeScale - curNodeScale, weightBlend, curNodeScale);
    writeF32(distPtr, newNodeScale);

    if (newNodeScale < readGuestF32(kFloatDistTriggerAddr)) {
        botw::GuestLocal<std::array<u8, 12>> nodePos{};
        botw::GuestLocal<std::array<u8, 12>> refPos{};
        writeVec3f(nodePos.ptr()->data(), nodeX, checkY, nodeZ);
        writeVec3f(refPos.ptr()->data(), baseX, baseY, baseZ);
        const f32 nodeDist =
            callF32(kVec3DistanceAddr, nodePos.ptr()->data(), refPos.ptr()->data());
        const f32 limit = std::fmaf(nodeDist, readGuestF32(kFloatDistSlopeAddr),
                                    -readGuestF32(kFloatSampleStep0Addr));
        const f32 curBias = readF32(minDistPtr);
        if (curBias > limit) {
            writeF32(minDistPtr, limit);
        }
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x037822dc, &ksys::initSystemCallbacks_037822dc);
BOTW_EXPORT(0x03782ce4, &ksys::initSystem_03782ce4);
BOTW_EXPORT(0x0378442c, &ksys::updateCleanupAndSamples_0378442c);
BOTW_EXPORT(0x03784bc8, &ksys::updateProbeState_03784bc8);
BOTW_EXPORT(0x037852e0, &ksys::updateDirectionalWeights_037852e0);
