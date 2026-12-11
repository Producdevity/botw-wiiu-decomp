// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiRupeeRabbitNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RupeeRabbitNormal::loadParams_() {
    botw::abi::call<void>(0x027f606cu, this); // uking::ai::PreyNormal::loadParams_
    getMapUnitParam(&mDeleteEndNushiTime_m, "DeleteEndNushiTime");
}

bool RupeeRabbitNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027f0ce8u, this, heap);
}

void RupeeRabbitNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027f1fe0u, this, params);
    const f32 t = randomF32(globalRandom()) * 45.0f;
    mTimerState = -1.0f;
    mTimer = t;
    mTimerMax = t;
    auto* flags = rawPtr(actorView(rawPtr(mActor))->mFlags3B0);
    flags->mFlags = static_cast<u32>(flags->mFlags) & ~0x40u;
}

void RupeeRabbitNormal::leave_() { botw::abi::call<void>(0x027f5fa0u, this); }

bool RupeeRabbitNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d808u, 0x1048d80cu, 0x1014bf38u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1a4u, 0x1048b1a8u, 0x1014bf18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014bf08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014bef8u>>(type);
}

BOTW_EXPORT(0x0287984c, &RupeeRabbitNormal::loadParams_);

BOTW_EXPORT(0x028796a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027f0bf0u>);
BOTW_EXPORT(0x028796f4, &RupeeRabbitNormal::init_);
BOTW_EXPORT(0x028796f8, &RupeeRabbitNormal::enter_);
BOTW_EXPORT(0x02879848, &RupeeRabbitNormal::leave_);
BOTW_EXPORT(0x02879e7c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02879ec4, &RupeeRabbitNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
