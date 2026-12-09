// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantSleepNormal.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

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

BOTW_EXPORT(0x026573e0, &GiantSleepNormal::enter_);
BOTW_EXPORT(0x02657a70, &GiantSleepNormal::loadParams_);
BOTW_EXPORT(0x026572dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028e7f84u>);
BOTW_EXPORT(0x02657fd4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02658164, &GiantSleepNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
