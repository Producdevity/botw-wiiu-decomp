#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace {

constexpr u32 kUnit037b2e5cOperatorNewAddr = 0x0308e578u;
constexpr u32 kUnit037b2e5cActionHandleMsgAddr = 0x030eacacu;
constexpr u32 kUnit037b2e5cCheckPosInAreaAddr = 0x030f5258u;
constexpr u32 kUnit037b2e5cCheckVisSphereAddr = 0x030fc2f4u;
constexpr u32 kUnit037b2e5cNotifyPauseReqAddr = 0x03127450u;
constexpr u32 kUnit037b2e5cInitActorSubAAddr = 0x0312a644u;
constexpr u32 kUnit037b2e5cInitActorSubBAddr = 0x03127630u;
constexpr u32 kUnit037b2e5cUpdateModelLinkAddr = 0x03124f38u;
constexpr u32 kUnit037b2e5cGetActorDistAAddr = 0x03137f38u;
constexpr u32 kUnit037b2e5cCheckVerticalRangeAddr = 0x0313a788u;
constexpr u32 kUnit037b2e5cCheckInCullRegionAddr = 0x03150f28u;
constexpr u32 kUnit037b2e5cReturnZeroFlagAddr = 0x0315e19cu;
constexpr u32 kUnit037b2e5cNotifyStateModelAddr = 0x03160aacu;
constexpr u32 kUnit037b2e5cPauseComponentEnableAddr = 0x03171e44u;
constexpr u32 kUnit037b2e5cPauseComponentDisableAddr = 0x03171e9cu;
constexpr u32 kUnit037b2e5cModelApplyValAAddr = 0x03188cf8u;
constexpr u32 kUnit037b2e5cModelApplyValBAddr = 0x03189668u;
constexpr u32 kUnit037b2e5cModelApplyStrAddr = 0x03189678u;
constexpr u32 kUnit037b2e5cUpdateResHandleAddr = 0x0318d6b8u;
constexpr u32 kUnit037b2e5cCheckSub448Addr = 0x032a245cu;
constexpr u32 kUnit037b2e5cNotifyTimerZeroAddr = 0x0336d57cu;
constexpr u32 kUnit037b2e5cCheckActorTagAddr = 0x03394870u;
constexpr u32 kUnit037b2e5cCheckMsg7BlockedAddr = 0x03396334u;
constexpr u32 kUnit037b2e5cSetPostEffectValAddr = 0x033edb0cu;
constexpr u32 kUnit037b2e5cSetPostEffectFlagAddr = 0x033edbdcu;
constexpr u32 kUnit037b2e5cInitActorSubDAddr = 0x03420860u;
constexpr u32 kUnit037b2e5cSyncAttachExAddr = 0x0343dcc0u;
constexpr u32 kUnit037b2e5cSyncAttachAddr = 0x0343e088u;
constexpr u32 kUnit037b2e5cCheckRiderValidAddr = 0x0344a570u;
constexpr u32 kUnit037b2e5cGetRiderKindPtrAddr = 0x0344bf90u;
constexpr u32 kUnit037b2e5cSetSubF4FlagAddr = 0x0348ea00u;
constexpr u32 kUnit037b2e5cSetPhysicsStateAddr = 0x034c07e4u;
constexpr u32 kUnit037b2e5cInitActorSubCAddr = 0x036266f0u;
constexpr u32 kUnit037b2e5cCheckSpatialFlagAddr = 0x036359bcu;
constexpr u32 kUnit037b2e5cQueryStateTypedAddr = 0x0370f4fcu;
constexpr u32 kUnit037b2e5cQueryStateEventsAddr = 0x0370f9bcu;
constexpr u32 kUnit037b2e5cUpdateStateObjPreAddr = 0x03711054u;
constexpr u32 kUnit037b2e5cUpdateStateObjPostAddr = 0x03711274u;
constexpr u32 kUnit037b2e5cCheckStateAttachAddr = 0x03712d8cu;
constexpr u32 kUnit037b2e5cActorBaseCtorAddr = 0x03789cb0u;
constexpr u32 kUnit037b2e5cHandleMsgFAddr = 0x0378a374u;
constexpr u32 kUnit037b2e5cComponentCtorAddr = 0x0378bf64u;
constexpr u32 kUnit037b2e5cBaseProcLinkCtorAddr = 0x0378dca0u;
constexpr u32 kUnit037b2e5cLookupActorAddr = 0x0378fa28u;
constexpr u32 kUnit037b2e5cCheckMsg3CondAddr = 0x03796628u;
constexpr u32 kUnit037b2e5cGetActorRiderAddr = 0x037966a8u;
constexpr u32 kUnit037b2e5cRefreshPhysicsAddr = 0x037966bcu;
constexpr u32 kUnit037b2e5cSetActorFlag12Addr = 0x037968c8u;
constexpr u32 kUnit037b2e5cHandleMsgEAddr = 0x037970d4u;
constexpr u32 kUnit037b2e5cDispatchCoreMsgAddr = 0x0379760cu;
constexpr u32 kUnit037b2e5cHandleMsg12Addr = 0x03797698u;
constexpr u32 kUnit037b2e5cHandleMsg13TargetAddr = 0x0379770cu;
constexpr u32 kUnit037b2e5cHasActorFlagAddr = 0x03797790u;
constexpr u32 kUnit037b2e5cSetActorPauseMaskedAddr = 0x037977dcu;
constexpr u32 kUnit037b2e5cRaiseActorEventAddr = 0x037978e4u;
constexpr u32 kUnit037b2e5cSetActorModeAddr = 0x03797a04u;
constexpr u32 kUnit037b2e5cGetActorStateObjAddr = 0x03798754u;
constexpr u32 kUnit037b2e5cHasFlag8Addr = 0x03798bfcu;
constexpr u32 kUnit037b2e5cCheckDistFlagAddr = 0x0379a228u;
constexpr u32 kUnit037b2e5cCheckFarModeFlagAddr = 0x0379b9e8u;
constexpr u32 kUnit037b2e5cCheckSpecialCullAddr = 0x0379c138u;
constexpr u32 kUnit037b2e5cSetActorFlagAddr = 0x0379c1b4u;
constexpr u32 kUnit037b2e5cApplyEventAAddr = 0x037a44f8u;
constexpr u32 kUnit037b2e5cApplyEventBAddr = 0x037a48f8u;
constexpr u32 kUnit037b2e5cUpdatePostAnimAddr = 0x037a4cccu;
constexpr u32 kUnit037b2e5cGetActorResNodeAddr = 0x037a4ed8u;
constexpr u32 kUnit037b2e5cUpdateActorTailAddr = 0x037a4f04u;
constexpr u32 kUnit037b2e5cGetActorDistBAddr = 0x037c692cu;
constexpr u32 kUnit037b2e5cGetActorDistCAddr = 0x037c6964u;
constexpr u32 kUnit037b2e5cReadGlobalFlag40Addr = 0x037ffec8u;
constexpr u32 kUnit037b2e5cSubmitActorMetricAddr = 0x0383eb84u;
constexpr u32 kUnit037b2e5cInitActorSubEAddr = 0x03840420u;
constexpr u32 kUnit037b2e5cUpdateCullDistsAddr = 0x03858aa4u;
constexpr u32 kUnit037b2e5cUpdateSub44CAddr = 0x038a02bcu;
constexpr u32 kUnit037b2e5cCheckModelStateAddr = 0x03985afcu;
constexpr u32 kUnit037b2e5cSetModelFloatAddr = 0x03985cc0u;
constexpr u32 kUnit037b2e5cConstructArrayAddr = 0x0420cbd8u;
constexpr u32 kUnit037b2e5cDestroyArrayAddr = 0x0420cd64u;
constexpr u32 kUnit037b2e5cZeroMemoryAddr = 0x04211384u;
constexpr u32 kUnit037b2e5cGetCoreIdAddr = 0x04005070u;

constexpr u32 kUnit037b2e5cArrayCtor36CAddr = 0x037b37acu;
constexpr u32 kUnit037b2e5cEventElemCtorAddr = 0x037b4fe0u;
constexpr u32 kUnit037b2e5cEventElemDtorAddr = 0x037b5050u;

constexpr u32 kUnit037b2e5cCompFn0AAddr = 0x037a5db0u;
constexpr u32 kUnit037b2e5cCompFn0BAddr = 0x037a7d3cu;
constexpr u32 kUnit037b2e5cCompFn1AAddr = 0x037a6ec4u;
constexpr u32 kUnit037b2e5cCompFn1BAddr = 0x037a7cb8u;
constexpr u32 kUnit037b2e5cCompFn2AAddr = 0x037a7438u;
constexpr u32 kUnit037b2e5cCompFn2BAddr = 0x037a7e30u;
constexpr u32 kUnit037b2e5cCompFn3AAddr = 0x037a7c00u;

constexpr u32 kUnit037b2e5cSafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit037b2e5cNullCharAddr = 0x10263a00u;
constexpr u32 kUnit037b2e5cStateKey19Addr = 0x10319f40u;
constexpr u32 kUnit037b2e5cStateKey4AAddr = 0x10319f38u;
constexpr u32 kUnit037b2e5cStateAttachKeyAddr = 0x10319f20u;
constexpr u32 kUnit037b2e5cCallbackSlotVtblAddr = 0x10319f88u;
constexpr u32 kUnit037b2e5cIfaceVtblAAddr = 0x1031a170u;
constexpr u32 kUnit037b2e5cIfaceVtblBAddr = 0x1031a188u;
constexpr u32 kUnit037b2e5cActorTypeDescAddr = 0x1031a268u;
constexpr u32 kUnit037b2e5cCompVtblDualAddr = 0x1031a278u;
constexpr u32 kUnit037b2e5cCompVtblSingleAddr = 0x1031a300u;
constexpr u32 kUnit037b2e5cCompSlotVtblAddr = 0x1031a3a0u;
constexpr u32 kUnit037b2e5cFloatZeroAddr = 0x1031a78cu;
constexpr u32 kUnit037b2e5cFloatOneAddr = 0x1031a790u;
constexpr u32 kUnit037b2e5cFloatNegOneAddr = 0x1031a794u;
constexpr u32 kUnit037b2e5cPostEffectMinAddr = 0x1031a824u;
constexpr u32 kUnit037b2e5cCullScaleMultAddr = 0x1031a86cu;
constexpr u32 kUnit037b2e5cFarDistThreshAddr = 0x1031a870u;
constexpr u32 kUnit037b2e5cVerticalThreshAddr = 0x1031a874u;
constexpr u32 kUnit037b2e5cSuffixStrAddr = 0x1031a878u;
constexpr u32 kUnit037b2e5cActorVtblMainAddr = 0x1031aed8u;
constexpr u32 kUnit037b2e5cActorVtblSubCAddr = 0x1031aee8u;
constexpr u32 kUnit037b2e5cActorVtblSubBAddr = 0x1031af00u;
constexpr u32 kUnit037b2e5cActorVtblSubAAddr = 0x1031af18u;
constexpr u32 kUnit037b2e5cSub454VtblAddr = 0x10327f98u;

constexpr u32 kUnit037b2e5cFilterObjGlobalAddr = 0x1046ca64u;
constexpr u32 kUnit037b2e5cHeightMarginGlobalAddr = 0x1046ca68u;
constexpr u32 kUnit037b2e5cActorWorldMgrGlobalAddr = 0x1046cd00u;
constexpr u32 kUnit037b2e5cTimerMgrGlobalAddr = 0x1046dd70u;
constexpr u32 kUnit037b2e5cPostEffectMgrGlobalAddr = 0x1046f37cu;
constexpr u32 kUnit037b2e5cAttachMgrGlobalAddr = 0x1046f694u;
constexpr u32 kUnit037b2e5cSpatialMgrGlobalAddr = 0x1047be88u;
constexpr u32 kUnit037b2e5cActorLookupMgrGlobalAddr = 0x1047c244u;
constexpr u32 kUnit037b2e5cFrameDeltaMgrGlobalAddr = 0x1047c258u;
constexpr u32 kUnit037b2e5cCompSlot0GlobalAddr = 0x1047c2a0u;
constexpr u32 kUnit037b2e5cCompSlot1GlobalAddr = 0x1047c2a4u;
constexpr u32 kUnit037b2e5cCompSlot2GlobalAddr = 0x1047c2a8u;
constexpr u32 kUnit037b2e5cCompSlot3GlobalAddr = 0x1047c2acu;
constexpr u32 kUnit037b2e5cCullProfilerGlobalAddr = 0x1047c2b8u;
constexpr u32 kUnit037b2e5cActorCfgGlobalAddr = 0x1047c318u;
constexpr u32 kUnit037b2e5cGlobalFlag40ObjAddr = 0x1047c3d8u;
constexpr u32 kUnit037b2e5cMetricMgrGlobalAddr = 0x1047c728u;
constexpr u32 kUnit037b2e5cActorTypeGuardAddr = 0x10485cd8u;
constexpr u32 kUnit037b2e5cActorTypeInfoAddr = 0x10485cdcu;
constexpr u32 kUnit037b2e5cIdentityMtx34Addr = 0x10549864u;
constexpr u32 kUnit037b2e5cZeroVec3Addr = 0x10549dd0u;
constexpr u32 kUnit037b2e5cCoreSlotTableAddr = 0x1054aba0u;

constexpr s32 kUnit037b2e5cMaxSafeStringLen = 0x80000;
constexpr u32 kUnit037b2e5cMaxTableEntries = 6000u;
constexpr u32 kUnit037b2e5cActorStructSize = 0x53cu;

struct Unit037b2e5cSafeString {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(Unit037b2e5cSafeString, 0x08);
BOTW_CHECK_OFFSET(Unit037b2e5cSafeString, vtbl, 0x04);

struct Unit037b2e5cObjArray16 {
    std::array<u8, 0x100> items;
    botw::be<s32> count;
};
BOTW_CHECK_SIZE(Unit037b2e5cObjArray16, 0x104);
BOTW_CHECK_OFFSET(Unit037b2e5cObjArray16, count, 0x100);

struct Unit037b2e5cVec3Raw {
    botw::be<u32> x;
    botw::be<u32> y;
    botw::be<u32> z;
};
BOTW_CHECK_SIZE(Unit037b2e5cVec3Raw, 0x0c);

struct Unit037b2e5cHandlePair {
    botw::be<u32> handle;
    botw::be<u32> reserved;
};
BOTW_CHECK_SIZE(Unit037b2e5cHandlePair, 0x08);

[[maybe_unused]] inline u32 readUnit037b2e5cGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8 readUnit037b2e5cGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readUnit037b2e5cGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readUnit037b2e5cGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* unit037b2e5cGuestAddrToPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 unit037b2e5cToGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8* unit037b2e5cAddOffset(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

[[maybe_unused]] inline u32 readUnit037b2e5cU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readUnit037b2e5cS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline u16 readUnit037b2e5cU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline u8 readUnit037b2e5cU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline f32 readUnit037b2e5cF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readUnit037b2e5cPtr(const u8* ptr) {
    return *reinterpret_cast<const botw::gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeUnit037b2e5cU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeUnit037b2e5cU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeUnit037b2e5cU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeUnit037b2e5cF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeUnit037b2e5cPtr(u8* ptr, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(ptr) = val;
}

template <typename... Args>
[[maybe_unused]] inline u32 callUnit037b2e5cU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args>
[[maybe_unused]] inline f32 callUnit037b2e5cF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args>
[[maybe_unused]] inline u8* callUnit037b2e5cPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args>
[[maybe_unused]] inline void callUnit037b2e5cVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallUnit037b2e5c(u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readUnit037b2e5cU32(obj + vptrOff);
    const u32 fnAddr = readUnit037b2e5cGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, obj, std::forward<Args>(args)...);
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

[[maybe_unused]] inline u8* unit037b2e5cPlacementOrNew(u8* base, u32 offset, u32 allocSize) {
    if (unit037b2e5cToGuestAddr(base) + offset == 0u) {
        return callUnit037b2e5cPtr(kUnit037b2e5cOperatorNewAddr, allocSize);
    }
    return unit037b2e5cAddOffset(base, offset);
}

[[maybe_unused]] inline void unit037b2e5cInitVec3Raw(u8* base, u32 offset, u32 valRaw) {
    u8* slot = unit037b2e5cPlacementOrNew(base, offset, 0x0cu);
    if (slot == nullptr) {
        return;
    }
    u8* dst = unit037b2e5cPlacementOrNew(slot, 0u, 0x0cu);
    if (dst != nullptr) {
        writeUnit037b2e5cU32(dst + 0x04u, valRaw);
        writeUnit037b2e5cU32(dst + 0x00u, valRaw);
        writeUnit037b2e5cU32(dst + 0x08u, valRaw);
    }
}

[[maybe_unused]] inline void unit037b2e5cInitCallbackSlot(u8* slot, u8* owner, u32 fnAddr) {
    u8* dst = unit037b2e5cPlacementOrNew(slot, 0u, 0x10u);
    if (dst != nullptr) {
        writeUnit037b2e5cU32(dst + 0x00u, kUnit037b2e5cCallbackSlotVtblAddr);
        writeUnit037b2e5cPtr(dst + 0x04u, owner);
        writeUnit037b2e5cU16(dst + 0x08u, 0u);
        writeUnit037b2e5cU16(dst + 0x0au, 0xffffu);
        writeUnit037b2e5cU32(dst + 0x0cu, fnAddr);
    }
    writeUnit037b2e5cU32(slot + 0x00u, kUnit037b2e5cCompSlotVtblAddr);
}

[[maybe_unused]] inline s32 unit037b2e5cCalcSafeStrLen(const u8* str, u8 nul) {
    if (str[0] == nul) {
        return 0;
    }
    s32 len = 0;
    do {
        ++len;
        if (len > kUnit037b2e5cMaxSafeStringLen) {
            return 0;
        }
    } while (str[len] != nul);
    return len;
}

[[maybe_unused]] inline s32 unit037b2e5cFindSubstringObj(Unit037b2e5cSafeString* haystack,
                                                         u8* needleObj, u8 nul) {
    vcallUnit037b2e5c<void>(reinterpret_cast<u8*>(haystack), 0x04u, 0x1cu);
    const u8* hayBase = readUnit037b2e5cPtr(reinterpret_cast<const u8*>(haystack));
    const s32 lenHay = unit037b2e5cCalcSafeStrLen(hayBase, nul);

    vcallUnit037b2e5c<void>(needleObj, 0x04u, 0x1cu);
    const u8* needleBase = readUnit037b2e5cPtr(needleObj);
    const s32 lenNeedle = unit037b2e5cCalcSafeStrLen(needleBase, nul);

    const s32 limit = lenHay - lenNeedle;
    if (limit < 0) {
        return -1;
    }

    const u32 hayBaseAddr = unit037b2e5cToGuestAddr(hayBase);
    for (s32 pos = 0; pos <= limit; ++pos) {
        botw::GuestLocal<Unit037b2e5cSafeString> candidate;
        candidate->cstr = unit037b2e5cGuestAddrToPtr(hayBaseAddr + static_cast<u32>(pos));
        candidate->vtbl = kUnit037b2e5cSafeStringVtblAddr;

        callUnit037b2e5cVoid(readUnit037b2e5cGuestU32(kUnit037b2e5cSafeStringVtblAddr + 0x1cu),
                             reinterpret_cast<u8*>(candidate.ptr()));
        vcallUnit037b2e5c<void>(reinterpret_cast<u8*>(candidate.ptr()), 0x04u, 0x1cu);
        const u8* candPtr = readUnit037b2e5cPtr(reinterpret_cast<const u8*>(candidate.ptr()));

        vcallUnit037b2e5c<void>(needleObj, 0x04u, 0x1cu);
        const u8* curNeedle = readUnit037b2e5cPtr(needleObj);

        if (candPtr == curNeedle || lenNeedle <= 0) {
            return pos;
        }
        bool matched = true;
        for (s32 k = 0; k < lenNeedle; ++k) {
            const u8 ch = candPtr[k];
            if (ch != curNeedle[k]) {
                matched = false;
                break;
            }
            if (ch == nul) {
                return pos;
            }
        }
        if (matched) {
            return pos;
        }
    }
    return -1;
}

[[maybe_unused]] inline u8* unit037b2e5cGetTableEntry(u8* tableBase, u16 idx) {
    u8* entry = tableBase + 0x2d0u;
    if (static_cast<u32>(idx) < kUnit037b2e5cMaxTableEntries) {
        entry += static_cast<u32>(idx) * 0x124u;
    }
    return entry;
}

[[maybe_unused]] inline u8* unit037b2e5cGetFirstSubModel(u8* actor) {
    u8* model = readUnit037b2e5cPtr(actor + 0x330u);
    u8* slot = nullptr;
    if (readUnit037b2e5cU32(model + 0x1cu) != 0u) {
        slot = readUnit037b2e5cPtr(readUnit037b2e5cPtr(model + 0x24u));
    }
    return readUnit037b2e5cPtr(slot);
}

[[maybe_unused]] inline f32 unit037b2e5cReadFrameDelta() {
    u8* mgr = readUnit037b2e5cGuestPtr(kUnit037b2e5cFrameDeltaMgrGlobalAddr);
    const u32 coreId = callUnit037b2e5cU32(kUnit037b2e5cGetCoreIdAddr);
    const u32 slot = readUnit037b2e5cGuestU32(kUnit037b2e5cCoreSlotTableAddr + coreId * 4u);
    u8* slotPtr = mgr + 0xc0u;
    if (slot < 3u) {
        slotPtr += slot * 4u;
    }
    return readUnit037b2e5cF32(readUnit037b2e5cPtr(slotPtr));
}

[[maybe_unused]] inline void unit037b2e5cCopyKey8(u8* dst, u32 srcGuestAddr) {
    writeUnit037b2e5cU32(dst + 0x00u, readUnit037b2e5cGuestU32(srcGuestAddr));
    writeUnit037b2e5cU32(dst + 0x04u, readUnit037b2e5cGuestU32(srcGuestAddr + 4u));
}

[[maybe_unused]] inline void unit037b2e5cCopyIdentityMtx(u8* dst) {
    for (u32 i = 0u; i < 12u; ++i) {
        writeUnit037b2e5cU32(dst + i * 4u,
                             readUnit037b2e5cGuestU32(kUnit037b2e5cIdentityMtx34Addr + i * 4u));
    }
}

[[maybe_unused]] inline void unit037b2e5cAssignCompSlot(u8* table, u32 globalAddr, u8* compObj) {
    const u32 slotIdx = readUnit037b2e5cGuestU32(globalAddr);
    u8* slotPtr = table + (slotIdx < 7u ? slotIdx * 4u : 0u);
    writeUnit037b2e5cPtr(slotPtr, compObj);
}

[[maybe_unused]] inline f32 unit037b2e5cCalcHorizDistSq(f32 posX, f32 posZ, const u8* centerPos) {
    const f32 dz = posZ - readUnit037b2e5cF32(centerPos + 0x08u);
    const f32 dx = posX - readUnit037b2e5cF32(centerPos + 0x00u);
    return std::fmaf(dx, dx, dz * dz);
}

} // namespace
#endif

namespace ksys {

u8* constructActor03795650(u8* self, u8* createArg) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)createArg;
    return nullptr;
#else
    if (self == nullptr) {
        self = callUnit037b2e5cPtr(kUnit037b2e5cOperatorNewAddr, kUnit037b2e5cActorStructSize);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callUnit037b2e5cVoid(kUnit037b2e5cActorBaseCtorAddr, self, createArg);

    u8* ifacePtr = unit037b2e5cPlacementOrNew(self, 0xecu, 0x08u);
    if (ifacePtr != nullptr) {
        writeUnit037b2e5cU32(ifacePtr + 0x00u, kUnit037b2e5cIfaceVtblAAddr);
        writeUnit037b2e5cU32(ifacePtr + 0x04u, kUnit037b2e5cIfaceVtblBAddr);
    }

    writeUnit037b2e5cU32(self + 0xe8u, kUnit037b2e5cActorVtblSubAAddr);
    writeUnit037b2e5cU32(self + 0x00u, kUnit037b2e5cActorVtblMainAddr);
    writeUnit037b2e5cU32(self + 0xf0u, kUnit037b2e5cActorVtblSubCAddr);
    writeUnit037b2e5cU32(self + 0xecu, kUnit037b2e5cActorVtblSubBAddr);

    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0xf4u, 0x04u)) {
        writeUnit037b2e5cU32(slot, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0xf8u, 0x04u)) {
        writeUnit037b2e5cU32(slot, 0u);
    }
    writeUnit037b2e5cU32(self + 0xfcu, 0u);
    writeUnit037b2e5cU32(self + 0x100u, 0u);
    writeUnit037b2e5cU32(self + 0x10cu, 3u);

    u8* comp0 = unit037b2e5cPlacementOrNew(self, 0x110u, 0x38u);
    if (comp0 != nullptr) {
        callUnit037b2e5cVoid(kUnit037b2e5cComponentCtorAddr, comp0, self);
        writeUnit037b2e5cU32(comp0 + 0x14u, kUnit037b2e5cCompVtblDualAddr);
        unit037b2e5cInitCallbackSlot(comp0 + 0x18u, self, kUnit037b2e5cCompFn0AAddr);
        unit037b2e5cInitCallbackSlot(comp0 + 0x28u, self, kUnit037b2e5cCompFn0BAddr);
    }

    u8* comp1 = unit037b2e5cPlacementOrNew(self, 0x148u, 0x38u);
    if (comp1 != nullptr) {
        callUnit037b2e5cVoid(kUnit037b2e5cComponentCtorAddr, comp1, self);
        writeUnit037b2e5cU32(comp1 + 0x14u, kUnit037b2e5cCompVtblDualAddr);
        unit037b2e5cInitCallbackSlot(comp1 + 0x18u, self, kUnit037b2e5cCompFn1AAddr);
        unit037b2e5cInitCallbackSlot(comp1 + 0x28u, self, kUnit037b2e5cCompFn1BAddr);
    }

    u8* comp2 = unit037b2e5cPlacementOrNew(self, 0x180u, 0x38u);
    if (comp2 != nullptr) {
        callUnit037b2e5cVoid(kUnit037b2e5cComponentCtorAddr, comp2, self);
        writeUnit037b2e5cU32(comp2 + 0x14u, kUnit037b2e5cCompVtblDualAddr);
        unit037b2e5cInitCallbackSlot(comp2 + 0x18u, self, kUnit037b2e5cCompFn2AAddr);
        unit037b2e5cInitCallbackSlot(comp2 + 0x28u, self, kUnit037b2e5cCompFn2BAddr);
    }

    u8* comp3 = unit037b2e5cPlacementOrNew(self, 0x1b8u, 0x28u);
    if (comp3 != nullptr) {
        callUnit037b2e5cVoid(kUnit037b2e5cComponentCtorAddr, comp3, self);
        writeUnit037b2e5cU32(comp3 + 0x14u, kUnit037b2e5cCompVtblSingleAddr);
        unit037b2e5cInitCallbackSlot(comp3 + 0x18u, self, kUnit037b2e5cCompFn3AAddr);
    }

    for (u32 off = 0x1e0u; off <= 0x1f4u; off += 4u) {
        writeUnit037b2e5cU32(self + off, 0u);
    }
    unit037b2e5cCopyIdentityMtx(self + 0x1f8u);
    writeUnit037b2e5cU32(self + 0x228u, 0u);
    unit037b2e5cCopyIdentityMtx(self + 0x22cu);

    const u32 zeroRaw = readUnit037b2e5cGuestU32(kUnit037b2e5cFloatZeroAddr);
    const u32 oneRaw = readUnit037b2e5cGuestU32(kUnit037b2e5cFloatOneAddr);
    const u32 negOneRaw = readUnit037b2e5cGuestU32(kUnit037b2e5cFloatNegOneAddr);

    unit037b2e5cInitVec3Raw(self, 0x25cu, zeroRaw);
    unit037b2e5cInitVec3Raw(self, 0x268u, zeroRaw);
    unit037b2e5cInitVec3Raw(self, 0x274u, oneRaw);
    writeUnit037b2e5cU32(self + 0x284u, negOneRaw);
    writeUnit037b2e5cU32(self + 0x288u, negOneRaw);
    unit037b2e5cInitVec3Raw(self, 0x28cu, zeroRaw);
    unit037b2e5cInitVec3Raw(self, 0x298u, zeroRaw);
    unit037b2e5cInitVec3Raw(self, 0x2a4u, zeroRaw);
    unit037b2e5cInitVec3Raw(self, 0x2b0u, zeroRaw);
    unit037b2e5cInitVec3Raw(self, 0x2bcu, zeroRaw);
    unit037b2e5cInitVec3Raw(self, 0x2c8u, zeroRaw);
    static_cast<void>(unit037b2e5cPlacementOrNew(self, 0x2d4u, 0x0cu));
    unit037b2e5cInitVec3Raw(self, 0x2e0u, zeroRaw);
    writeUnit037b2e5cU32(self + 0x2ecu, zeroRaw);
    writeUnit037b2e5cU32(self + 0x2f0u, zeroRaw);

    for (u32 off = 0x2f4u; off <= 0x30eu; off += 2u) {
        writeUnit037b2e5cU16(self + off, 0xffffu);
    }

    unit037b2e5cInitVec3Raw(self, 0x310u, zeroRaw);
    unit037b2e5cInitVec3Raw(self, 0x31cu, zeroRaw);
    writeUnit037b2e5cU32(self + 0x328u, 0u);
    writeUnit037b2e5cU32(self + 0x32cu, 0u);
    writeUnit037b2e5cU32(self + 0x330u, 0u);
    writeUnit037b2e5cU32(self + 0x334u, oneRaw);
    writeUnit037b2e5cU32(self + 0x338u, zeroRaw);
    writeUnit037b2e5cU32(self + 0x33cu, oneRaw);
    writeUnit037b2e5cU32(self + 0x340u, zeroRaw);
    writeUnit037b2e5cU32(self + 0x344u, zeroRaw);
    writeUnit037b2e5cU32(self + 0x348u, zeroRaw);

    const u32 zVecX = readUnit037b2e5cGuestU32(kUnit037b2e5cZeroVec3Addr + 0x00u);
    const u32 zVecY = readUnit037b2e5cGuestU32(kUnit037b2e5cZeroVec3Addr + 0x04u);
    const u32 zVecZ = readUnit037b2e5cGuestU32(kUnit037b2e5cZeroVec3Addr + 0x08u);
    if (u8* pairVec = unit037b2e5cPlacementOrNew(self, 0x34cu, 0x18u)) {
        writeUnit037b2e5cU32(pairVec + 0x00u, zVecX);
        writeUnit037b2e5cU32(pairVec + 0x04u, zVecY);
        writeUnit037b2e5cU32(pairVec + 0x08u, zVecZ);
        writeUnit037b2e5cU32(pairVec + 0x0cu, zVecX);
        writeUnit037b2e5cU32(pairVec + 0x10u, zVecY);
        writeUnit037b2e5cU32(pairVec + 0x14u, zVecZ);
    }

    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x364u, 0x04u)) {
        writeUnit037b2e5cU32(slot, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x368u, 0x04u)) {
        writeUnit037b2e5cU32(slot, 0u);
    }

    callUnit037b2e5cVoid(kUnit037b2e5cZeroMemoryAddr, self + 0x36cu, 8u);
    callUnit037b2e5cVoid(kUnit037b2e5cConstructArrayAddr, self + 0x36cu, 2u, 4u,
                         kUnit037b2e5cArrayCtor36CAddr);
    callUnit037b2e5cVoid(kUnit037b2e5cInitActorSubAAddr, self + 0x374u, self);

    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x384u, 0x01u)) {
        writeUnit037b2e5cU8(slot, 0u);
    }
    for (u32 off = 0x388u; off <= 0x3a0u; off += 4u) {
        writeUnit037b2e5cU32(self + off, 0u);
    }
    callUnit037b2e5cVoid(kUnit037b2e5cInitActorSubBAddr, self + 0x3a4u);
    for (u32 off = 0x3b0u; off <= 0x3d0u; off += 4u) {
        writeUnit037b2e5cU32(self + off, 0u);
    }
    callUnit037b2e5cVoid(kUnit037b2e5cInitActorSubCAddr, self + 0x3d4u, self + 0xecu, self);
    writeUnit037b2e5cU32(self + 0x404u, 0u);
    writeUnit037b2e5cU32(self + 0x408u, 0u);
    callUnit037b2e5cVoid(kUnit037b2e5cInitActorSubDAddr, self + 0x40cu);
    writeUnit037b2e5cU32(self + 0x414u, 0u);

    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x418u, 0x08u)) {
        writeUnit037b2e5cU32(slot + 0x00u, 0u);
        writeUnit037b2e5cU32(slot + 0x04u, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x420u, 0x08u)) {
        writeUnit037b2e5cU32(slot + 0x00u, 0u);
        writeUnit037b2e5cU32(slot + 0x04u, 0u);
    }

    for (u32 off = 0x428u; off <= 0x42cu; ++off) {
        writeUnit037b2e5cU8(self + off, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x42du, 0x01u)) {
        writeUnit037b2e5cU8(slot, 0u);
    }
    writeUnit037b2e5cU8(self + 0x42eu, 0xffu);
    for (u32 off = 0x42fu; off <= 0x436u; ++off) {
        writeUnit037b2e5cU8(self + off, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x437u, 0x01u)) {
        writeUnit037b2e5cU8(slot, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x438u, 0x01u)) {
        writeUnit037b2e5cU8(slot, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x439u, 0x01u)) {
        writeUnit037b2e5cU8(slot, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x43cu, 0x04u)) {
        writeUnit037b2e5cU32(slot, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x440u, 0x04u)) {
        writeUnit037b2e5cU32(slot, 0u);
    }
    for (u32 off = 0x444u; off <= 0x450u; off += 4u) {
        writeUnit037b2e5cU32(self + off, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x454u, 0x08u)) {
        writeUnit037b2e5cU32(slot + 0x00u, kUnit037b2e5cSub454VtblAddr);
        writeUnit037b2e5cPtr(slot + 0x04u, self);
    }

    writeUnit037b2e5cU32(self + 0x45cu, zeroRaw);
    writeUnit037b2e5cU32(self + 0x460u, 0u);
    writeUnit037b2e5cU32(self + 0x464u, zeroRaw);
    writeUnit037b2e5cU32(self + 0x468u, zeroRaw);
    writeUnit037b2e5cU32(self + 0x46cu, negOneRaw);
    writeUnit037b2e5cU32(self + 0x470u, 0u);
    writeUnit037b2e5cU32(self + 0x474u, negOneRaw);
    writeUnit037b2e5cU32(self + 0x478u, zeroRaw);
    writeUnit037b2e5cU32(self + 0x47cu, zeroRaw);
    for (u32 off = 0x480u; off <= 0x48cu; off += 4u) {
        writeUnit037b2e5cU32(self + off, 0u);
    }
    writeUnit037b2e5cU32(self + 0x490u, oneRaw);
    writeUnit037b2e5cU32(self + 0x494u, zeroRaw);

    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x498u, 0x04u)) {
        writeUnit037b2e5cU32(slot, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x49cu, 0x04u)) {
        writeUnit037b2e5cU32(slot, 0u);
    }
    writeUnit037b2e5cU32(self + 0x4a0u, 0u);
    writeUnit037b2e5cU16(self + 0x4a4u, 0u);
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x4a6u, 0x02u)) {
        writeUnit037b2e5cU16(slot, 0u);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x4a8u, 0x0cu)) {
        callUnit037b2e5cVoid(kUnit037b2e5cBaseProcLinkCtorAddr, slot);
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x4b4u, 0x0cu)) {
        callUnit037b2e5cVoid(kUnit037b2e5cBaseProcLinkCtorAddr, slot);
    }
    writeUnit037b2e5cU32(self + 0x4c0u, 0u);
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x4c4u, 0x10u)) {
        for (u32 off = 0u; off < 0x10u; off += 4u) {
            writeUnit037b2e5cU32(slot + off, 0u);
        }
    }
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x4d4u, 0x10u)) {
        for (u32 off = 0u; off < 0x10u; off += 4u) {
            writeUnit037b2e5cU32(slot + off, 0u);
        }
    }
    writeUnit037b2e5cU32(self + 0x4e4u, zVecX);
    writeUnit037b2e5cU32(self + 0x4e8u, zVecY);
    writeUnit037b2e5cU32(self + 0x4ecu, zVecZ);
    for (u32 off = 0x4f0u; off <= 0x500u; off += 4u) {
        writeUnit037b2e5cU32(self + off, 0u);
    }
    writeUnit037b2e5cU8(self + 0x504u, 0u);
    callUnit037b2e5cVoid(kUnit037b2e5cInitActorSubEAddr, self + 0x508u);
    if (u8* slot = unit037b2e5cPlacementOrNew(self, 0x520u, 0x08u)) {
        writeUnit037b2e5cU32(slot + 0x00u, 0u);
        writeUnit037b2e5cU32(slot + 0x04u, 0u);
    }
    writeUnit037b2e5cU32(self + 0x528u, 0u);
    writeUnit037b2e5cU32(self + 0x52cu, 0u);
    writeUnit037b2e5cU32(self + 0x530u, oneRaw);
    writeUnit037b2e5cU32(self + 0x534u, 0u);
    writeUnit037b2e5cU32(self + 0x538u, 0u);

    u8* compTable = self + 0x78u;
    unit037b2e5cAssignCompSlot(compTable, kUnit037b2e5cCompSlot0GlobalAddr, comp0);
    unit037b2e5cAssignCompSlot(compTable, kUnit037b2e5cCompSlot1GlobalAddr, comp1);
    unit037b2e5cAssignCompSlot(compTable, kUnit037b2e5cCompSlot2GlobalAddr, comp2);
    unit037b2e5cAssignCompSlot(compTable, kUnit037b2e5cCompSlot3GlobalAddr, comp3);
    writeUnit037b2e5cPtr(self + 0x104u, self);
    writeUnit037b2e5cU32(self + 0x108u, 0u);
    return self;
#endif
}

void updateActor037a5080(u8* actor) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
#else
    u8* stateObj = callUnit037b2e5cPtr(kUnit037b2e5cGetActorStateObjAddr, actor);
    u32 flags = readUnit037b2e5cU32(actor + 0x364u);
    u32 animUpdated = 0u;

    if (((flags >> 6u) & 1u) == 0u) {
        if ((flags & 1u) == 0u && stateObj != nullptr) {
            const u32 slotShift = readUnit037b2e5cGuestU32(kUnit037b2e5cCompSlot0GlobalAddr);
            const u32 mask = (slotShift < 32u ? (1u << slotShift) : 0u) & 0xffu;
            if ((static_cast<u32>(readUnit037b2e5cU8(actor + 0x42du)) & mask) != 0u) {
                callUnit037b2e5cVoid(kUnit037b2e5cUpdateStateObjPreAddr, stateObj);
            }
        }

        vcallUnit037b2e5c<void>(actor, 0xe8u, 0x3a4u);

        if (callUnit037b2e5cU32(kUnit037b2e5cCheckActorTagAddr, actor, 0x05a5e004u) == 0u ||
            callUnit037b2e5cU32(kUnit037b2e5cReadGlobalFlag40Addr,
                                readUnit037b2e5cGuestPtr(kUnit037b2e5cGlobalFlag40ObjAddr)) == 0u) {
            u8* subAction = readUnit037b2e5cPtr(actor + 0x390u);
            if (subAction != nullptr) {
                vcallUnit037b2e5c<void>(subAction, 0x0cu, 0xa4u);
            }
        }

        if (vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x2bcu) != nullptr) {
            u8* subVal = vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x2bcu);
            if (subVal != nullptr && readUnit037b2e5cU32(subVal) == 0u) {
                callUnit037b2e5cVoid(kUnit037b2e5cSetActorFlag12Addr, actor, 0x0cu, 1u);
            }
        }

        if (stateObj != nullptr) {
            botw::GuestLocal<Unit037b2e5cObjArray16> bufA;
            botw::GuestLocal<Unit037b2e5cObjArray16> bufB;
            callUnit037b2e5cVoid(kUnit037b2e5cConstructArrayAddr, bufA.ptr(), 0x10u, 0x10u,
                                 kUnit037b2e5cEventElemCtorAddr);
            callUnit037b2e5cVoid(kUnit037b2e5cConstructArrayAddr, bufB.ptr(), 0x10u, 0x10u,
                                 kUnit037b2e5cEventElemCtorAddr);

            if (callUnit037b2e5cU32(kUnit037b2e5cQueryStateEventsAddr, stateObj, 0x1fu, bufA.ptr(),
                                    bufB.ptr()) != 0u) {
                const s32 countA = static_cast<s32>(bufA->count);
                for (s32 i = 0; i < countA; ++i) {
                    u8* elem = bufA->items.data() +
                               (static_cast<u32>(i) < 16u ? static_cast<u32>(i) * 0x10u : 0u);
                    callUnit037b2e5cVoid(kUnit037b2e5cApplyEventAAddr, actor, elem, 0u);
                    animUpdated = 1u;
                }
                const s32 countB = static_cast<s32>(bufB->count);
                for (s32 i = 0; i < countB; ++i) {
                    u8* elem = bufB->items.data() +
                               (static_cast<u32>(i) < 16u ? static_cast<u32>(i) * 0x10u : 0u);
                    callUnit037b2e5cVoid(kUnit037b2e5cApplyEventAAddr, actor, elem, 1u);
                }
            }

            if (callUnit037b2e5cU32(kUnit037b2e5cQueryStateEventsAddr, stateObj, 0x1eu, bufA.ptr(),
                                    bufB.ptr()) != 0u) {
                const s32 countA = static_cast<s32>(bufA->count);
                for (s32 i = 0; i < countA; ++i) {
                    u8* elem = bufA->items.data() +
                               (static_cast<u32>(i) < 16u ? static_cast<u32>(i) * 0x10u : 0u);
                    callUnit037b2e5cVoid(kUnit037b2e5cApplyEventBAddr, actor, elem, 0u);
                    animUpdated = 1u;
                }
                const s32 countB = static_cast<s32>(bufB->count);
                for (s32 i = 0; i < countB; ++i) {
                    u8* elem = bufB->items.data() +
                               (static_cast<u32>(i) < 16u ? static_cast<u32>(i) * 0x10u : 0u);
                    callUnit037b2e5cVoid(kUnit037b2e5cApplyEventBAddr, actor, elem, 1u);
                }
            }

            u8* holder = readUnit037b2e5cPtr(actor + 0x3b4u);
            if (holder != nullptr) {
                u8* modelTarget = readUnit037b2e5cPtr(holder);
                if (modelTarget != nullptr) {
                    botw::GuestLocal<Unit037b2e5cSafeString> strLocal;
                    strLocal->cstr = unit037b2e5cGuestAddrToPtr(kUnit037b2e5cNullCharAddr);
                    strLocal->vtbl = kUnit037b2e5cSafeStringVtblAddr;

                    botw::GuestLocal<std::array<u8, 8>> key19;
                    unit037b2e5cCopyKey8(key19.ptr()->data(), kUnit037b2e5cStateKey19Addr);
                    const u32 valA =
                        callUnit037b2e5cU32(kUnit037b2e5cQueryStateTypedAddr, stateObj, 0x19u,
                                            strLocal.ptr(), key19.ptr()->data(), 1u);
                    callUnit037b2e5cVoid(kUnit037b2e5cModelApplyValAAddr, modelTarget, valA,
                                         strLocal.ptr());

                    botw::GuestLocal<std::array<u8, 8>> key12;
                    unit037b2e5cCopyKey8(key12.ptr()->data(), kUnit037b2e5cStateKey19Addr);
                    const u32 valB = callUnit037b2e5cU32(kUnit037b2e5cQueryStateTypedAddr, stateObj,
                                                         0x12u, nullptr, key12.ptr()->data(), 1u);
                    callUnit037b2e5cVoid(kUnit037b2e5cModelApplyValBAddr, modelTarget, valB);

                    botw::GuestLocal<std::array<u8, 8>> key4A;
                    unit037b2e5cCopyKey8(key4A.ptr()->data(), kUnit037b2e5cStateKey4AAddr);
                    if (callUnit037b2e5cU32(kUnit037b2e5cQueryStateTypedAddr, stateObj, 0x4au,
                                            strLocal.ptr(), key4A.ptr()->data(), 1u) != 0u) {
                        callUnit037b2e5cVoid(kUnit037b2e5cModelApplyStrAddr, modelTarget,
                                             strLocal.ptr());
                    }
                }
            }

            callUnit037b2e5cVoid(kUnit037b2e5cDestroyArrayAddr, bufB.ptr(), 0x10u, 0x10u,
                                 kUnit037b2e5cEventElemDtorAddr, 0u, 0u);
            callUnit037b2e5cVoid(kUnit037b2e5cDestroyArrayAddr, bufA.ptr(), 0x10u, 0x10u,
                                 kUnit037b2e5cEventElemDtorAddr, 0u, 0u);
        }

        flags = readUnit037b2e5cU32(actor + 0x364u);
    }

    if ((flags & 1u) == 0u && ((flags >> 6u) & 1u) == 0u) {
        u8* subAction = readUnit037b2e5cPtr(actor + 0x390u);
        const u32 postFlag = (subAction != nullptr &&
                              callUnit037b2e5cU32(kUnit037b2e5cReturnZeroFlagAddr, subAction) != 0u)
                                 ? 1u
                                 : 0u;
        callUnit037b2e5cVoid(kUnit037b2e5cUpdatePostAnimAddr, actor, postFlag, animUpdated);

        if (readUnit037b2e5cPtr(actor + 0x330u) != nullptr) {
            const u32 isSpecial = callUnit037b2e5cU32(kUnit037b2e5cHasFlag8Addr, actor);
            u8* attach = readUnit037b2e5cPtr(actor + 0x528u);
            if (isSpecial != 0u) {
                const u32 mode = readUnit037b2e5cU32(attach + 0x240u);
                if (mode == 0u) {
                    u8* subModel = unit037b2e5cGetFirstSubModel(actor);
                    if (subModel != nullptr && stateObj != nullptr) {
                        botw::GuestLocal<std::array<u8, 8>> key;
                        unit037b2e5cCopyKey8(key.ptr()->data(), kUnit037b2e5cStateAttachKeyAddr);
                        if (callUnit037b2e5cU32(kUnit037b2e5cCheckStateAttachAddr, stateObj, 0u, 0u,
                                                key.ptr()->data()) != 0u) {
                            callUnit037b2e5cVoid(
                                kUnit037b2e5cSyncAttachExAddr,
                                readUnit037b2e5cGuestPtr(kUnit037b2e5cAttachMgrGlobalAddr),
                                subModel, readUnit037b2e5cPtr(actor + 0x528u), actor + 0x520u,
                                actor + 0x530u, stateObj);
                        }
                    }
                } else if (mode != 1u) {
                    u8* subModel = unit037b2e5cGetFirstSubModel(actor);
                    if (subModel != nullptr && stateObj != nullptr) {
                        botw::GuestLocal<std::array<u8, 8>> key;
                        unit037b2e5cCopyKey8(key.ptr()->data(), kUnit037b2e5cStateAttachKeyAddr);
                        if (callUnit037b2e5cU32(kUnit037b2e5cCheckStateAttachAddr, stateObj, 0u, 0u,
                                                key.ptr()->data()) != 0u) {
                            callUnit037b2e5cVoid(
                                kUnit037b2e5cSyncAttachAddr,
                                readUnit037b2e5cGuestPtr(kUnit037b2e5cAttachMgrGlobalAddr),
                                subModel, readUnit037b2e5cPtr(actor + 0x528u), stateObj);
                        }
                    }
                }
            } else if (attach != nullptr && readUnit037b2e5cPtr(attach + 0x390u) != nullptr) {
                u8* subModel = unit037b2e5cGetFirstSubModel(actor);
                if (subModel != nullptr && stateObj != nullptr) {
                    botw::GuestLocal<std::array<u8, 8>> key;
                    unit037b2e5cCopyKey8(key.ptr()->data(), kUnit037b2e5cStateAttachKeyAddr);
                    if (callUnit037b2e5cU32(kUnit037b2e5cCheckStateAttachAddr, stateObj, 0u, 0u,
                                            key.ptr()->data()) != 0u) {
                        callUnit037b2e5cVoid(
                            kUnit037b2e5cSyncAttachAddr,
                            readUnit037b2e5cGuestPtr(kUnit037b2e5cAttachMgrGlobalAddr), subModel,
                            readUnit037b2e5cPtr(actor + 0x528u), stateObj);
                    }
                }
            }

            u8* resNode = callUnit037b2e5cPtr(kUnit037b2e5cGetActorResNodeAddr, actor);
            if (resNode != nullptr) {
                callUnit037b2e5cVoid(kUnit037b2e5cUpdateResHandleAddr, resNode);
                writeUnit037b2e5cU16(
                    resNode + 0x60u,
                    static_cast<u16>(readUnit037b2e5cU16(resNode + 0x60u) & ~0x0400u));
            }
        }

        u8* modelLink = readUnit037b2e5cPtr(actor + 0x32cu);
        if (modelLink != nullptr) {
            callUnit037b2e5cVoid(kUnit037b2e5cUpdateModelLinkAddr, modelLink,
                                 readUnit037b2e5cPtr(actor + 0x330u));
        }

        vcallUnit037b2e5c<void>(actor, 0xe8u, 0x494u);

        if (readUnit037b2e5cPtr(actor + 0x330u) != nullptr && stateObj != nullptr) {
            callUnit037b2e5cVoid(kUnit037b2e5cNotifyStateModelAddr,
                                 readUnit037b2e5cU32(stateObj + 0x90u),
                                 readUnit037b2e5cU32(stateObj + 0x04u), 0u);
            callUnit037b2e5cVoid(kUnit037b2e5cUpdateStateObjPostAddr, stateObj);
        }
    }

    callUnit037b2e5cVoid(kUnit037b2e5cUpdateActorTailAddr, actor);

    u8* sub44C = readUnit037b2e5cPtr(actor + 0x44cu);
    if (sub44C != nullptr) {
        callUnit037b2e5cVoid(kUnit037b2e5cUpdateSub44CAddr, sub44C);
    }

    if (readUnit037b2e5cPtr(actor + 0x444u) != nullptr) {
        if (vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x30cu) != nullptr) {
            u8* stateFlags = readUnit037b2e5cPtr(actor + 0x444u);
            const u16 bitsA =
                readUnit037b2e5cU16(vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x30cu) + 0x84u);
            const u16 bitsB =
                readUnit037b2e5cU16(vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x30cu) + 0x84u);
            u8 b6 = readUnit037b2e5cU8(stateFlags + 0x06u);
            b6 = ((bitsA >> 9u) & 1u) != 0u ? static_cast<u8>(b6 | 4u) : static_cast<u8>(b6 & ~4u);
            b6 = ((bitsB >> 8u) & 1u) != 0u ? static_cast<u8>(b6 | 2u) : static_cast<u8>(b6 & ~2u);
            writeUnit037b2e5cU8(stateFlags + 0x06u, b6);

            u8* sub8 = readUnit037b2e5cPtr(actor + 0x444u) + 0x08u;
            const u16 bitsC =
                readUnit037b2e5cU16(vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x30cu) + 0x84u);
            const u16 bitsD =
                readUnit037b2e5cU16(vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x30cu) + 0x84u);
            u32 wC = readUnit037b2e5cU32(sub8 + 0x04u);
            wC = ((bitsC >> 9u) & 1u) != 0u ? (wC | 0x20u) : (wC & ~0x20u);
            wC = ((bitsD >> 8u) & 1u) != 0u ? (wC | 0x10u) : (wC & ~0x10u);
            writeUnit037b2e5cU32(sub8 + 0x04u, wC);
        }

        u8* rider = callUnit037b2e5cPtr(kUnit037b2e5cGetActorRiderAddr, actor);
        bool riderMatch = false;
        if (rider != nullptr &&
            callUnit037b2e5cU32(kUnit037b2e5cCheckRiderValidAddr, rider) != 0u &&
            ((readUnit037b2e5cU32(rider + 0xe8u) >> 4u) & 1u) != 0u) {
            u8* kindPtr = callUnit037b2e5cPtr(kUnit037b2e5cGetRiderKindPtrAddr, rider);
            if ((readUnit037b2e5cU32(kindPtr) & 0x3fu) == 0x0bu) {
                riderMatch = true;
            }
        }
        u8* stateFlags = readUnit037b2e5cPtr(actor + 0x444u);
        const u8 curB6 = readUnit037b2e5cU8(stateFlags + 0x06u);
        writeUnit037b2e5cU8(stateFlags + 0x06u, riderMatch ? static_cast<u8>(curB6 | 0x10u)
                                                           : static_cast<u8>(curB6 & ~0x10u));
    }

    const u32 zeroRaw = readUnit037b2e5cGuestU32(kUnit037b2e5cFloatZeroAddr);
    const f32 zero = readUnit037b2e5cGuestF32(kUnit037b2e5cFloatZeroAddr);
    u8* metricSub = readUnit037b2e5cPtr(actor + 0x398u);
    if (metricSub != nullptr && ((readUnit037b2e5cU32(metricSub + 0x90u) >> 1u) & 1u) != 0u) {
        callUnit037b2e5cVoid(kUnit037b2e5cSubmitActorMetricAddr, actor, 0x13u, 0u,
                             readUnit037b2e5cF32(actor + 0x278u));
        if (readUnit037b2e5cU8(actor + 0x437u) == 0u) {
            callUnit037b2e5cVoid(kUnit037b2e5cSubmitActorMetricAddr, actor, 5u, 0u, zero);
        } else {
            callUnit037b2e5cVoid(kUnit037b2e5cSubmitActorMetricAddr, actor, 5u, 0u,
                                 readUnit037b2e5cF32(actor + 0x474u) -
                                     readUnit037b2e5cF32(actor + 0x214u));
        }
    }

    u8 cur437 = readUnit037b2e5cU8(actor + 0x437u);
    if (cur437 == 0u) {
        if (readUnit037b2e5cU8(actor + 0x438u) != 0u &&
            !(readUnit037b2e5cF32(actor + 0x468u) > zero)) {
            u8* timerMgr = readUnit037b2e5cGuestPtr(kUnit037b2e5cTimerMgrGlobalAddr);
            if (timerMgr != nullptr && readUnit037b2e5cU8(timerMgr + 0x58u) != 0u) {
                callUnit037b2e5cVoid(kUnit037b2e5cNotifyTimerZeroAddr, timerMgr, actor);
            }
        }
        cur437 = readUnit037b2e5cU8(actor + 0x437u);
        writeUnit037b2e5cU32(actor + 0x478u, zeroRaw);
    }
    writeUnit037b2e5cU8(actor + 0x438u, cur437);
    writeUnit037b2e5cU8(actor + 0x439u, 0u);

    const f32 next464 = readUnit037b2e5cF32(actor + 0x464u) - unit037b2e5cReadFrameDelta();
    writeUnit037b2e5cF32(actor + 0x464u, next464);

    f32 next468 = readUnit037b2e5cF32(actor + 0x468u) - unit037b2e5cReadFrameDelta();
    writeUnit037b2e5cF32(actor + 0x468u, next468);
    if (next464 < zero) {
        next468 = readUnit037b2e5cF32(actor + 0x468u);
        writeUnit037b2e5cU32(actor + 0x464u, zeroRaw);
    }
    if (next468 < zero) {
        writeUnit037b2e5cU32(actor + 0x468u, zeroRaw);
    }

    const f32 negOne = readUnit037b2e5cGuestF32(kUnit037b2e5cFloatNegOneAddr);
    if (readUnit037b2e5cF32(actor + 0x46cu) != negOne) {
        const f32 next46C = readUnit037b2e5cF32(actor + 0x46cu) - unit037b2e5cReadFrameDelta();
        if (next46C < zero) {
            writeUnit037b2e5cU32(actor + 0x46cu, zeroRaw);
        } else {
            writeUnit037b2e5cF32(actor + 0x46cu, next46C);
        }
    }

    const s32 count470 = readUnit037b2e5cS32(actor + 0x470u);
    if (count470 < 0) {
        writeUnit037b2e5cU32(actor + 0x470u, 0u);
    } else if (count470 > 0) {
        s32 dec = count470 - 1;
        if (dec < 0) {
            dec = 0;
        }
        writeUnit037b2e5cU32(actor + 0x470u, static_cast<u32>(dec));
    }

    if (callUnit037b2e5cU32(kUnit037b2e5cHasActorFlagAddr, actor, 0x3bu) == 0u &&
        callUnit037b2e5cU32(kUnit037b2e5cCheckDistFlagAddr, actor) != 0u &&
        readUnit037b2e5cPtr(actor + 0x4fcu) != nullptr) {
        const f32 distA = callUnit037b2e5cF32(kUnit037b2e5cGetActorDistAAddr,
                                              readUnit037b2e5cPtr(actor + 0x4fcu), 0u, 0u);
        u8* cfgMgr = readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr);
        const f32 distB = callUnit037b2e5cF32(kUnit037b2e5cGetActorDistBAddr, cfgMgr,
                                              readUnit037b2e5cPtr(actor + 0x4fcu));
        const f32 distC =
            callUnit037b2e5cF32(kUnit037b2e5cGetActorDistCAddr,
                                readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr),
                                readUnit037b2e5cPtr(actor + 0x4fcu));

        const f32 sqA = distA * distA;
        const f32 sqB = distB * distB;
        const f32 sqC = distC * distC;
        const f32 curA = readUnit037b2e5cF32(actor + 0x280u);
        const f32 curB = readUnit037b2e5cF32(actor + 0x284u);
        const f32 curC = readUnit037b2e5cF32(actor + 0x288u);

        writeUnit037b2e5cF32(actor + 0x280u, (sqA - curA) >= 0.0f ? sqA : curA);
        writeUnit037b2e5cF32(actor + 0x284u, (sqB - curB) >= 0.0f ? sqB : curB);
        writeUnit037b2e5cF32(actor + 0x288u, (sqC - curC) >= 0.0f ? sqC : curC);
        callUnit037b2e5cVoid(kUnit037b2e5cSetActorFlagAddr, actor, 0x3bu, 1u);
    }

    callUnit037b2e5cVoid(kUnit037b2e5cUpdateCullDistsAddr,
                         readUnit037b2e5cGuestPtr(kUnit037b2e5cMetricMgrGlobalAddr), actor,
                         actor + 0x280u, actor + 0x284u, actor + 0x288u);

    u32 spatialFlag = 0u;
    if (callUnit037b2e5cU32(kUnit037b2e5cCheckFarModeFlagAddr, actor) != 0u) {
        botw::GuestLocal<Unit037b2e5cVec3Raw> pos;
        pos->x = readUnit037b2e5cU32(actor + 0x204u);
        pos->y = readUnit037b2e5cU32(actor + 0x214u);
        pos->z = readUnit037b2e5cU32(actor + 0x224u);

        u8* spatialMgr = readUnit037b2e5cGuestPtr(kUnit037b2e5cSpatialMgrGlobalAddr);
        u8* spatialCtx = nullptr;
        if (readUnit037b2e5cU32(spatialMgr + 0x45cu) > 8u) {
            spatialCtx = readUnit037b2e5cPtr(readUnit037b2e5cPtr(spatialMgr + 0x464u) + 0x20u);
        }
        spatialFlag = callUnit037b2e5cU32(kUnit037b2e5cCheckSpatialFlagAddr, spatialCtx,
                                          readUnit037b2e5cPtr(actor + 0x4fcu), pos.ptr());
    }

    u8* actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
    const bool inRegion =
        (actorData != nullptr &&
         callUnit037b2e5cU32(kUnit037b2e5cCheckInCullRegionAddr,
                             readUnit037b2e5cGuestPtr(kUnit037b2e5cActorWorldMgrGlobalAddr),
                             actorData) != 0u) ||
        spatialFlag != 0u;
    const u32 curFlags = readUnit037b2e5cU32(actor + 0x364u);
    writeUnit037b2e5cU32(actor + 0x364u,
                         inRegion ? (curFlags | 0x00800000u) : (curFlags & ~0x00800000u));
#endif
}

u32 checkActorCull0379c1c4(u8* actor, u8* outReason) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
    (void)outReason;
    return 0u;
#else
    if (readUnit037b2e5cU8(readUnit037b2e5cGuestPtr(kUnit037b2e5cCullProfilerGlobalAddr) + 0x2cu) ==
        0u) {
        return 0u;
    }

    u32 flags = readUnit037b2e5cU32(actor + 0x364u);
    if (((flags >> 7u) & 1u) != 0u || ((readUnit037b2e5cU32(actor + 0x60u) >> 4u) & 1u) != 0u) {
        return 0u;
    }

    const u8 nul = readUnit037b2e5cGuestU8(kUnit037b2e5cNullCharAddr);
    u8* filterObj = readUnit037b2e5cGuestPtr(kUnit037b2e5cFilterObjGlobalAddr);
    if (filterObj != nullptr &&
        readUnit037b2e5cU8(readUnit037b2e5cPtr(filterObj + 0x270u)) != nul) {
        if (unit037b2e5cFindSubstringObj(reinterpret_cast<Unit037b2e5cSafeString*>(actor + 0x04u),
                                         filterObj + 0x270u, nul) != -1) {
            writeUnit037b2e5cU32(outReason, 0x13u);
            return 1u;
        }
        flags = readUnit037b2e5cU32(actor + 0x364u);
    }

    u8* worldMgr = readUnit037b2e5cGuestPtr(kUnit037b2e5cActorWorldMgrGlobalAddr);
    u8* centerPos = worldMgr + 0x9cu;
    if (((flags >> 8u) & 1u) != 0u || readUnit037b2e5cPtr(actor + 0xfcu) != nullptr) {
        return 0u;
    }
    u8* actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
    if (actorData != nullptr && ((readUnit037b2e5cU32(actorData) >> 17u) & 1u) != 0u) {
        return 0u;
    }

    u8* actorCfg = readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr);
    if (readUnit037b2e5cU8(actorCfg + 0x562u) != 0u) {
        botw::GuestLocal<Unit037b2e5cSafeString> suffixStr;
        suffixStr->cstr = unit037b2e5cGuestAddrToPtr(kUnit037b2e5cSuffixStrAddr);
        suffixStr->vtbl = kUnit037b2e5cSafeStringVtblAddr;
        callUnit037b2e5cVoid(readUnit037b2e5cGuestU32(kUnit037b2e5cSafeStringVtblAddr + 0x1cu),
                             reinterpret_cast<u8*>(suffixStr.ptr()));
        const u8* suffixPtr = readUnit037b2e5cPtr(reinterpret_cast<const u8*>(suffixStr.ptr()));
        const s32 lenSuffix = unit037b2e5cCalcSafeStrLen(suffixPtr, nul);
        if (lenSuffix != 0) {
            const u8* haySaved = readUnit037b2e5cPtr(actor + 0x04u);
            vcallUnit037b2e5c<void>(actor + 0x04u, 0x04u, 0x1cu);
            const u8* hayCur = readUnit037b2e5cPtr(actor + 0x04u);
            const s32 lenHay = unit037b2e5cCalcSafeStrLen(hayCur, nul);
            if (lenHay < lenSuffix) {
                writeUnit037b2e5cU32(outReason, 0x15u);
                return 1u;
            }
            const u8* tailPtr = haySaved + (lenHay - lenSuffix);
            for (s32 k = 0; k < lenSuffix; ++k) {
                if (tailPtr[k] != suffixPtr[k]) {
                    writeUnit037b2e5cU32(outReason, 0x15u);
                    return 1u;
                }
            }
        }
    }

    botw::GuestLocal<Unit037b2e5cVec3Raw> actorPos;
    actorPos->x = readUnit037b2e5cU32(actor + 0x204u);
    actorPos->y = readUnit037b2e5cU32(actor + 0x214u);
    actorPos->z = readUnit037b2e5cU32(actor + 0x224u);

    bool isFarMode = false;
    f32 thresholdSq = 0.0f;

    if (callUnit037b2e5cU32(kUnit037b2e5cHasActorFlagAddr, actor, 0x1eu) != 0u ||
        callUnit037b2e5cU32(kUnit037b2e5cHasActorFlagAddr, actor, 0x27u) != 0u) {
        thresholdSq = readUnit037b2e5cF32(actor + 0x284u);
        actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
        if (actorData != nullptr) {
            u8* tableBase = readUnit037b2e5cPtr(
                readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr) + 0x11cu);
            u8* entryA =
                unit037b2e5cGetTableEntry(tableBase, readUnit037b2e5cU16(actorData + 0x04u));
            if ((readUnit037b2e5cU32(entryA + 0x04u) & 0x20u) != 0u) {
                u8* entryB =
                    unit037b2e5cGetTableEntry(tableBase, readUnit037b2e5cU16(actorData + 0x04u));
                if ((readUnit037b2e5cU32(entryB + 0x04u) & 0x40u) != 0u &&
                    callUnit037b2e5cU32(kUnit037b2e5cCheckPosInAreaAddr,
                                        readUnit037b2e5cPtr(tableBase + 0x88u),
                                        actorPos.ptr()) == 0u) {
                    u8* cfgTbl = readUnit037b2e5cPtr(
                        readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr) + 0x11cu);
                    const u16 areaFlags = readUnit037b2e5cU16(readUnit037b2e5cPtr(cfgTbl + 0x88u));
                    if (((areaFlags >> 3u) & 1u) != 0u) {
                        thresholdSq *= readUnit037b2e5cGuestF32(kUnit037b2e5cCullScaleMultAddr);
                    }
                }
            }
        }
        flags = readUnit037b2e5cU32(actor + 0x364u);
    } else {
        actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
        if (actorData != nullptr && ((readUnit037b2e5cU32(actorData) >> 22u) & 1u) != 0u &&
            callUnit037b2e5cU32(kUnit037b2e5cCheckFarModeFlagAddr, actor) != 0u) {
            const f32 dist = callUnit037b2e5cF32(
                kUnit037b2e5cGetActorDistCAddr,
                readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr), actorData);
            thresholdSq = dist * dist;
        } else {
            thresholdSq = readUnit037b2e5cF32(actor + 0x288u);
        }
        flags = readUnit037b2e5cU32(actor + 0x364u);
        isFarMode = true;
    }

    if (((flags >> 23u) & 1u) != 0u) {
        return 0u;
    }

    const f32 posX = readUnit037b2e5cF32(reinterpret_cast<const u8*>(&actorPos->x));
    const f32 posY = readUnit037b2e5cF32(reinterpret_cast<const u8*>(&actorPos->y));
    const f32 posZ = readUnit037b2e5cF32(reinterpret_cast<const u8*>(&actorPos->z));

    f32 distSq = 0.0f;
    actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
    bool ranVisPath = false;

    if (actorData != nullptr) {
        u8* tableBase =
            readUnit037b2e5cPtr(readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr) + 0x11cu);
        bool skipVis = false;
        if (readUnit037b2e5cPtr(actor + 0x330u) == nullptr) {
            u8* entry =
                unit037b2e5cGetTableEntry(tableBase, readUnit037b2e5cU16(actorData + 0x04u));
            if ((readUnit037b2e5cU32(entry + 0x04u) & 0x1000u) == 0u &&
                ((readUnit037b2e5cU16(readUnit037b2e5cPtr(tableBase + 0x88u)) >> 14u) & 1u) == 0u) {
                skipVis = true;
            }
        }
        if (!skipVis) {
            u8* entry =
                unit037b2e5cGetTableEntry(tableBase, readUnit037b2e5cU16(actorData + 0x04u));
            if ((readUnit037b2e5cU32(entry + 0x04u) & 0x800u) != 0u) {
                skipVis = true;
            }
        }
        if (!skipVis && callUnit037b2e5cU32(kUnit037b2e5cHasActorFlagAddr, actor, 0x3bu) != 0u) {
            u8* curData = readUnit037b2e5cPtr(actor + 0x4fcu);
            u8* curTbl = readUnit037b2e5cPtr(
                readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr) + 0x11cu);
            u8* entry = unit037b2e5cGetTableEntry(curTbl, readUnit037b2e5cU16(curData + 0x04u));
            if ((readUnit037b2e5cU32(entry + 0x04u) & 0x40u) == 0u &&
                ((readUnit037b2e5cU16(readUnit037b2e5cPtr(curTbl + 0x88u)) >> 14u) & 1u) == 0u) {
                skipVis = true;
            }
        }

        if (!skipVis) {
            ranVisPath = true;
            bool visHit = false;
            if (!isFarMode) {
                u8* curTbl = readUnit037b2e5cPtr(
                    readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr) + 0x11cu);
                u8* curData = readUnit037b2e5cPtr(actor + 0x4fcu);
                botw::GuestLocal<Unit037b2e5cVec3Raw> spherePos;
                if (((readUnit037b2e5cU16(readUnit037b2e5cPtr(curTbl + 0x88u)) >> 2u) & 1u) != 0u) {
                    spherePos->x = readUnit037b2e5cU32(curData + 0x38u);
                    spherePos->y = readUnit037b2e5cU32(curData + 0x3cu);
                    spherePos->z = readUnit037b2e5cU32(curData + 0x40u);
                } else {
                    spherePos->x = actorPos->x;
                    spherePos->y = actorPos->y;
                    spherePos->z = actorPos->z;
                }

                u8* entry = unit037b2e5cGetTableEntry(curTbl, readUnit037b2e5cU16(curData + 0x04u));
                botw::GuestLocal<be<f32>> radius;
                if ((readUnit037b2e5cU32(entry + 0x04u) & 0x80u) != 0u) {
                    *radius = readUnit037b2e5cGuestF32(kUnit037b2e5cFloatZeroAddr);
                } else {
                    *radius =
                        readUnit037b2e5cF32(entry + 0xa4u) * readUnit037b2e5cF32(actor + 0x274u);
                }

                visHit = callUnit037b2e5cU32(kUnit037b2e5cCheckVisSphereAddr,
                                             readUnit037b2e5cPtr(curTbl + 0x88u), spherePos.ptr(),
                                             radius.ptr(), curData, 0u) != 0u;
            }

            if (visHit) {
                if (readUnit037b2e5cPtr(actor + 0x1f4u) == nullptr &&
                    readUnit037b2e5cPtr(actor + 0x1f0u) == nullptr) {
                    writeUnit037b2e5cU32(outReason, 10u);
                    writeUnit037b2e5cU8(actor + 0x384u,
                                        static_cast<u8>(readUnit037b2e5cU8(actor + 0x384u) | 1u));
                    return 1u;
                }
                if (callUnit037b2e5cU32(kUnit037b2e5cHasActorFlagAddr, actor, 0x32u) == 0u) {
                    callUnit037b2e5cVoid(kUnit037b2e5cSetActorFlagAddr, actor, 0x32u, 1u);
                }
            } else {
                if ((readUnit037b2e5cPtr(actor + 0x1f4u) != nullptr ||
                     readUnit037b2e5cPtr(actor + 0x1f0u) != nullptr) &&
                    callUnit037b2e5cU32(kUnit037b2e5cHasActorFlagAddr, actor, 0x32u) != 0u) {
                    callUnit037b2e5cVoid(kUnit037b2e5cSetActorFlagAddr, actor, 0x32u, 0u);
                }
            }

            distSq = unit037b2e5cCalcHorizDistSq(posX, posZ, centerPos);
            actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
        }
    }

    if (!ranVisPath) {
        distSq = unit037b2e5cCalcHorizDistSq(posX, posZ, centerPos);
    }

    if (!isFarMode) {
        const f32 scale = readUnit037b2e5cGuestF32(kUnit037b2e5cFloatOneAddr) /
                          readUnit037b2e5cF32(actor + 0x490u);
        distSq = distSq * (scale * scale);
    }

    u32 shouldCull = 0u;
    if (actorData == nullptr) {
        shouldCull = (distSq > thresholdSq) ? 1u : 0u;
    } else {
        if (((readUnit037b2e5cU32(actorData) >> 2u) & 1u) != 0u ||
            callUnit037b2e5cU32(kUnit037b2e5cHasActorFlagAddr, actor, 0x3bu) != 0u) {
            const u32 special = callUnit037b2e5cU32(kUnit037b2e5cCheckSpecialCullAddr, actor);
            actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
            bool forced = false;
            if (((readUnit037b2e5cU32(actorData) >> 6u) & 1u) != 0u) {
                if ((callUnit037b2e5cU32(kUnit037b2e5cCheckDistFlagAddr, actor) == 0u ||
                     distSq > readUnit037b2e5cGuestF32(kUnit037b2e5cFarDistThreshAddr)) &&
                    special != 0u) {
                    forced = true;
                }
            }
            if (forced) {
                shouldCull = 1u;
                actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
            } else if (distSq > thresholdSq) {
                shouldCull = isFarMode ? special : 1u;
                actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
            } else if (!isFarMode) {
                actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
                if (callUnit037b2e5cU32(
                        kUnit037b2e5cCheckVerticalRangeAddr, actorData, posY,
                        readUnit037b2e5cF32(centerPos + 0x04u),
                        readUnit037b2e5cGuestF32(kUnit037b2e5cVerticalThreshAddr)) != 0u) {
                    shouldCull = 1u;
                }
                actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
            } else {
                actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
            }
        } else {
            u8* sub448 = readUnit037b2e5cPtr(actor + 0x448u);
            if (sub448 == nullptr ||
                callUnit037b2e5cU32(kUnit037b2e5cCheckSub448Addr, sub448) != 0u) {
                if (isFarMode) {
                    if (distSq > thresholdSq) {
                        shouldCull = 1u;
                    }
                    actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
                } else {
                    actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
                    u8* curTbl = readUnit037b2e5cPtr(
                        readUnit037b2e5cGuestPtr(kUnit037b2e5cActorCfgGlobalAddr) + 0x11cu);
                    u8* entry =
                        unit037b2e5cGetTableEntry(curTbl, readUnit037b2e5cU16(actorData + 0x04u));
                    const f32 entryHeight = readUnit037b2e5cF32(entry + 0xacu);
                    if (distSq > thresholdSq ||
                        std::fabs(posY - readUnit037b2e5cF32(centerPos + 0x04u)) >
                            readUnit037b2e5cGuestF32(kUnit037b2e5cHeightMarginGlobalAddr) +
                                entryHeight) {
                        shouldCull = 1u;
                    }
                }
            } else {
                actorData = readUnit037b2e5cPtr(actor + 0x4fcu);
            }
        }

        if (((readUnit037b2e5cU32(actorData) >> 13u) & 1u) != 0u) {
            shouldCull = 0u;
        }
        u8* subData = readUnit037b2e5cPtr(actorData + 0x28u);
        if (subData != nullptr && readUnit037b2e5cU8(subData + 0x2fu) != 0u) {
            return 0u;
        }
    }

    if (shouldCull != 0u) {
        writeUnit037b2e5cU32(outReason, isFarMode ? 0x0cu : 0x0bu);
    }
    return shouldCull;
#endif
}

u32 handleActorMessage03797bd0(u8* actor, u8* message) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
    (void)message;
    return 0u;
#else
    u8* msgIdPtr = vcallUnit037b2e5c<u8*>(message, 0x00u, 0x24u);
    const u8 actorState = readUnit037b2e5cU8(actor + 0x54u);
    if (actorState == 3u || (readUnit037b2e5cU32(actor + 0x64u) & 1u) != 0u) {
        if (readUnit037b2e5cU32(msgIdPtr) == 0x03000014u) {
            u8* req = vcallUnit037b2e5c<u8*>(message, 0x00u, 0x2cu);
            callUnit037b2e5cVoid(kUnit037b2e5cNotifyPauseReqAddr, req, 0u);
        }
        return 0u;
    }

    u32 msgId = readUnit037b2e5cU32(msgIdPtr);
    if (msgId == 0x03000001u) {
        writeUnit037b2e5cU32(actor + 0x364u, readUnit037b2e5cU32(actor + 0x364u) | 0x20u);
        return 2u;
    }
    if (msgId == 0x03000002u) {
        writeUnit037b2e5cU32(actor + 0x364u, readUnit037b2e5cU32(actor + 0x364u) & ~0x20u);
        return 2u;
    }

    const f64 minEffectVal =
        static_cast<f64>(readUnit037b2e5cGuestF32(kUnit037b2e5cPostEffectMinAddr));
    if (msgId == 0x0300000au || msgId == 0x0300000bu) {
        if (((readUnit037b2e5cU32(actor + 0x364u) >> 6u) & 1u) != 0u &&
            readUnit037b2e5cPtr(actor + 0x330u) != nullptr) {
            u8* effectObj = vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x3fcu);
            f64 val = minEffectVal;
            if (effectObj != nullptr) {
                val = vcallUnit037b2e5c<f64>(effectObj, 0x1cu, 0x6cu, minEffectVal);
                if (val < minEffectVal) {
                    val = minEffectVal;
                }
            }
            const u32 modeFlag = (msgId == 0x0300000bu) ? 1u : 0u;
            u8* postMgr = readUnit037b2e5cGuestPtr(kUnit037b2e5cPostEffectMgrGlobalAddr);
            callUnit037b2e5cVoid(kUnit037b2e5cSetPostEffectValAddr, postMgr,
                                 readUnit037b2e5cPtr(actor + 0x330u), modeFlag, val);
            callUnit037b2e5cVoid(kUnit037b2e5cSetPostEffectFlagAddr,
                                 readUnit037b2e5cGuestPtr(kUnit037b2e5cPostEffectMgrGlobalAddr),
                                 modeFlag);
        }
        return 2u;
    }

    if (msgId - 0x03000003u <= 3u) {
        u8* worldMgr = readUnit037b2e5cGuestPtr(kUnit037b2e5cActorWorldMgrGlobalAddr);
        u8* listener = readUnit037b2e5cPtr(worldMgr + 0x94u);
        if (msgId == 0x03000003u) {
            u8* model = readUnit037b2e5cPtr(actor + 0x330u);
            if (model != nullptr &&
                callUnit037b2e5cU32(kUnit037b2e5cCheckModelStateAddr, model, 0u) == 0u) {
                return 0u;
            }
            const u32 flags = readUnit037b2e5cU32(actor + 0x364u);
            const f32 zero = readUnit037b2e5cGuestF32(kUnit037b2e5cFloatZeroAddr);
            if (((flags >> 5u) & 1u) != 0u || (flags & 1u) != 0u ||
                readUnit037b2e5cF32(actor + 0x344u) > zero || ((flags >> 16u) & 1u) != 0u) {
                return 0u;
            }
            if ((actorState == 2u || ((readUnit037b2e5cU32(actor + 0x64u) >> 2u) & 1u) != 0u) &&
                callUnit037b2e5cU32(kUnit037b2e5cCheckMsg3CondAddr, actor) == 0u) {
                return 0u;
            }
            if (readUnit037b2e5cPtr(actor + 0x330u) != nullptr) {
                callUnit037b2e5cVoid(kUnit037b2e5cSetModelFloatAddr,
                                     readUnit037b2e5cPtr(actor + 0x330u), zero);
            }
        }

        if (listener != nullptr &&
            vcallUnit037b2e5c<u32>(listener, 0x00u, 0x0cu, actor, message) != 0u) {
            if (readUnit037b2e5cU32(msgIdPtr) == 0x03000004u) {
                u8* physics = readUnit037b2e5cPtr(actor + 0x3a0u);
                if (physics != nullptr) {
                    callUnit037b2e5cVoid(kUnit037b2e5cSetPhysicsStateAddr, physics, 0u);
                    callUnit037b2e5cVoid(kUnit037b2e5cRefreshPhysicsAddr, actor);
                    u8* subF4 = readUnit037b2e5cPtr(actor + 0xf4u);
                    if (subF4 != nullptr) {
                        callUnit037b2e5cVoid(kUnit037b2e5cSetSubF4FlagAddr, subF4, 1u);
                    }
                }
                u8* model = readUnit037b2e5cPtr(actor + 0x330u);
                if (model != nullptr) {
                    callUnit037b2e5cVoid(kUnit037b2e5cSetModelFloatAddr, model,
                                         readUnit037b2e5cGuestF32(kUnit037b2e5cFloatOneAddr));
                }
            }

            vcallUnit037b2e5c<u32>(actor, 0xe8u, 0x28cu, message);
            u8* subAction = readUnit037b2e5cPtr(actor + 0x390u);
            if (subAction != nullptr) {
                callUnit037b2e5cU32(kUnit037b2e5cActionHandleMsgAddr, subAction, message);
            }
        }
        return 2u;
    }

    if (msgId == 0x05000001u) {
        u8* target = readUnit037b2e5cPtr(actor + 0x444u);
        if (target != nullptr) {
            u8* payload = vcallUnit037b2e5c<u8*>(message, 0x00u, 0x2cu);
            target = readUnit037b2e5cPtr(actor + 0x444u);
            const u32 valX = (payload != nullptr) ? readUnit037b2e5cU32(payload + 0x00u) : 0u;
            const u32 valY = (payload != nullptr) ? readUnit037b2e5cU32(payload + 0x04u) : 0u;
            writeUnit037b2e5cU8(target + 0x69u, 2u);
            writeUnit037b2e5cU32(readUnit037b2e5cPtr(actor + 0x444u) + 0x5cu, valX);
            writeUnit037b2e5cU32(readUnit037b2e5cPtr(actor + 0x444u) + 0x60u, valY);
        }
        return 2u;
    }

    if (msgId == 0x0300000cu) {
        writeUnit037b2e5cU32(actor + 0x364u, readUnit037b2e5cU32(actor + 0x364u) | 0x2000u);
        return 2u;
    }
    if (msgId == 0x0300000du) {
        writeUnit037b2e5cU32(actor + 0x364u, readUnit037b2e5cU32(actor + 0x364u) & ~0x2000u);
        return 2u;
    }
    if (msgId == 0x0300000eu) {
        callUnit037b2e5cVoid(kUnit037b2e5cHandleMsgEAddr, actor, 0u);
        return 2u;
    }
    if (msgId == 0x0300000fu) {
        if (actorState == 2u || ((readUnit037b2e5cU32(actor + 0x64u) >> 2u) & 1u) != 0u) {
            callUnit037b2e5cVoid(kUnit037b2e5cHandleMsgFAddr, actor, 0u);
        }
        return 2u;
    }
    if (msgId == 0x03000011u) {
        callUnit037b2e5cVoid(kUnit037b2e5cDispatchCoreMsgAddr, actor, 0u, 0u);
        return 2u;
    }
    if (msgId == 0x03000012u) {
        callUnit037b2e5cVoid(kUnit037b2e5cHandleMsg12Addr, actor);
        return 2u;
    }
    if (msgId == 0x03000013u) {
        const u32 handle = vcallUnit037b2e5c<u32>(message, 0x00u, 0x2cu);
        botw::GuestLocal<Unit037b2e5cHandlePair> handlePair;
        handlePair->handle = handle;
        handlePair->reserved = 0u;
        botw::GuestLocal<be<u32>> outTag;
        *outTag = 0u;

        u8* found =
            callUnit037b2e5cPtr(kUnit037b2e5cLookupActorAddr,
                                readUnit037b2e5cGuestPtr(kUnit037b2e5cActorLookupMgrGlobalAddr),
                                handlePair.ptr(), outTag.ptr());
        auto& typeGuard = botw::global_at<be<u32>, kUnit037b2e5cActorTypeGuardAddr>();
        auto& typeInfo = botw::global_at<be<u32>, kUnit037b2e5cActorTypeInfoAddr>();
        if (static_cast<u32>(typeGuard) == 0u) {
            typeInfo = kUnit037b2e5cActorTypeDescAddr;
            typeGuard = 1u;
        }
        if (found != nullptr &&
            vcallUnit037b2e5c<u32>(found, 0xe8u, 0x0cu,
                                   botw::global_ptr_at<u8, kUnit037b2e5cActorTypeInfoAddr>()) !=
                0u) {
            callUnit037b2e5cVoid(kUnit037b2e5cHandleMsg13TargetAddr, actor, found);
        }
        return 2u;
    }

    bool skipRangeChecks = false;
    if (msgId == 0x03000014u) {
        u8* req = vcallUnit037b2e5c<u8*>(message, 0x00u, 0x2cu);
        if (((readUnit037b2e5cU32(actor + 0x364u) >> 6u) & 1u) == 0u) {
            u8* sub3B0 = readUnit037b2e5cPtr(actor + 0x3b0u);
            if (sub3B0 != nullptr && readUnit037b2e5cU8(req + 0x04u) == 0u) {
                writeUnit037b2e5cU32(sub3B0 + 0x54u, 0u);
                writeUnit037b2e5cU32(sub3B0 + 0x08u, readUnit037b2e5cU32(sub3B0 + 0x08u));
                writeUnit037b2e5cU32(sub3B0 + 0x0cu, readUnit037b2e5cU32(sub3B0 + 0x0cu) & ~0x40u);
                callUnit037b2e5cVoid(kUnit037b2e5cSetActorPauseMaskedAddr, actor, 0u);
            }
            vcallUnit037b2e5c<u32>(actor, 0xe8u, 0x28cu, message);
            u8* subAction = readUnit037b2e5cPtr(actor + 0x390u);
            if (subAction != nullptr) {
                callUnit037b2e5cU32(kUnit037b2e5cActionHandleMsgAddr, subAction, message);
            }
            callUnit037b2e5cVoid(kUnit037b2e5cNotifyPauseReqAddr, req, actor);
            return readUnit037b2e5cU8(req + 0x04u) != 0u ? 1u : 2u;
        }
        callUnit037b2e5cVoid(kUnit037b2e5cNotifyPauseReqAddr, req, 0u);
        msgId = readUnit037b2e5cU32(msgIdPtr);
        skipRangeChecks = true;
    }

    if (!skipRangeChecks) {
        if (msgId == 0x03000017u) {
            u8* pauseComp = readUnit037b2e5cPtr(actor + 0x3d0u);
            if (pauseComp != nullptr) {
                callUnit037b2e5cVoid(kUnit037b2e5cPauseComponentEnableAddr, pauseComp);
            }
            return 2u;
        }
        if (msgId == 0x03000018u) {
            u8* pauseComp = readUnit037b2e5cPtr(actor + 0x3d0u);
            if (pauseComp != nullptr) {
                callUnit037b2e5cVoid(kUnit037b2e5cPauseComponentDisableAddr, pauseComp);
            }
            return 2u;
        }
        if (msgId + 0xfe800000u < 0x2au) {
            if (callUnit037b2e5cU32(kUnit037b2e5cHasActorFlagAddr, actor, 0x11u) != 0u) {
                callUnit037b2e5cVoid(kUnit037b2e5cRaiseActorEventAddr, actor, 0x22u);
                return 2u;
            }
            msgId = readUnit037b2e5cU32(msgIdPtr);
        }
    }

    if (msgId == 0x03000007u) {
        if (readUnit037b2e5cU8(actor + 0x42fu) != 0u) {
            callUnit037b2e5cVoid(kUnit037b2e5cRaiseActorEventAddr, actor, 0x21u);
            return 0u;
        }
    } else {
        bool touchedSub38C = false;
        if (msgId == 0x03000015u) {
            u8* sub38C = readUnit037b2e5cPtr(actor + 0x38cu);
            if (sub38C != nullptr) {
                writeUnit037b2e5cU8(sub38C + 0x26cu,
                                    static_cast<u8>(readUnit037b2e5cU8(sub38C + 0x26cu) | 4u));
                msgId = readUnit037b2e5cU32(msgIdPtr);
                touchedSub38C = true;
            }
        } else if (msgId == 0x03000016u) {
            u8* sub38C = readUnit037b2e5cPtr(actor + 0x38cu);
            if (sub38C != nullptr) {
                writeUnit037b2e5cU8(sub38C + 0x26cu,
                                    static_cast<u8>(readUnit037b2e5cU8(sub38C + 0x26cu) & ~4u));
                msgId = readUnit037b2e5cU32(msgIdPtr);
                touchedSub38C = true;
            }
        } else {
            touchedSub38C = true;
        }

        if (touchedSub38C) {
            if (msgId == 0x03000019u) {
                writeUnit037b2e5cU16(actor + 0x4a6u,
                                     static_cast<u16>(readUnit037b2e5cU16(actor + 0x4a6u) | 2u));
            } else if (msgId == 0x0300001au) {
                writeUnit037b2e5cU16(actor + 0x4a6u,
                                     static_cast<u16>(readUnit037b2e5cU16(actor + 0x4a6u) & ~2u));
            }
        }
    }

    u32 handled = vcallUnit037b2e5c<u32>(actor, 0xe8u, 0x28cu, message);
    if (handled == 0u) {
        u8* subAction = readUnit037b2e5cPtr(actor + 0x390u);
        if (subAction != nullptr) {
            handled = callUnit037b2e5cU32(kUnit037b2e5cActionHandleMsgAddr, subAction, message);
        }
    }
    if (handled != 0u) {
        return 2u;
    }

    if (readUnit037b2e5cU32(msgIdPtr) != 0x03000007u) {
        return 0u;
    }

    if (callUnit037b2e5cU32(kUnit037b2e5cCheckMsg7BlockedAddr, actor) == 0u &&
        readUnit037b2e5cU8(actor + 0x54u) != 2u &&
        callUnit037b2e5cU32(kUnit037b2e5cCheckActorTagAddr, actor, 0x7027ceddu) == 0u) {
        u8* subObj = vcallUnit037b2e5c<u8*>(actor, 0xe8u, 0x43cu);
        if (subObj != nullptr) {
            writeUnit037b2e5cU32(subObj + 0x04u, 0u);
        }
        callUnit037b2e5cVoid(kUnit037b2e5cSetActorModeAddr, actor, 4u, 0u, 0u);
        callUnit037b2e5cVoid(kUnit037b2e5cRaiseActorEventAddr, actor, 0x21u);
    }
    return 2u;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03795650, &ksys::constructActor03795650);
BOTW_EXPORT(0x037a5080, &ksys::updateActor037a5080);
BOTW_EXPORT(0x0379c1c4, &ksys::checkActorCull0379c1c4);
BOTW_EXPORT(0x03797bd0, &ksys::handleActorMessage03797bd0);
