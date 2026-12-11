#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiTargetActorDistanceSelect.h"

namespace uking::ai {

bool TargetActorDistanceSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0291f1d8u, this, heap);
}

void TargetActorDistanceSelect::calc_() {
    auto* target = botw::abi::call<void*>(0x0294bf4cu, rawPtr(mActor));
    if (!botw::abi::call<bool>(0x0378da88u, target))
        aiSetFailed(this);
    botw::abi::call<void>(0x0291f3f4u, this);
}

void TargetActorDistanceSelect::leave_() { botw::abi::call<void>(0x0291f754u, this); }

bool TargetActorDistanceSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de24u, 0x1048de28u, 0x1016466cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048de1cu, 0x1048de20u, 0x1016465cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016464cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016463cu>>(type);
}

bool TargetActorDistanceSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

bool TargetActorDistanceSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

void TargetActorDistanceSelect::loadParams_() { botw::abi::call<void>(0x0291f758u, this); }

BOTW_EXPORT(0x02918158, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0291f184u>);
BOTW_EXPORT(0x029181ac, &TargetActorDistanceSelect::init_);
BOTW_EXPORT(0x029181b4, &TargetActorDistanceSelect::calc_);
BOTW_EXPORT(0x02918200, &TargetActorDistanceSelect::leave_);
BOTW_EXPORT(0x02918670, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029186ac, &aiPostLeave);
BOTW_EXPORT(0x02918780, &TargetActorDistanceSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x029186b8, &TargetActorDistanceSelect::isFailed);
BOTW_EXPORT(0x0291871c, &TargetActorDistanceSelect::isFinished);

BOTW_EXPORT(0x02918204, &TargetActorDistanceSelect::loadParams_);

} // namespace uking::ai
