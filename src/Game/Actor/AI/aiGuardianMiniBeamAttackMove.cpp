// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBeamAttackMove.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GuardianMiniBeamAttackMove::leave_() {
    botw::abi::call<void>(0x0378c734u, &mBeamHandle);
    botw::abi::call<void>(0x029509acu, rawPtr(mActor));
}

void GuardianMiniBeamAttackMove::loadParams_() {
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mBeamSpeed_s, "BeamSpeed");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTargetDistOffset_s, "TargetDistOffset");
}

bool GuardianMiniBeamAttackMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c480u, 0x1048c47cu, 0x10108ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10108ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10108ec0u>>(type);
}

bool GuardianMiniBeamAttackMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x02685fe8, &GuardianMiniBeamAttackMove::leave_);
BOTW_EXPORT(0x02686020, &GuardianMiniBeamAttackMove::loadParams_);

BOTW_EXPORT(0x02686790, &GuardianMiniBeamAttackMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0268684c, &GuardianMiniBeamAttackMove::isChangeable);

} // namespace uking::ai
