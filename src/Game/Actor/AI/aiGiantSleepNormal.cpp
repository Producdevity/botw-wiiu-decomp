// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantSleepNormal.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct GiantSleepSubE8View {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mFlagsE8;
};
BOTW_CHECK_OFFSET(GiantSleepSubE8View, mFlagsE8, 0xe8);

struct GiantSleepActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> mFlags364;
    BOTW_PAD(0x368, 0x3a0);
    u8 mFlags708;
    BOTW_PAD(0x709, 0x7e3);
    u8 mFlagsEEC;
};
BOTW_CHECK_OFFSET(GiantSleepActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(GiantSleepActorView, mFlags708, 0x708);
BOTW_CHECK_OFFSET(GiantSleepActorView, mFlagsEEC, 0xeec);

} // namespace

bool GiantSleepNormal::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x028e7fd8u, this, heap))
        return false;

    const auto* default_name = botw::abi::call<const sead::SafeString*>(0x033a4318u);
    default_name->callAssureTermination();
    mAwakeRbName_s.callAssureTermination();
    void* rb = botw::abi::call<void*>(0x037a7f44u, rawPtr(mActor), default_name->cstr(),
                                      mAwakeRbName_s.cstr());
    fieldAt<gptr<void>>(this, 0x48u) = rb;
    return true;
}

void GiantSleepNormal::leave_() {
    if (auto* p = botw::abi::call<GiantSleepSubE8View*>(0x037966a8u, rawPtr(mActor)); p != nullptr)
        p->mFlagsE8 = static_cast<u32>(p->mFlagsE8) & ~0xc00u;

    using GiantType = sead::RuntimeTypeInfo::TypeNode<0x10486b78u, 0x10486b7cu, 0x10101570u>;
    if (auto* giant =
            reinterpret_cast<GiantSleepActorView*>(dynamicCast<GiantType>(rawPtr(mActor), 0xe8u));
        giant != nullptr) {
        giant->mFlagsEEC = 0u;
        giant->mFlags708 = static_cast<u8>(giant->mFlags708 | 0x1u);
    }

    if (botw::abi::call<s32>(0x0294e318u, rawPtr(mActor)) == 0) {
        void* dmgRaw = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
        using DmgType = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x10101540u>;
        if (void* dmg = dynamicCast<DmgType>(dmgRaw, 0x1cu); dmg != nullptr) {
            if (virtualCall<s32>(dmg, 0x1cu, 7u) != -1) {
                void* h1 = virtualCall<void*>(dmg, 0x1cu, 35u);
                if (botw::abi::call<s32>(0x02b75f78u, rawPtr(mActor), h1) != 0) {
                    void* h2 = virtualCall<void*>(dmg, 0x1cu, 35u);
                    botw::abi::call<void>(0x0294e1d0u, rawPtr(mActor), h2, 0, 0);
                    auto* a = reinterpret_cast<GiantSleepActorView*>(rawPtr(mActor));
                    a->mFlags364 = static_cast<u32>(a->mFlags364) | 0x02000000u;
                    a = reinterpret_cast<GiantSleepActorView*>(rawPtr(mActor));
                    a->mFlags364 = static_cast<u32>(a->mFlags364) & ~0x01000000u;
                }
            }
        }
    }

    botw::abi::call<void>(0x028e8524u, this);
}

void GiantSleepNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028e8068u, this, params);
    fieldAt<be<s32>>(this, 0x64u) = 0;

    using GiantType = sead::RuntimeTypeInfo::TypeNode<0x10486b78u, 0x10486b7cu, 0x10101570u>;
    if (void* giant = dynamicCast<GiantType>(static_cast<ksys::act::Actor*>(mActor), 0xE8u)) {
        fieldAt<u8>(giant, 0xEECu) = 1;
        fieldAt<u8>(giant, 0x708u) = static_cast<u8>(fieldAt<u8>(giant, 0x708u) & ~1u);
    }

    if (void* p = botw::abi::call<void*>(0x037966a8u, static_cast<ksys::act::Actor*>(mActor)))
        fieldAt<be<u32>>(p, 0xE8u) = static_cast<u32>(fieldAt<be<u32>>(p, 0xE8u)) | 0x0C00u;

    ksys::act::Actor* actor = mActor;
    fieldAt<be<f32>>(this, 0x58u) = fieldAt<be<f32>>(actor, 0x204u);
    fieldAt<be<f32>>(this, 0x5Cu) = fieldAt<be<f32>>(actor, 0x214u);
    fieldAt<be<f32>>(this, 0x60u) = fieldAt<be<f32>>(actor, 0x224u);
}

void GiantSleepNormal::loadParams_() {
    botw::abi::call<void>(0x028e85b4u, this); // base::loadParams_
    getStaticParam(&mForceAwakeDist_s, "ForceAwakeDist");
    getStaticParam(&mAwakeRbName_s, "AwakeRbName");
}

bool GiantSleepNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c220u, 0x1048c224u, 0x10101500u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c218u, 0x1048c21cu, 0x101014f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101014e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101014d0u>>(type);
}

BOTW_EXPORT(0x02657330, &GiantSleepNormal::init_);
BOTW_EXPORT(0x026573e0, &GiantSleepNormal::enter_);
BOTW_EXPORT(0x026578a0, &GiantSleepNormal::leave_);
BOTW_EXPORT(0x02657a70, &GiantSleepNormal::loadParams_);
BOTW_EXPORT(0x026572dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028e7f84u>);
BOTW_EXPORT(0x02657fd4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02658164, &GiantSleepNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
