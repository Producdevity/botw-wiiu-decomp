// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include <array>
#include <type_traits>
#include <utility>

namespace ksys::act {

namespace {

[[maybe_unused]] inline u32 guestAddrOf(const void* ptr) noexcept {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* guestToHostU8(u32 addr) noexcept {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) noexcept {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8 readGuestU8(u32 addr) noexcept {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) noexcept {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) noexcept {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestF32(u32 addr, f32 val) noexcept {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<f32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

template <typename R, typename... Args>
[[maybe_unused]] inline R guestCall(u32 addr, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<R>(addr, std::forward<Args>(args)...);
#else
    (void)addr;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kOperatorNewNothrowHeapAddr = 0x0308e5f8u;
constexpr u32 kIDisposerCtorAddr = 0x030a594cu;
constexpr u32 kSetActiveHeapAddr = 0x030aa420u;
constexpr u32 kBufferedAssureTermAddr = 0x030b0fbcu;
constexpr u32 kResourceBaseCtorAddr = 0x037e591cu;
constexpr u32 kParamBaseCtorAddr = 0x03acfe58u;
constexpr u32 kParamIOCtorAddr = 0x03ad3140u;
constexpr u32 kIParamObjCtorAddr = 0x03ad4ed0u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kGlobalHeapMgrPtrAddr = 0x1046c8b0u;

struct GuestSafeString {
    be<u32> mStringTop = 0u;
    be<u32> mVtable = 0u;
};

void callSafeStringAssureTerm(u32 strAddr) {
    const u32 vtbl = readGuestU32(strAddr + 4u);
    guestCall<void>(readGuestU32(vtbl + 0x1cu), strAddr);
}

void initFixedSafeString32(u32 addr, u32 vtblTemp, u32 vtblFinal) {
    if (addr == 0u) {
        addr = guestCall<u32>(kOperatorNewAddr, 0x2cu);
        if (addr == 0u) {
            return;
        }
    }
    writeGuestU32(addr + 0x04u, kBufferedSafeStringVtblAddr);
    writeGuestU32(addr + 0x00u, addr + 0x0cu);
    writeGuestU32(addr + 0x08u, 0x20u);
    guestCall<void>(kBufferedAssureTermAddr, addr);
    const u32 top = readGuestU32(addr);
    writeGuestU32(addr + 0x04u, vtblTemp);
    writeGuestU8(top, readGuestU8(kNullCharAddr));
    writeGuestU32(addr + 0x04u, vtblFinal);
}

void initFixedSafeString128(u32 addr) {
    if (addr == 0u) {
        addr = guestCall<u32>(kOperatorNewAddr, 0x8cu);
        if (addr == 0u) {
            return;
        }
    }
    writeGuestU32(addr + 0x04u, kBufferedSafeStringVtblAddr);
    writeGuestU32(addr + 0x00u, addr + 0x0cu);
    writeGuestU32(addr + 0x08u, 0x80u);
    guestCall<void>(kBufferedAssureTermAddr, addr);
    const u32 top = readGuestU32(addr);
    writeGuestU32(addr + 0x04u, 0x1030bd08u);
    writeGuestU8(top, readGuestU8(kNullCharAddr));
    writeGuestU32(addr + 0x04u, 0x1030bd38u);
}

void initDirectFactoryBase(u32 factoryAddr, f32 workScale, u32 workAdd, u32 vtbl4c, u32 vtbl1c) {
    writeGuestU32(factoryAddr + 0x08u, factoryAddr);
    writeGuestU32(factoryAddr + 0x04u, 0u);
    writeGuestU32(factoryAddr + 0x00u, 0u);
    writeGuestU32(factoryAddr + 0x0cu, 0u);
    guestCall<void>(kIDisposerCtorAddr, factoryAddr + 0x10u);
    writeGuestU32(factoryAddr + 0x4cu, 0x1027a5dcu);
    writeGuestU32(factoryAddr + 0x1cu, 0x1027a614u);
    initFixedSafeString32(factoryAddr + 0x20u, 0x1030bde8u, 0x1030be18u);
    writeGuestU32(factoryAddr + 0x4cu, 0x1027a624u);
    writeGuestU32(factoryAddr + 0x1cu, 0x1027a664u);
    writeGuestF32(factoryAddr + 0x50u, workScale);
    writeGuestU32(factoryAddr + 0x54u, workAdd);
    writeGuestU32(factoryAddr + 0x1cu, 0x1030bee8u);
    writeGuestU32(factoryAddr + 0x4cu, 0x1030c608u);
    writeGuestU32(factoryAddr + 0x4cu, vtbl4c);
    writeGuestU32(factoryAddr + 0x1cu, vtbl1c);
}

void initEmbeddedParamIOResource(u32 resAddr, u32 extStrAddr, u32 vtbl20, u32 vtbl18c, u32 vtbl238,
                                 u32 vtbl220) {
    botw::GuestLocal<GuestSafeString> extStr;
    extStr->mStringTop = extStrAddr;
    extStr->mVtable = kSafeStringVtblAddr;
    guestCall<void>(kParamIOCtorAddr, resAddr, guestAddrOf(extStr.ptr()), 0u);

    writeGuestU32(resAddr + 0x020u, 0x1030c550u);
    writeGuestU32(resAddr + 0x190u, 0x1cu);
    writeGuestU32(resAddr + 0x18cu, 0x1030beb8u);
    initFixedSafeString128(resAddr + 0x194u);

    guestCall<void>(kResourceBaseCtorAddr, resAddr + 0x220u);
    writeGuestU32(resAddr + 0x020u, vtbl20);
    writeGuestU32(resAddr + 0x238u, vtbl238);
    writeGuestU32(resAddr + 0x18cu, vtbl18c);
    writeGuestU32(resAddr + 0x220u, vtbl220);
}

void initParamWithFixedString32(u32 paramAddr) {
    guestCall<void>(kParamBaseCtorAddr, paramAddr);
    writeGuestU32(paramAddr + 0x08u, 0x1030c3e8u);
    initFixedSafeString32(paramAddr + 0x0cu, 0x1030bde8u, 0x1030be18u);
    writeGuestU32(paramAddr + 0x10u, 0x1030be18u);
}

void initActorParamResourceFields(u32 resAddr) {
    initEmbeddedParamIOResource(resAddr, 0x1030bc88u, 0x102ef370u, 0x102ef408u, 0x102ef418u,
                                0x102ef428u);
    writeGuestU32(resAddr + 0x244u, 0x01800000u);
    writeGuestU32(resAddr + 0x248u, 0u);
    writeGuestU32(resAddr + 0x240u, 0u);
    initFixedSafeString32(resAddr + 0x24cu, 0x1030bde8u, 0x1030be18u);

    guestCall<void>(kIParamObjCtorAddr, resAddr + 0x278u);
    writeGuestU32(resAddr + 0x290u, 0x1030c5c0u);

    initParamWithFixedString32(resAddr + 0x294u);
    initParamWithFixedString32(resAddr + 0x2ccu);
    initParamWithFixedString32(resAddr + 0x304u);

    writeGuestU32(resAddr + 0x340u, 0u);
    writeGuestU32(resAddr + 0x33cu, 0u);
}

} // namespace

void initAIControllerActions(u8* actor, u8* controller, u32 actionKind, u32 heapParam,
                             u32 flagsParam, u32 contextParam) {
    const u32 actorAddr = guestAddrOf(actor);
    const u32 controllerAddr = guestAddrOf(controller);
    const u32 actorInfo = readGuestU32(controllerAddr + 0x68u);
    writeGuestU32(controllerAddr + 0x64u, 0u);

    callSafeStringAssureTerm(actorInfo + 0x350u);
    guestCall<void>(0x037316b0u, actorAddr, controllerAddr, 7u, 0x1030d4bcu, 0x1030d56cu,
                    readGuestU32(actorInfo + 0x350u), heapParam, flagsParam, contextParam);

    callSafeStringAssureTerm(actorInfo + 0x2ecu);
    guestCall<void>(0x03731ec0u, actorAddr, controllerAddr, 0x0bu, 0x1030d464u, 0x1030d578u,
                    readGuestU32(actorInfo + 0x2ecu), heapParam, flagsParam, contextParam);

    u32 totalItems = 0u;
    if (readGuestU32(controllerAddr + 0x70u) != 0u) {
        totalItems = readGuestU32(readGuestU32(controllerAddr + 0x70u) + 0x244u);
    }
    if (readGuestU32(controllerAddr + 0x84u) != 0u) {
        totalItems += readGuestU32(readGuestU32(controllerAddr + 0x84u) + 0x2e4u);
    }
    if (readGuestU32(controllerAddr + 0x94u) != 0u) {
        totalItems += readGuestU32(readGuestU32(controllerAddr + 0x94u) + 0x264u);
    }

    guestCall<void>(0x03743bb0u, controllerAddr, actionKind, 1u, totalItems);
    writeGuestU32(controllerAddr + 0x64u, 1u);

    const u32 behaviorsSec = readGuestU32(controllerAddr + 0x70u);
    if (behaviorsSec != 0u && static_cast<s32>(readGuestU32(behaviorsSec + 0x244u)) > 0) {
        u32 idx = 0u;
        u32 elemOffset = 0u;
        do {
            u32 elemAddr = readGuestU32(behaviorsSec + 0x248u);
            if (idx < readGuestU32(behaviorsSec + 0x244u)) {
                elemAddr += elemOffset;
            }
            callSafeStringAssureTerm(elemAddr + 0x20u);
            const u32 item = guestCall<u32>(
                0x03730690u, actorAddr, controllerAddr, 0x19u, 0x1030d588u, 0x1030d430u,
                readGuestU32(elemAddr + 0x20u), heapParam, flagsParam, contextParam);
            if (item != 0u) {
                writeGuestU32(item + 0x190u, 0x19u);
                guestCall<void>(0x03779668u, behaviorsSec, idx);
            }
            ++idx;
            elemOffset += 0x48u;
        } while (static_cast<s32>(idx) < static_cast<s32>(readGuestU32(behaviorsSec + 0x244u)));
    }

    const u32 actionsSec = readGuestU32(controllerAddr + 0x84u);
    if (actionsSec != 0u && static_cast<s32>(readGuestU32(actionsSec + 0x2e4u)) > 0) {
        u32 idx = 0u;
        u32 elemOffset = 0u;
        do {
            u32 elemAddr = readGuestU32(actionsSec + 0x2e8u);
            if (idx < readGuestU32(actionsSec + 0x2e4u)) {
                elemAddr += elemOffset;
            }
            callSafeStringAssureTerm(elemAddr + 0x20u);
            const u32 item = guestCall<u32>(
                0x03730ea0u, actorAddr, controllerAddr, 0x1au, 0x1030d47cu, 0x1030d434u,
                readGuestU32(elemAddr + 0x20u), heapParam, flagsParam, contextParam);
            if (item != 0u) {
                writeGuestU32(item + 0x190u, 0x1au);
                u32 dstElem = readGuestU32(actionsSec + 0x2e8u);
                if (idx < readGuestU32(actionsSec + 0x2e4u)) {
                    dstElem += elemOffset;
                }
                writeGuestU32(dstElem + 0x54u, item);
            }
            ++idx;
            elemOffset += 0x58u;
        } while (static_cast<s32>(idx) < static_cast<s32>(readGuestU32(actionsSec + 0x2e4u)));
    }

    const u32 queriesSec = readGuestU32(controllerAddr + 0x94u);
    if (queriesSec != 0u && static_cast<s32>(readGuestU32(queriesSec + 0x264u)) > 0) {
        u32 idx = 0u;
        u32 elemOffset = 0u;
        do {
            u32 elemAddr = readGuestU32(queriesSec + 0x268u);
            if (idx < readGuestU32(queriesSec + 0x264u)) {
                elemAddr += elemOffset;
            }
            callSafeStringAssureTerm(elemAddr + 0x0cu);
            const u32 item = guestCall<u32>(
                0x037326d0u, actorAddr, controllerAddr, 0x1bu, 0x1030d4d0u, 0x1030d594u,
                readGuestU32(elemAddr + 0x0cu), heapParam, flagsParam, contextParam);
            if (item != 0u) {
                writeGuestU32(item + 0x190u, 0x1bu);
                u32 dstElem = readGuestU32(queriesSec + 0x268u);
                if (idx < readGuestU32(queriesSec + 0x264u)) {
                    dstElem += elemOffset;
                }
                writeGuestU32(dstElem + 0x30u, item);
            }
            ++idx;
            elemOffset += 0x34u;
        } while (static_cast<s32>(idx) < static_cast<s32>(readGuestU32(queriesSec + 0x264u)));
    }

    writeGuestU32(controllerAddr + 0x64u, 0u);

    struct SlotCallDesc {
        u32 strOff;
        u32 fnAddr;
        u32 typeId;
        u32 nameAddr;
        u32 descAddr;
    };
    static constexpr std::array<SlotCallDesc, 15> kSlots = {{
        {0x2b0u, 0x03732ee0u, 0x03u, 0x1030d48cu, 0x1030d43cu},
        {0x2c4u, 0x037336f0u, 0x04u, 0x1030d5a0u, 0x1030d5b8u},
        {0x328u, 0x03733f00u, 0x05u, 0x1030d50cu, 0x1030d424u},
        {0x33cu, 0x03734710u, 0x06u, 0x1030d5c4u, 0x1030d5d4u},
        {0x2d8u, 0x03734f20u, 0x0au, 0x1030d51cu, 0x1030d5e0u},
        {0x300u, 0x03735730u, 0x0cu, 0x1030d5ecu, 0x1030d444u},
        {0x314u, 0x03735f40u, 0x0du, 0x1030d49cu, 0x1030d530u},
        {0x3a0u, 0x03736750u, 0x11u, 0x1030d4acu, 0x1030d44cu},
        {0x3b4u, 0x03736f60u, 0x12u, 0x1030d608u, 0x1030d454u},
        {0x3c8u, 0x03737770u, 0x13u, 0x1030d618u, 0x1030d45cu},
        {0x3dcu, 0x03737f80u, 0x14u, 0x1030d53cu, 0x1030d42cu},
        {0x404u, 0x03738790u, 0x08u, 0x1030d628u, 0x1030d63cu},
        {0x3f0u, 0x03738fa0u, 0x15u, 0x1030d548u, 0x1030d648u},
        {0x418u, 0x037397b0u, 0x16u, 0x1030d4e4u, 0x1030d55cu},
        {0x440u, 0x03739fc0u, 0x18u, 0x1030d4f8u, 0x1030d654u},
    }};

    for (const auto& slot : kSlots) {
        callSafeStringAssureTerm(actorInfo + slot.strOff);
        guestCall<void>(slot.fnAddr, actorAddr, controllerAddr, slot.typeId, slot.nameAddr,
                        slot.descAddr, readGuestU32(actorInfo + slot.strOff), heapParam, flagsParam,
                        contextParam);
    }

    writeGuestU8(controllerAddr + 5u, 0u);
    guestCall<void>(0x03744688u, controllerAddr, actorAddr);
}

u8* constructActorParamFactory(u8* factory, u32 workAdd, f32 workScale) {
    u32 selfAddr = guestAddrOf(factory);
    if (selfAddr == 0u) {
        selfAddr = guestCall<u32>(kOperatorNewAddr, 0x39cu);
        if (selfAddr == 0u) {
            return nullptr;
        }
    }
    initDirectFactoryBase(selfAddr, workScale, workAdd, 0x1030c928u, 0x1030bfd8u);
    initActorParamResourceFields(selfAddr + 0x58u);
    return guestToHostU8(selfAddr);
}

u8* createActorParamResource(u8* factory, u8* heap, u32 alignment) {
    (void)factory;
    const u32 resHeap = guestCall<u32>(0x037d36f8u, guestAddrOf(heap));
    u32 oldHeap = 1u;
    if (resHeap != 0u) {
        oldHeap = guestCall<u32>(kSetActiveHeapAddr, readGuestU32(kGlobalHeapMgrPtrAddr), resHeap);
    }

    botw::GuestLocal<be<u32>> nothrowTag(0u);
    const u32 objAddr = guestCall<u32>(kOperatorNewNothrowHeapAddr, 0x344u, resHeap, alignment,
                                       guestAddrOf(nothrowTag.ptr()));
    u32 retAddr = 0u;
    if (objAddr != 0u) {
        initActorParamResourceFields(objAddr);
        retAddr = objAddr + 0x220u;
    }

    if (oldHeap != 1u) {
        guestCall<void>(kSetActiveHeapAddr, readGuestU32(kGlobalHeapMgrPtrAddr), oldHeap);
    }
    return guestToHostU8(retAddr);
}

u8* constructAIScheduleFactory(u8* factory, u32 workAdd, f32 workScale) {
    u32 selfAddr = guestAddrOf(factory);
    if (selfAddr == 0u) {
        selfAddr = guestCall<u32>(kOperatorNewAddr, 0x3b4u);
        if (selfAddr == 0u) {
            return nullptr;
        }
    }
    initDirectFactoryBase(selfAddr, workScale, workAdd, 0x1030cce8u, 0x1030c098u);
    const u32 resAddr = selfAddr + 0x58u;
    initEmbeddedParamIOResource(resAddr, 0x1030c164u, 0x102f1cb0u, 0x102f1d48u, 0x102f1d58u,
                                0x102f1d68u);

    for (u32 i = 0u; i < 7u; ++i) {
        const u32 objAddr = resAddr + 0x240u + i * 0x1cu;
        guestCall<void>(kIParamObjCtorAddr, objAddr);
        writeGuestU32(objAddr + 0x18u, 0x1030c5c0u);
    }

    const u32 tailAddr = resAddr + 0x304u;
    writeGuestU32(tailAddr + 0x04u, 0u);
    writeGuestU32(tailAddr + 0x00u, 0u);
    writeGuestU32(tailAddr + 0x0cu, 0u);
    writeGuestU32(tailAddr + 0x08u, 0u);

    guestCall<void>(kParamBaseCtorAddr, tailAddr + 0x10u);
    writeGuestU32(tailAddr + 0x18u, 0x1030c2c8u);

    guestCall<void>(kParamBaseCtorAddr, tailAddr + 0x20u);
    writeGuestU32(tailAddr + 0x30u, kSafeStringVtblAddr);
    writeGuestU32(tailAddr + 0x28u, 0x1030c478u);
    writeGuestU32(tailAddr + 0x2cu, kNullCharAddr);

    guestCall<void>(kParamBaseCtorAddr, tailAddr + 0x34u);
    writeGuestU32(tailAddr + 0x44u, kSafeStringVtblAddr);
    writeGuestU32(tailAddr + 0x3cu, 0x1030c478u);
    writeGuestU32(tailAddr + 0x40u, kNullCharAddr);

    writeGuestU32(tailAddr + 0x4cu, 0u);
    writeGuestU32(tailAddr + 0x48u, 0u);
    writeGuestU32(tailAddr + 0x54u, 0u);
    writeGuestU32(tailAddr + 0x50u, 0u);
    return guestToHostU8(selfAddr);
}

u8* constructRagdollConfigListFactory(u8* factory, u32 workAdd, f32 workScale) {
    u32 selfAddr = guestAddrOf(factory);
    if (selfAddr == 0u) {
        selfAddr = guestCall<u32>(kOperatorNewAddr, 0x324u);
        if (selfAddr == 0u) {
            return nullptr;
        }
    }
    initDirectFactoryBase(selfAddr, workScale, workAdd, 0x1030cc48u, 0x1030c078u);
    const u32 resAddr = selfAddr + 0x58u;
    initEmbeddedParamIOResource(resAddr, 0x1030bc7cu, 0x1033db04u, 0x1033db9cu, 0x1033dbacu,
                                0x1033dbbcu);

    guestCall<void>(kIParamObjCtorAddr, resAddr + 0x240u);
    writeGuestU32(resAddr + 0x258u, 0x1030c5c0u);

    static constexpr std::array<u32, 7> kParamVtbls = {{
        0x1030c1a8u,
        0x1030c1a8u,
        0x1030c238u,
        0x1030c1a8u,
        0x1030c2c8u,
        0x1030c1a8u,
        0x1030c1a8u,
    }};
    for (u32 i = 0u; i < 7u; ++i) {
        const u32 paramAddr = resAddr + 0x25cu + i * 0x10u;
        guestCall<void>(kParamBaseCtorAddr, paramAddr);
        writeGuestU32(paramAddr + 0x08u, kParamVtbls[i]);
    }
    return guestToHostU8(selfAddr);
}

BOTW_EXPORT(0x0371f068, &initAIControllerActions);
BOTW_EXPORT(0x03724fd0, &constructActorParamFactory);
BOTW_EXPORT(0x03725620, &createActorParamResource);
BOTW_EXPORT(0x0372c614, &constructAIScheduleFactory);
BOTW_EXPORT(0x0372b9c0, &constructRagdollConfigListFactory);

} // namespace ksys::act
