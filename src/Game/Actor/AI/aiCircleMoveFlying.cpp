// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCircleMoveFlying.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void CircleMoveFlying::loadParams_() {
    botw::abi::call<void>(0x025482bcu, this); // uking::ai::CircleMoveInFluid::loadParams_
    getStaticParam(&mIsCheckSafetyAreaRadius_s, "IsCheckSafetyAreaRadius");
    getStaticParam(&mIsUseHomePos_s, "IsUseHomePos");
}

bool CircleMoveFlying::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02547b50u, this, heap);
}

void CircleMoveFlying::leave_() { botw::abi::call<void>(0x025482b8u, this); }

bool CircleMoveFlying::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b864u, 0x1048b860u, 0x100dba34u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b85cu, 0x1048b858u, 0x100dba24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dba14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dba04u>>(type);
}

BOTW_EXPORT(0x02548c98, &CircleMoveFlying::loadParams_);

BOTW_EXPORT(0x02548c34, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02547afcu>);
BOTW_EXPORT(0x02548c88, &CircleMoveFlying::init_);
BOTW_EXPORT(0x02548c94, &CircleMoveFlying::leave_);
BOTW_EXPORT(0x02548eb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02548efc, &CircleMoveFlying::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
