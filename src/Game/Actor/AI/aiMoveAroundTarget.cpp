// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveAroundTarget.h"

namespace uking::ai {

bool MoveAroundTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccf0u, 0x1048ccecu, 0x1012a288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012a278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012a268u>>(type);
}

bool MoveAroundTarget::init_(sead::Heap* heap) { return true; }

void MoveAroundTarget::leave_() {}

void MoveAroundTarget::loadParams_() {
    getStaticParam(&mTurnTimeBase_s, "TurnTimeBase");
    getStaticParam(&mTurnTimeRand_s, "TurnTimeRand");
    getStaticParam(&mStartRange_s, "StartRange");
    getStaticParam(&mEndRange_s, "EndRange");
    getStaticParam(&mChangeRangeRate_s, "ChangeRangeRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02775764, &MoveAroundTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02773ccc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02773d20, &MoveAroundTarget::init_);
BOTW_EXPORT(0x02774fc4, &MoveAroundTarget::leave_);
BOTW_EXPORT(0x02774fc8, &MoveAroundTarget::loadParams_);

} // namespace uking::ai
