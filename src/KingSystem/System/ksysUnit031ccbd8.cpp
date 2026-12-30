#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cmath>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_031ccbd8 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kEmptyStringAddr = 0x10263a00u;

constexpr u32 kEventMgrBaseVtableAddr = 0x10290ca0u;
constexpr u32 kEventMgrSubVtableAAddr = 0x10290cc0u;
constexpr u32 kEventMgrSubVtableBAddr = 0x10290cd8u;
constexpr u32 kEventMgrVtableAddr = 0x102913ecu;
constexpr u32 kEventMgrIfcAVtableAddr = 0x1029140cu;
constexpr u32 kEventMgrIfcBVtableAddr = 0x10291424u;

constexpr u32 kFixedStr96InnerVtableAddr = 0x10290d68u;
constexpr u32 kFixedStr96OuterVtableAddr = 0x10290d98u;
constexpr u32 kFixedStr64InnerVtableAddr = 0x10290bd0u;
constexpr u32 kFixedStr64OuterVtableAddr = 0x10290c00u;
constexpr u32 kFixedStr32InnerVtableAddr = 0x10290b68u;
constexpr u32 kFixedStr32OuterVtableAddr = 0x10290b98u;
constexpr u32 kFixedStr256PathVtableAddr = 0x10290c68u;

constexpr u32 kInitParam0Addr = 0x10291108u;
constexpr u32 kInitParam1Addr = 0x1029110cu;
constexpr u32 kInitParam2Addr = 0x10291110u;
constexpr u32 kInitParam3Addr = 0x10291114u;
constexpr u32 kConstDistSqThreshAddr = 0x10291128u;
constexpr u32 kStrParamKeyAddr = 0x1029112cu;
constexpr u32 kStrParamValAddr = 0x1029113cu;
constexpr u32 kStrTargetActorNameAddr = 0x10291148u;
constexpr u32 kStrEventInfoCheckAddr = 0x1029117cu;
constexpr u32 kStrEventPackFmtAddr = 0x10291184u;
constexpr u32 kStrEventSubFmtAddr = 0x10291198u;
constexpr u32 kStrEventResTypeAddr = 0x102911a8u;

constexpr u32 kStrFilterTag0Addr = 0x10291224u;
constexpr u32 kStrFilterActor6Addr = 0x10291234u;
constexpr u32 kStrFilterActor1Addr = 0x1029124cu;
constexpr u32 kStrFilterSpecialActorAddr = 0x10291260u;
constexpr u32 kStrFilterEvent0Addr = 0x1029126cu;
constexpr u32 kStrFilterActor2Addr = 0x10291278u;
constexpr u32 kStrFilterActor3Addr = 0x10291284u;
constexpr u32 kStrFilterActor7Addr = 0x10291294u;
constexpr u32 kStrFilterEvent1Addr = 0x102912acu;
constexpr u32 kStrFilterEvent2SubAddr = 0x102912b8u;
constexpr u32 kStrActiveCheckAddr = 0x102912c4u;
constexpr u32 kStrSubActorCheckAddr = 0x102912e8u;
constexpr u32 kStrPrefixCheckAddr = 0x10291300u;
constexpr u32 kStrFilterTag1Addr = 0x10291310u;
constexpr u32 kStrFilterActor0Addr = 0x10291324u;
constexpr u32 kStrFilterActor4Addr = 0x10291340u;
constexpr u32 kStrFilterActor5Addr = 0x10291358u;
constexpr u32 kStrFilterEvent1SubAAddr = 0x10291370u;
constexpr u32 kStrFilterEvent1SubBAddr = 0x10291380u;
constexpr u32 kStrFilterEvent2Addr = 0x10291394u;

constexpr u32 kRttiActorTypeInfoAddr = 0x10290dd0u;
constexpr u32 kRttiResTypeInfoAddr = 0x10290d58u;

constexpr u32 kGlobalPauseHookPtrAddr = 0x1046d618u;
constexpr u32 kGlobalResourceSystemPtrAddr = 0x1047c244u;
constexpr u32 kGlobalResourceMgrPtrAddr = 0x1047c3c8u;
constexpr u32 kGlobalFlagMgrPtrAddr = 0x1047c6e0u;

constexpr u32 kRttiGuardActorAddr = 0x10485cd8u;
constexpr u32 kRttiSlotActorAddr = 0x10485cdcu;
constexpr u32 kRttiGuardResAddr = 0x10485eecu;
constexpr u32 kRttiSlotResAddr = 0x104868ecu;

constexpr u32 kMaxStrLen = 0x80000u;

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 loadU8(const u8* base, u32 offset) { return *addOffset(base, offset); }

inline void storeU8(u8* base, u32 offset, u8 value) { *addOffset(base, offset) = value; }

inline u32 loadU32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) + offset)->get();
}

inline s32 loadS32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<s32>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeU32(u8* base, u32 offset, u32 value) {
    botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + offset)->set(value);
}

inline f32 loadF32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<f32>>(botw::host_to_guest(base) + offset)->get();
}

inline u8* loadPtr(const u8* base, u32 offset) {
    const u32 addr = loadU32(base, offset);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
}

inline u8* loadGlobalPtr(u32 addr) {
    const u32 ptr = botw::guest_to_host<const botw::be<u32>>(addr)->get();
    return ptr != 0u ? botw::guest_to_host<u8>(ptr) : nullptr;
}

inline u8 loadGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 loadGlobalU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline void storeGlobalU32(u32 addr, u32 value) {
    botw::guest_to_host<botw::be<u32>>(addr)->set(value);
}

inline f32 loadConstF32(u32 addr) { return botw::guest_to_host<const botw::be<f32>>(addr)->get(); }

inline u8* ensureAddr(u32 addr, u32 allocSize) {
    if (addr != 0u)
        return botw::guest_to_host<u8>(addr);
    return botw::abi::call<u8*>(0x0308e578u, allocSize);
}

inline void assureTermination(u8* safeStr) {
    const u32 vtableAddr = loadU32(safeStr, 4u);
    const u32 vfn = botw::guest_to_host<const botw::be<u32>>(vtableAddr + 28u)->get();
    botw::abi::call<void>(vfn, safeStr);
}

inline s32 scanLength(const u8* cstr, u8 nullCh) {
    s32 len = 0;
    const u8* cur = cstr;
    while (*cur != nullCh) {
        ++len;
        ++cur;
        if (static_cast<u32>(len) > kMaxStrLen)
            return 0;
    }
    return len;
}

inline void copySafeStringToBuffered(u8* dstBufStr, u8* srcSafeStr, u8 nullCh) {
    const u32 dstAddr = loadU32(dstBufStr, 0u);
    assureTermination(srcSafeStr);
    const u32 srcAddr = loadU32(srcSafeStr, 0u);
    if (dstAddr == srcAddr)
        return;
    assureTermination(srcSafeStr);
    s32 len = scanLength(loadPtr(srcSafeStr, 0u), nullCh);
    const s32 cap = loadS32(dstBufStr, 8u);
    if (len >= cap)
        len = cap - 1;
    u8* dst = botw::guest_to_host<u8>(dstAddr);
    botw::abi::call<void>(kOSBlockMoveAddr, dst, botw::guest_to_host<u8>(srcAddr),
                          static_cast<u32>(len), 0u);
    storeU8(dst, static_cast<u32>(len), nullCh);
}

inline bool safeStringEquals(u8* lhsStr, u8* rhsStr, u8 nullCh) {
    assureTermination(lhsStr);
    assureTermination(lhsStr);
    const u32 lhsAddr = loadU32(lhsStr, 0u);
    assureTermination(rhsStr);
    const u32 rhsAddr = loadU32(rhsStr, 0u);
    if (lhsAddr == rhsAddr)
        return true;

    const u8* lhs = loadPtr(lhsStr, 0u);
    const u8* rhs = loadPtr(rhsStr, 0u);
    for (u32 k = 0u; k <= kMaxStrLen; ++k) {
        if (lhs[k] != rhs[k])
            return false;
        if (lhs[k] == nullCh)
            return true;
    }
    return false;
}

inline bool safeStringEqualsLiteral(u8* lhsStr, u32 literalAddr, u8 nullCh) {
    botw::GuestLocal<std::array<u8, 8>> litStr;
    storeU32(litStr.ptr()->data(), 0u, literalAddr);
    storeU32(litStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    return safeStringEquals(lhsStr, litStr.ptr()->data(), nullCh);
}

inline bool checkEventPairMatch(u8* self, u32 eventLitAddr, u32 subLitAddr) {
    botw::GuestLocal<std::array<u8, 8>> eventStr;
    botw::GuestLocal<std::array<u8, 8>> subStr;
    storeU32(eventStr.ptr()->data(), 0u, eventLitAddr);
    storeU32(eventStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    storeU32(subStr.ptr()->data(), 0u, subLitAddr);
    storeU32(subStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    return botw::abi::call<u32>(0x031cb08cu, self, eventStr.ptr()->data(), subStr.ptr()->data()) !=
           0u;
}

inline void constructFixedSafeStringMember(u32 baseAddr, u32 totalSize, u32 capacity,
                                           u32 innerVtable, u32 outerVtable) {
    u8* outer = ensureAddr(baseAddr, totalSize);
    if (outer == nullptr)
        return;
    u8* mid = ensureAddr(botw::host_to_guest(outer), totalSize);
    if (mid == nullptr) {
        storeU32(outer, 4u, outerVtable);
        return;
    }
    u8* buf = ensureAddr(botw::host_to_guest(mid), 12u);
    if (buf != nullptr) {
        u8* base = ensureAddr(botw::host_to_guest(buf), 8u);
        if (base != nullptr) {
            storeU32(base, 4u, kSafeStringVtableAddr);
            storeU32(base, 0u, botw::host_to_guest(mid) + 12u);
        }
        storeU32(buf, 4u, kBufferedSafeStringVtableAddr);
        storeU32(buf, 8u, capacity);
        botw::abi::call<void>(0x030b0fbcu, buf);
    }
    u8* chars = loadPtr(mid, 0u);
    storeU32(mid, 4u, innerVtable);
    storeU8(chars, 0u, loadGlobalU8(kEmptyStringAddr));
    storeU32(outer, 4u, outerVtable);
}

inline bool isActorType(u8* actor) {
    if (loadGlobalU32(kRttiGuardActorAddr) == 0u) {
        storeGlobalU32(kRttiGuardActorAddr, 1u);
        storeGlobalU32(kRttiSlotActorAddr, kRttiActorTypeInfoAddr);
    }
    if (actor == nullptr)
        return false;
    const u32 rttiFn = loadU32(loadPtr(actor, 0xe8u), 12u);
    return botw::abi::call<u32>(rttiFn, actor, botw::guest_to_host<u8>(kRttiSlotActorAddr)) != 0u;
}

inline bool isMultipleOf30(s32 v) {
    const s32 hi = static_cast<s32>((static_cast<s64>(static_cast<s32>(0x88888889u)) * v) >> 32);
    const s32 q = ((v + hi) >> 4) - (v >> 31);
    return (v - q * 30) == 0;
}

} // namespace detail_031ccbd8
#endif

u8* constructEventMgr(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_031ccbd8;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(0x0308e578u, 0x176d8u);
        if (self == nullptr)
            return nullptr;
    }

    const u32 selfAddr = botw::host_to_guest(self);
    storeU32(self, 0u, kEventMgrBaseVtableAddr);
    u8* sub4 = ensureAddr(selfAddr + 4u, 8u);
    if (sub4 != nullptr) {
        storeU32(sub4, 0u, kEventMgrSubVtableAAddr);
        storeU32(sub4, 4u, kEventMgrSubVtableBAddr);
    }
    storeU32(self, 0u, kEventMgrVtableAddr);
    storeU32(self, 8u, kEventMgrIfcAVtableAddr);
    storeU32(self, 4u, kEventMgrIfcBVtableAddr);
    botw::abi::call<void>(0x03626654u, addOffset(self, 28u), addOffset(self, 4u));

    u8* queueObj = ensureAddr(selfAddr + 0x4cu, 0x17454u);
    if (queueObj != nullptr) {
        botw::abi::call<void>(0x030bb49cu, queueObj);
        u8* poolObj = ensureAddr(botw::host_to_guest(queueObj) + 0x3cu, 0x17418u);
        if (poolObj != nullptr) {
            u8* listOuter = ensureAddr(botw::host_to_guest(poolObj), 24u);
            if (listOuter != nullptr) {
                u8* listNode = ensureAddr(botw::host_to_guest(listOuter), 12u);
                if (listNode != nullptr) {
                    const u32 nodeAddr = botw::host_to_guest(listNode);
                    storeU32(listNode, 4u, nodeAddr);
                    storeU32(listNode, 8u, 0u);
                    storeU32(listNode, 0u, nodeAddr);
                }
                storeU32(listOuter, 16u, 0u);
                storeU32(listOuter, 12u, 0u);
                storeU32(listOuter, 20u, 0u);
            }
            const u32 freeBaseAddr = botw::host_to_guest(poolObj) + 24u;
            storeU32(poolObj, 12u, freeBaseAddr);
            for (u32 i = 0u; i < 255u; ++i) {
                const u32 curAddr = freeBaseAddr + i * 372u;
                storeU32(botw::guest_to_host<u8>(curAddr), 0u, curAddr + 372u);
            }
            storeU32(botw::guest_to_host<u8>(freeBaseAddr + 255u * 372u), 0u, 0u);
            storeU32(poolObj, 16u, freeBaseAddr);
            storeU32(poolObj, 20u, 256u);
        }
    }

    u8* tail = addOffset(self, 0x174a0u);
    storeU32(tail, 0u, 0u);
    storeU8(tail, 20u, 0u);
    storeU32(tail, 4u, 0u);
    storeU8(tail, 22u, 0u);
    storeU8(tail, 23u, 0u);
    storeU8(tail, 12u, 0u);
    storeU8(tail, 24u, 0u);
    storeU32(tail, 8u, 0u);
    storeU32(tail, 16u, 0u);
    storeU8(tail, 21u, 0u);
    botw::abi::call<void>(0x030bb49cu, addOffset(tail, 28u));

    storeU32(tail, 88u, 0u);
    u8* slot92 = ensureAddr(botw::host_to_guest(tail) + 92u, 4u);
    if (slot92 != nullptr)
        storeU32(slot92, 0u, 0u);

    storeU8(tail, 96u, 0u);
    storeU32(tail, 100u, 0u);
    botw::abi::call<void>(0x031c878cu, addOffset(tail, 104u));

    u8* slot140 = ensureAddr(botw::host_to_guest(tail) + 140u, 4u);
    if (slot140 != nullptr)
        storeU32(slot140, 0u, 0u);

    storeU32(tail, 296u, 0u);
    storeU32(tail, 300u, 0u);
    storeU32(tail, 280u, 0u);
    u8* slot304 = ensureAddr(botw::host_to_guest(tail) + 304u, 4u);
    if (slot304 != nullptr)
        storeU32(slot304, 0u, 0u);

    storeU32(tail, 308u, 999u);
    const u32 tailAddr = botw::host_to_guest(tail);
    constructFixedSafeStringMember(tailAddr + 312u, 0x6cu, 0x60u, kFixedStr96InnerVtableAddr,
                                   kFixedStr96OuterVtableAddr);
    constructFixedSafeStringMember(tailAddr + 424u, 0x4cu, 0x40u, kFixedStr64InnerVtableAddr,
                                   kFixedStr64OuterVtableAddr);
    if ((tailAddr + 512u) == 0u)
        (void)botw::abi::call<u8*>(0x0308e578u, 12u);
    constructFixedSafeStringMember(tailAddr + 524u, 0x2cu, 0x20u, kFixedStr32InnerVtableAddr,
                                   kFixedStr32OuterVtableAddr);

    storeU32(tail, 504u, 0u);
    storeU32(tail, 508u, 0u);

    const u32 p0 = loadGlobalU32(kInitParam0Addr);
    const u32 p1 = loadGlobalU32(kInitParam1Addr);
    const u32 p2 = loadGlobalU32(kInitParam2Addr);
    const u32 p3 = loadGlobalU32(kInitParam3Addr);
    storeU32(tail, 104u, p0);
    storeU32(tail, 108u, p2);
    storeU32(tail, 112u, p3);
    storeU32(tail, 124u, p0);
    storeU32(tail, 128u, p0);
    storeU32(tail, 132u, p1);
    storeU8(tail, 116u, 0u);

    for (u32 i = 0u; i < 32u; ++i)
        storeU32(tail, 144u + i * 4u, 0u);

    storeU32(tail, 272u, 0u);
    storeU32(tail, 276u, 0u);
    storeU32(tail, 304u, loadU32(tail, 304u) | 2u);
    return self;
#else
    return self;
#endif
}

void updateEventMgr(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_031ccbd8;

    const u32 flags = loadU32(self, 0x175d0u);
    if ((flags & 0x1000u) == 0u || (flags & 0x10000u) != 0u)
        return;

    storeU8(loadGlobalPtr(kGlobalFlagMgrPtrAddr), 24u, 0u);
    storeU8(loadGlobalPtr(kGlobalFlagMgrPtrAddr), 25u, 0u);

    if ((loadU32(self, 0x175d0u) & 0x4000u) != 0u && isMultipleOf30(loadS32(self, 0x17694u))) {
        u8* resSys = loadGlobalPtr(kGlobalResourceSystemPtrAddr);
        u8* iter = botw::abi::call<u8*>(0x0378f1dcu, resSys);
        const f32 distSqThresh = loadConstF32(kConstDistSqThreshAddr);
        const u8 nullCh = loadGlobalU8(kEmptyStringAddr);

        u8* actor = nullptr;
        while (true) {
            botw::GuestLocal<botw::be<u32>> filterType;
            filterType.ptr()->set(12u);
            actor = botw::abi::call<u8*>(0x0378f55cu, resSys, iter, actor, filterType.ptr());
            if (actor == nullptr)
                break;
            if (!isActorType(actor))
                continue;

            bool skipActor = false;
            if (safeStringEqualsLiteral(addOffset(actor, 4u), kStrTargetActorNameAddr, nullCh)) {
                botw::GuestLocal<std::array<u8, 8>> keyStr;
                botw::GuestLocal<botw::be<u32>> valOut;
                storeU32(keyStr.ptr()->data(), 0u, kStrParamKeyAddr);
                storeU32(keyStr.ptr()->data(), 4u, kSafeStringVtableAddr);
                if (botw::abi::call<u32>(0x03420f1cu, addOffset(actor, 0x40cu), valOut.ptr(),
                                         keyStr.ptr()->data()) != 0u) {
                    botw::GuestLocal<std::array<u8, 8>> valStr;
                    botw::GuestLocal<std::array<u8, 8>> expectStr;
                    storeU32(valStr.ptr()->data(), 0u, valOut.ptr()->get());
                    storeU32(valStr.ptr()->data(), 4u, kSafeStringVtableAddr);
                    storeU32(expectStr.ptr()->data(), 0u, kStrParamValAddr);
                    storeU32(expectStr.ptr()->data(), 4u, kSafeStringVtableAddr);
                    const u32 safeAssureFn = loadGlobalU32(kSafeStringVtableAddr + 28u);
                    botw::abi::call<void>(safeAssureFn, valStr.ptr()->data());
                    assureTermination(valStr.ptr()->data());
                    const u32 lhsAddr = loadU32(valStr.ptr()->data(), 0u);
                    assureTermination(expectStr.ptr()->data());
                    const u32 rhsAddr = loadU32(expectStr.ptr()->data(), 0u);
                    if (lhsAddr == rhsAddr) {
                        skipActor = true;
                    } else {
                        const u8* lhs = loadPtr(valStr.ptr()->data(), 0u);
                        const u8* rhs = loadPtr(expectStr.ptr()->data(), 0u);
                        for (u32 k = 0u; k <= kMaxStrLen; ++k) {
                            if (lhs[k] != rhs[k])
                                break;
                            if (lhs[k] == nullCh) {
                                skipActor = true;
                                break;
                            }
                        }
                    }
                }
                if (skipActor)
                    continue;
            }

            const f32 dx = loadF32(actor, 0x204u) - loadF32(self, 0x176a0u);
            const f32 dz = loadF32(actor, 0x224u) - loadF32(self, 0x176a8u);
            const f32 distSq = std::fma(dx, dx, dz * dz);
            if (distSq < distSqThresh)
                botw::abi::call<void>(0x0379ad04u, actor);
        }
        botw::abi::call<void>(0x0378f778u, resSys);
    }

    botw::abi::call<void>(0x031c8f80u, self);

    u8* slotsBase = addOffset(self, 0x17530u);
    for (s32 i = 0; i < 32; ++i) {
        u8* slot = loadPtr(slotsBase, static_cast<u32>(i) * 4u);
        if (slot == nullptr)
            continue;
        if ((loadU32(self, 0x1752cu) & 2u) != 0u && loadU8(slot, 400u) == 0u)
            continue;

        u8* activeEvt = loadPtr(self, 0x175b0u);
        if (activeEvt != nullptr && loadU8(slot, 400u) == 0u && activeEvt != slot &&
            loadPtr(self, 0x175b4u) != slot) {
            botw::abi::call<void>(0x031d8ab4u, slot);
            continue;
        }

        if (botw::abi::call<u32>(0x031d8158u, slot) == 0u) {
            if (loadU8(slot, 0x191u) != 0u)
                --i;
            continue;
        }

        if (loadPtr(self, 0x175b0u) == slot)
            storeU32(self, 0x175b0u, 0u);
        if (loadPtr(self, 0x175b4u) == slot)
            storeU32(self, 0x175b4u, 0u);

        if (loadU8(slot, 0x194u) != 0u && loadS32(slot, 0x1ccu) < 3) {
            u8* nameField = addOffset(slot, 0x34u);
            assureTermination(nameField);
            botw::GuestLocal<std::array<u8, 140>> fmtBufA;
            botw::abi::call<void>(0x031cd5f0u, fmtBufA.ptr()->data(), loadPtr(nameField, 0u));

            u8* subField = addOffset(slot, 0x80u);
            assureTermination(subField);
            botw::GuestLocal<std::array<u8, 140>> fmtBufB;
            botw::abi::call<void>(0x031cd5f0u, fmtBufB.ptr()->data(), loadPtr(subField, 0u));
        }

        botw::abi::call<void>(0x031c8e44u, self, addOffset(slot, 16u));
        const u32 dtorFn = loadU32(loadPtr(slot, 0u), 12u);
        botw::abi::call<void>(dtorFn, slot, 3u);
        storeU32(slotsBase, static_cast<u32>(i) * 4u, 0u);
    }

    const u32 endFlags = loadU32(self, 0x175d0u);
    if ((endFlags & 0x8000u) == 0u && botw::abi::call<u32>(0x031c7f74u, self) == 0u &&
        (endFlags & 0x40000u) == 0u) {
        botw::abi::call<void>(0x031e20e8u, loadPtr(self, 0x175c4u), 0u);
    }

    if (loadPtr(self, 0x175b0u) == nullptr)
        storeU32(self, 0x175d4u, loadU32(self, 0x175d4u) + 1u);
    else
        storeU32(self, 0x175d4u, 0u);

    botw::abi::call<void>(0x031f6264u, loadPtr(self, 0x17644u));

    if (loadU8(self, 0x174b5u) != 0u) {
        if (u8* hookMgr = loadGlobalPtr(kGlobalPauseHookPtrAddr)) {
            if (u8* hookObj = loadPtr(hookMgr, 0xac8u)) {
                const u32 hookFn = loadU32(loadPtr(hookObj, 0u), 12u);
                botw::abi::call<void>(hookFn, hookObj, 1u, 1u);
            }
        }
    }

    if (u8* subObj = loadPtr(self, 0x175b8u)) {
        const u32 subFn = loadU32(loadPtr(subObj, 0u), 68u);
        botw::abi::call<void>(subFn, subObj);
    }

    storeU8(self, 0x17500u, 0u);
    storeU8(self, 0x174b5u, 0u);
    storeU32(self, 0x17694u, loadU32(self, 0x17694u) + 1u);
    storeU8(self, 0x174b8u, 0u);
#else
    (void)self;
#endif
}

bool loadEventMetadata(u8* self, u8* eventNameStr, u8* outMeta) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_031ccbd8;

    botw::abi::call<void>(0x03887034u, loadPtr(self, 0x17504u));
    botw::abi::call<void>(0x037f27d0u, loadGlobalPtr(kGlobalResourceMgrPtrAddr), 0u);

    botw::GuestLocal<std::array<u8, 48>> packHandle;
    botw::GuestLocal<std::array<u8, 80>> packArg;
    botw::abi::call<void>(0x037e5ec0u, packHandle.ptr()->data());
    botw::abi::call<void>(0x037e5bfcu, packArg.ptr()->data());

    assureTermination(eventNameStr);
    botw::GuestLocal<std::array<u8, 268>> packPathStr;
    botw::abi::call<void>(0x031cd788u, packPathStr.ptr()->data(),
                          botw::guest_to_host<const u8>(kStrEventPackFmtAddr),
                          loadPtr(eventNameStr, 0u));

    botw::GuestLocal<std::array<u8, 8>> resTypeStr;
    storeU32(resTypeStr.ptr()->data(), 0u, kStrEventResTypeAddr);
    storeU32(resTypeStr.ptr()->data(), 4u, kSafeStringVtableAddr);
    botw::abi::call<void>(0x030b0cb8u, addOffset(packArg.ptr()->data(), 8u),
                          resTypeStr.ptr()->data());
    storeU8(packArg.ptr()->data(), 28u, 0u);
    botw::abi::call<void>(0x030b0cb8u, addOffset(packArg.ptr()->data(), 72u),
                          packPathStr.ptr()->data());
    storeU8(packArg.ptr()->data(), 26u, 0u);
    storeU32(packArg.ptr()->data(), 32u, 0x100u);

    botw::abi::call<void>(0x037e6210u, packHandle.ptr()->data(), packPathStr.ptr()->data(),
                          packArg.ptr()->data(), 0u);
    botw::abi::call<void>(0x037e5be8u, packArg.ptr()->data(), 0u);

    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
    botw::GuestLocal<std::array<u8, 12 + 256>> subPathStr;
    storeU32(subPathStr.ptr()->data(), 0u,
             botw::host_to_guest(addOffset(subPathStr.ptr()->data(), 12u)));
    storeU32(subPathStr.ptr()->data(), 4u, kBufferedSafeStringVtableAddr);
    storeU32(subPathStr.ptr()->data(), 8u, 256u);
    botw::abi::call<void>(0x030b0fbcu, subPathStr.ptr()->data());
    storeU8(loadPtr(subPathStr.ptr()->data(), 0u), 0u, nullCh);
    storeU32(subPathStr.ptr()->data(), 4u, kFixedStr256PathVtableAddr);

    assureTermination(eventNameStr);
    botw::abi::call<void>(0x030b0e10u, subPathStr.ptr()->data(),
                          botw::guest_to_host<const u8>(kStrEventSubFmtAddr),
                          loadPtr(eventNameStr, 0u));

    botw::GuestLocal<std::array<u8, 48>> resHandle;
    botw::GuestLocal<std::array<u8, 80>> resArg;
    botw::abi::call<void>(0x037e5ec0u, resHandle.ptr()->data());
    botw::abi::call<void>(0x037e5bfcu, resArg.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> resTypeStr2;
    storeU32(resTypeStr2.ptr()->data(), 0u, kStrEventResTypeAddr);
    storeU32(resTypeStr2.ptr()->data(), 4u, kSafeStringVtableAddr);
    botw::abi::call<void>(0x030b0cb8u, addOffset(resArg.ptr()->data(), 8u),
                          resTypeStr2.ptr()->data());
    if (botw::abi::call<u32>(0x037e6128u, packHandle.ptr()->data()) != 0u)
        storeU32(resArg.ptr()->data(), 60u, botw::host_to_guest(packHandle.ptr()->data()));

    botw::GuestLocal<botw::be<u32>> statusOut;
    statusOut.ptr()->set(15u);
    u8* eventRes =
        botw::abi::call<u8*>(0x037e6210u, resHandle.ptr()->data(), subPathStr.ptr()->data(),
                             resArg.ptr()->data(), statusOut.ptr());

    if (loadGlobalU32(kRttiGuardResAddr) == 0u) {
        storeGlobalU32(kRttiGuardResAddr, 1u);
        storeGlobalU32(kRttiSlotResAddr, kRttiResTypeInfoAddr);
    }
    if (eventRes != nullptr) {
        const u32 rttiFn = loadU32(loadPtr(eventRes, 0u), 12u);
        if (botw::abi::call<u32>(rttiFn, eventRes, botw::guest_to_host<u8>(kRttiSlotResAddr)) == 0u)
            eventRes = nullptr;
    }

    botw::abi::call<void>(0x037f27d0u, loadGlobalPtr(kGlobalResourceMgrPtrAddr), 1u);

    if (eventRes != nullptr && outMeta != nullptr) {
        storeU32(outMeta, 0u, loadU32(eventRes, 0x1e4u));
        storeU32(outMeta, 4u, loadU32(eventRes, 0x1e8u));
        storeU32(outMeta, 8u, loadU32(eventRes, 0x1ecu));

        copySafeStringToBuffered(addOffset(outMeta, 12u), addOffset(eventRes, 0x2ecu), nullCh);
        storeU8(outMeta, 32u, loadU8(eventRes, 0x324u));
        copySafeStringToBuffered(addOffset(outMeta, 36u), addOffset(eventRes, 0x35cu), nullCh);
        copySafeStringToBuffered(addOffset(outMeta, 112u), addOffset(eventRes, 0x370u), nullCh);

        storeU8(outMeta, 328u, loadU8(eventRes, 0x34cu));
        storeU32(outMeta, 332u, loadU32(eventRes, 0x334u));
        storeU32(outMeta, 336u, loadU32(eventRes, 0x338u));
        storeU32(outMeta, 340u, loadU32(eventRes, 0x33cu));
        copySafeStringToBuffered(addOffset(outMeta, 188u), addOffset(eventRes, 0x4f4u), nullCh);

        botw::GuestLocal<std::array<u8, 8>> checkSrc;
        botw::GuestLocal<std::array<u8, 8>> checkLit;
        storeU32(checkSrc.ptr()->data(), 0u, loadU32(eventRes, 0x2ecu));
        storeU32(checkSrc.ptr()->data(), 4u, kSafeStringVtableAddr);
        storeU32(checkLit.ptr()->data(), 0u, kStrEventInfoCheckAddr);
        storeU32(checkLit.ptr()->data(), 4u, kSafeStringVtableAddr);
        const u32 safeAssureFn = loadGlobalU32(kSafeStringVtableAddr + 28u);
        botw::abi::call<void>(safeAssureFn, checkSrc.ptr()->data());
        assureTermination(checkSrc.ptr()->data());
        const u32 lhsAddr = loadU32(checkSrc.ptr()->data(), 0u);
        assureTermination(checkLit.ptr()->data());
        const u32 rhsAddr = loadU32(checkLit.ptr()->data(), 0u);
        bool isSpecial = (lhsAddr == rhsAddr);
        if (!isSpecial) {
            const u8* lhs = loadPtr(checkSrc.ptr()->data(), 0u);
            const u8* rhs = loadPtr(checkLit.ptr()->data(), 0u);
            for (u32 k = 0u; k <= kMaxStrLen; ++k) {
                if (lhs[k] != rhs[k])
                    break;
                if (lhs[k] == nullCh) {
                    isSpecial = true;
                    break;
                }
            }
        }
        storeU8(outMeta, 344u, isSpecial ? 1u : 0u);
    }

    botw::abi::call<void>(0x037e5be8u, resArg.ptr()->data(), 0u);
    botw::abi::call<void>(0x037e6024u, resHandle.ptr()->data(), 2u);
    botw::abi::call<void>(0x037e6024u, packHandle.ptr()->data(), 2u);
    return eventRes != nullptr;
#else
    (void)self;
    (void)eventNameStr;
    (void)outMeta;
    return false;
#endif
}

u32 shouldPauseActorForEvent(u8* self, u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_031ccbd8;

    u8* curEvt = botw::abi::call<u8*>(0x031cb354u, self);
    if (curEvt == nullptr)
        return 0u;

    const u8 nullCh = loadGlobalU8(kEmptyStringAddr);
    if (safeStringEqualsLiteral(addOffset(curEvt, 0x54u), kStrActiveCheckAddr, nullCh))
        return 0u;
    if (botw::abi::call<u32>(0x03797790u, actor, 0x1cu) != 0u)
        return 0u;
    if (botw::abi::call<u32>(0x031d20c0u, curEvt) == 0u)
        return 0u;

    if (u8* mainActorLink = botw::abi::call<u8*>(0x031ca408u, self, 0u)) {
        if (botw::abi::call<u32>(0x0378da58u, mainActorLink, actor) != 0u)
            return 0u;

        if (u8* actorSub = loadPtr(actor, 0x4fcu)) {
            if (u8* aiSub = loadPtr(actorSub, 0x28u)) {
                if (u8* tagPtr =
                        botw::abi::call<u8*>(0x0313dc30u, addOffset(aiSub, 0x20u), 0x1du)) {
                    botw::GuestLocal<std::array<u8, 12>> linkRef;
                    storeU8(linkRef.ptr()->data(), 0u, 0u);
                    storeU32(linkRef.ptr()->data(), 4u, 0u);
                    storeU8(linkRef.ptr()->data(), 8u, 0u);
                    if (loadS32(mainActorLink, 4u) == -1) {
                        botw::abi::call<void>(0x031f9dc0u, linkRef.ptr()->data(), 0u);
                    } else {
                        u8* linkMgr = loadPtr(mainActorLink, 0u);
                        u8* lockPtr = botw::abi::call<u8*>(0x0378d87cu, linkMgr);
                        u8* resolved = botw::abi::call<u8*>(
                            0x0378d8dcu, loadPtr(mainActorLink, 0u), loadU32(mainActorLink, 4u),
                            static_cast<u32>(loadU8(mainActorLink, 8u)));
                        if (resolved != nullptr) {
                            if (!isActorType(resolved))
                                resolved = nullptr;
                            botw::abi::call<void>(0x031f9dc0u, linkRef.ptr()->data(), resolved);
                        }
                        if (lockPtr != nullptr)
                            botw::abi::call<void>(0x030bb69cu, lockPtr);
                    }
                    const u32 refId = botw::abi::call<u32>(0x030e1b88u, linkRef.ptr()->data());
                    botw::abi::call<void>(0x031f9d70u, linkRef.ptr()->data(), 2u);
                    if (refId == loadU32(tagPtr, 0u))
                        return 0u;
                }
            }
        }
    }

    if (botw::abi::call<u32>(0x031cad5cu, self) == 0u) {
        if (loadU32(actor, 0xfcu) == 0u) {
            u8* sub = loadPtr(actor, 0x4fcu);
            if (sub == nullptr || (loadU32(sub, 0u) & 0x20000u) == 0u)
                return 1u;
        }
        return 0u;
    }

    u8* actorSub = loadPtr(actor, 0x4fcu);
    if (actorSub == nullptr) {
        botw::GuestLocal<std::array<u8, 8>> resolvedName;
        storeU32(resolvedName.ptr()->data(), 0u, loadU32(actor, 4u));
        storeU32(resolvedName.ptr()->data(), 4u, kSafeStringVtableAddr);
        botw::abi::call<void>(0x0339c4b4u, resolvedName.ptr()->data(), actor);
        if (safeStringEqualsLiteral(resolvedName.ptr()->data(), kStrSubActorCheckAddr, nullCh))
            return 1u;
        actorSub = loadPtr(actor, 0x4fcu);
    }

    bool prefixMatch = true;
    if (actorSub != nullptr) {
        const u8* prefix = botw::guest_to_host<const u8>(kStrPrefixCheckAddr);
        if (*prefix != nullCh) {
            const u8* actorName = loadPtr(actor, 4u);
            u32 idx = 0u;
            while (prefix[idx] != nullCh) {
                if (actorName[idx] != prefix[idx]) {
                    prefixMatch = false;
                    break;
                }
                ++idx;
            }
        }
    }
    if (prefixMatch)
        return 0u;

    const u32 getSubFn = loadU32(loadPtr(actor, 0xe8u), 0x41cu);
    u8* subComp = botw::abi::call<u8*>(getSubFn, actor);
    if (subComp != nullptr && (loadU32(subComp, 0x100u) & 0xffu) == 1u)
        return 0u;

    if ((loadU32(actor, 0x364u) & 0x40000000u) != 0u) {
        u8* parent = botw::abi::call<u8*>(0x0378af6cu, actor);
        if (!isActorType(parent))
            parent = nullptr;
        if (parent != nullptr && botw::abi::call<u32>(0x03396334u, parent) != 0u)
            return 0u;
    }

    if (checkEventPairMatch(self, kStrFilterEvent0Addr, kStrFilterTag1Addr) ||
        checkEventPairMatch(self, kStrFilterEvent0Addr, kStrFilterTag0Addr)) {
        u8* actorNameStr = addOffset(actor, 4u);
        if (safeStringEqualsLiteral(actorNameStr, kStrFilterActor0Addr, nullCh) ||
            safeStringEqualsLiteral(actorNameStr, kStrFilterActor1Addr, nullCh) ||
            safeStringEqualsLiteral(actorNameStr, kStrFilterActor2Addr, nullCh) ||
            safeStringEqualsLiteral(actorNameStr, kStrFilterActor3Addr, nullCh) ||
            safeStringEqualsLiteral(actorNameStr, kStrFilterActor4Addr, nullCh) ||
            safeStringEqualsLiteral(actorNameStr, kStrFilterActor5Addr, nullCh) ||
            safeStringEqualsLiteral(actorNameStr, kStrFilterActor6Addr, nullCh) ||
            safeStringEqualsLiteral(actorNameStr, kStrFilterActor7Addr, nullCh)) {
            return 0u;
        }
    }

    if (checkEventPairMatch(self, kStrFilterEvent1Addr, kStrFilterEvent1Addr) ||
        checkEventPairMatch(self, kStrFilterEvent1Addr, kStrFilterEvent1SubAAddr) ||
        checkEventPairMatch(self, kStrFilterEvent1Addr, kStrFilterEvent1SubBAddr) ||
        checkEventPairMatch(self, kStrFilterEvent2Addr, kStrFilterEvent2SubAddr)) {
        if (safeStringEqualsLiteral(addOffset(actor, 4u), kStrFilterSpecialActorAddr, nullCh))
            return 0u;
    }

    return 1u;
#else
    (void)self;
    (void)actor;
    return 0u;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x031c880c, &ksys::constructEventMgr);
BOTW_EXPORT(0x031c9744, &ksys::updateEventMgr);
BOTW_EXPORT(0x031ca760, &ksys::loadEventMetadata);
BOTW_EXPORT(0x031cbcb4, &ksys::shouldPauseActorForEvent);
