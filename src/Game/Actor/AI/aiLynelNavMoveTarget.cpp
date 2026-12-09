// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelNavMoveTarget.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LynelNavMoveTarget::loadParams_() {
    botw::abi::call<void>(0x02745a48u, this); // base::loadParams_
    getStaticParam(&mStopGear_s, "StopGear");
    getStaticParam(&mCliffCheckDist_s, "CliffCheckDist");
}

bool LynelNavMoveTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02744ab8u, this, heap);
}

void LynelNavMoveTarget::leave_() { botw::abi::call<void>(0x027459a0u, this); }

bool LynelNavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb0cu, 0x1048cb10u, 0x101229dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cb08u, 0x1048cb04u, 0x101229ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101229bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101229acu>>(type);
}

BOTW_EXPORT(0x02746e90, &LynelNavMoveTarget::loadParams_);

BOTW_EXPORT(0x027464b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02744a64u>);
BOTW_EXPORT(0x02746504, &LynelNavMoveTarget::init_);
BOTW_EXPORT(0x02746e8c, &LynelNavMoveTarget::leave_);
BOTW_EXPORT(0x027470b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02747100, &LynelNavMoveTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02746440, (&constructAiZero<LynelNavMoveTarget, 0x027449a4u, 0x10122a90u, 0x8u>));

} // namespace uking::ai
