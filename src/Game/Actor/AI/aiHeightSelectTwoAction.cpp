// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHeightSelectTwoAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool HeightSelectTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c564u, 0x1048c568u, 0x1010db08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010daf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010dae8u>>(type);
}

void HeightSelectTwoAction::leave_() {}

void HeightSelectTwoAction::loadParams_() {
    getStaticParam(&mSelectCheckInterval_s, "SelectCheckInterval");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mHeightMax_s, "HeightMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool HeightSelectTwoAction::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool HeightSelectTwoAction::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026a7d3c, &HeightSelectTwoAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026a70a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026a761c, &HeightSelectTwoAction::leave_);
BOTW_EXPORT(0x026a7620, &HeightSelectTwoAction::loadParams_);

BOTW_EXPORT(0x026a7df8, &HeightSelectTwoAction::isFinished);
BOTW_EXPORT(0x026a7e34, &HeightSelectTwoAction::isFailed);

} // namespace uking::ai
