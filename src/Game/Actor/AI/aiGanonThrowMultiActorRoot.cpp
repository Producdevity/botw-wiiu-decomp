// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonThrowMultiActorRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kGanonThrowMultiVtable = 0x100ff548u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kBaseDestroy = 0x02647460u;
constexpr u32 kBaseInit = 0x02647c58u;
constexpr u32 kBaseLeave = 0x026484a8u;
constexpr u32 kBaseLoadParams = 0x026485a4u;
constexpr u32 kBaseCtor = 0x02647370u;
constexpr u32 kCreatePartActor = 0x0264772cu;
constexpr u32 kIsSkippedInit = 0x0294ba8cu;
constexpr u32 kFindPartLink = 0x031271f0u;
constexpr u32 kRegisterPartEntry = 0x03126af4u;
constexpr u32 kBindPartActor = 0x03126e5cu;
constexpr u32 kUnregisterPartEntry = 0x03126cb0u;
constexpr u32 kLockProcLink = 0x0378d87cu;
constexpr u32 kResolveProcLink = 0x0378d8dcu;
constexpr u32 kUnlockProcLink = 0x030bb69cu;
constexpr u32 kSetActorAccessProc = 0x031f9dc0u;
constexpr u32 kDestroyActorAccess = 0x031f9d70u;
constexpr u32 kReleasePartActor = 0x030e0984u;

using GanonActorType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100ff410u>;
using ChildActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100ff3e0u>;

struct GanonMultiActorView {
    BOTW_PAD(0x00, 0xbf0);
    u8 mPartsMgr[0x04]{};
};
BOTW_CHECK_OFFSET(GanonMultiActorView, mPartsMgr, 0xbf0);

struct GanonMultiLinkData {
    gptr<void> mBase{};
    be<s32> mIndex{};
    u8 mFlag8{};
};
BOTW_CHECK_OFFSET(GanonMultiLinkData, mBase, 0x0);
BOTW_CHECK_OFFSET(GanonMultiLinkData, mIndex, 0x4);
BOTW_CHECK_OFFSET(GanonMultiLinkData, mFlag8, 0x8);

struct GanonMultiActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GanonMultiActorRefLocal, 0xc);
#endif

} // namespace

GanonThrowMultiActorRoot* GanonThrowMultiActorRoot::construct(GanonThrowMultiActorRoot* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GanonThrowMultiActorRoot*>(
            kOperatorNew, static_cast<u32>(sizeof(GanonThrowMultiActorRoot)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kBaseCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(kGanonThrowMultiVtable);
    sead::SafeString* parts[8] = {
        &self->mPartsName1_s, &self->mPartsName2_s, &self->mPartsName3_s, &self->mPartsName4_s,
        &self->mPartsName5_s, &self->mPartsName6_s, &self->mPartsName7_s, &self->mPartsName8_s,
    };
    for (sead::SafeString* part : parts) {
        part->mStringTop = gptr<const char>::from_raw(kEmptyCharAddr);
        part->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void GanonThrowMultiActorRoot::destroy(GanonThrowMultiActorRoot* self, u32 flags) {
    if (self == nullptr)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(kGanonThrowMultiVtable);
    auto* ganon = reinterpret_cast<GanonMultiActorView*>(
        dynamicCast<GanonActorType>(rawPtr(self->mActor), 0xe8u));
    const u8 empty_char = *botw::guest_to_host<const u8>(kEmptyCharAddr);

    sead::SafeString* parts[8] = {
        &self->mPartsName1_s, &self->mPartsName2_s, &self->mPartsName3_s, &self->mPartsName4_s,
        &self->mPartsName5_s, &self->mPartsName6_s, &self->mPartsName7_s, &self->mPartsName8_s,
    };

    for (sead::SafeString* part : parts) {
        if (static_cast<u8>(*part->mStringTop) == empty_char)
            continue;

        botw::GuestLocal<GanonMultiActorRefLocal> ref;
        ref->mFlag0 = 0u;
        ref->mVal4 = 0u;
        ref->mFlag8 = 0u;

        auto* link = botw::abi::call<GanonMultiLinkData*>(kFindPartLink, ganon->mPartsMgr, part);
        if (static_cast<s32>(link->mIndex) != -1) {
            void* mgr = botw::abi::call<void*>(kLockProcLink, rawPtr(link->mBase));
            void* target = botw::abi::call<void*>(kResolveProcLink, rawPtr(link->mBase),
                                                  static_cast<s32>(link->mIndex), link->mFlag8);
            if (target != nullptr) {
                target = dynamicCast<ChildActorType>(target, 0xe8u);
                botw::abi::call<void>(kSetActorAccessProc, ref.ptr(), target);
            }
            if (mgr != nullptr)
                botw::abi::call<void>(kUnlockProcLink, mgr);
        } else {
            botw::abi::call<void>(kSetActorAccessProc, ref.ptr(), nullptr);
        }
        if (static_cast<u32>(ref->mVal4) != 0u)
            botw::abi::call<void>(kReleasePartActor, ref.ptr(), 0u);
        botw::abi::call<void>(kUnregisterPartEntry, ganon->mPartsMgr, part);
        botw::abi::call<void>(kDestroyActorAccess, ref.ptr(), 2u);
    }

    botw::abi::call<void>(kBaseDestroy, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
#else
    (void)flags;
#endif
}

bool GanonThrowMultiActorRoot::init_(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    if (!botw::abi::call<bool>(kBaseInit, this, heap))
        return false;

    auto* ganon =
        reinterpret_cast<GanonMultiActorView*>(dynamicCast<GanonActorType>(rawPtr(mActor), 0xe8u));
    if (ganon == nullptr)
        return false;
    if (botw::abi::call<bool>(kIsSkippedInit))
        return true;

    const u8 empty_char = *botw::guest_to_host<const u8>(kEmptyCharAddr);
    sead::SafeString* parts[8] = {
        &mPartsName1_s, &mPartsName2_s, &mPartsName3_s, &mPartsName4_s,
        &mPartsName5_s, &mPartsName6_s, &mPartsName7_s, &mPartsName8_s,
    };

    for (u32 i = 0; i < 8u; ++i) {
        sead::SafeString* part = parts[i];
        if (static_cast<u8>(*part->mStringTop) == empty_char)
            continue;
        botw::abi::call<void>(kRegisterPartEntry, ganon->mPartsMgr, part, heap);
        void* obj = botw::abi::call<void*>(kCreatePartActor, this, i + 1u);
        if (obj == nullptr)
            return false;
        botw::abi::call<void>(kBindPartActor, ganon->mPartsMgr, part, obj);
    }
    return true;
#else
    (void)heap;
    return false;
#endif
}

void GanonThrowMultiActorRoot::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kBaseLoadParams, this); // uking::ai::GanonThrowActorRoot::loadParams_
#endif
    getStaticParam(&mPartsName1_s, "PartsName1");
    getStaticParam(&mPartsName2_s, "PartsName2");
    getStaticParam(&mPartsName3_s, "PartsName3");
    getStaticParam(&mPartsName4_s, "PartsName4");
    getStaticParam(&mPartsName5_s, "PartsName5");
    getStaticParam(&mPartsName6_s, "PartsName6");
    getStaticParam(&mPartsName7_s, "PartsName7");
    getStaticParam(&mPartsName8_s, "PartsName8");
}

void GanonThrowMultiActorRoot::leave_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kBaseLeave, this);
#endif
}

bool GanonThrowMultiActorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c190u, 0x1048c194u, 0x100ff3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c188u, 0x1048c18cu, 0x100ff3c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ff3b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ff3a0u>>(type);
}

BOTW_EXPORT(0x026497f8, &GanonThrowMultiActorRoot::construct);
BOTW_EXPORT(0x02649994, &GanonThrowMultiActorRoot::destroy);
BOTW_EXPORT(0x0264a264, &GanonThrowMultiActorRoot::init_);
BOTW_EXPORT(0x0264a558, &GanonThrowMultiActorRoot::loadParams_);

BOTW_EXPORT(0x0264a554, &GanonThrowMultiActorRoot::leave_);
BOTW_EXPORT(0x0264b4ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264b4fc, &GanonThrowMultiActorRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
