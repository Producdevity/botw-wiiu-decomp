// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNavMoveTargetWithJumpWater.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NavMoveTargetWithJumpWater::loadParams_() {
    botw::abi::call<void>(0x02780ac4u, this); // uking::ai::NavMoveTarget::loadParams_
    getStaticParam(&mJumpDist_s, "JumpDist");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mWaterCheckDist_s, "WaterCheckDist");
    getStaticParam(&mIsCheckDamage_s, "IsCheckDamage");
}

bool NavMoveTargetWithJumpWater::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02780d50u, this, heap);
}

void NavMoveTargetWithJumpWater::leave_() { botw::abi::call<void>(0x02783620u, this); }

bool NavMoveTargetWithJumpWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdacu, 0x1048cda8u, 0x1012bf0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b82cu, 0x1048b828u, 0x1012befcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012beecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012bedcu>>(type);
}

BOTW_EXPORT(0x02785490, &NavMoveTargetWithJumpWater::loadParams_);

BOTW_EXPORT(0x02784798, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027808c0u>);
BOTW_EXPORT(0x027847ec, &NavMoveTargetWithJumpWater::init_);
BOTW_EXPORT(0x0278548c, &NavMoveTargetWithJumpWater::leave_);
BOTW_EXPORT(0x02785798, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027857e8, &NavMoveTargetWithJumpWater::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
