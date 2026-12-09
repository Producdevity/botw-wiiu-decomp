// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalRoam.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AnimalRoam::loadParams_() {
    botw::abi::call<void>(0x024da454u, this); // uking::ai::AnimalRndMove::loadParams_
    getStaticParam(&mFinishChangeCount_s, "FinishChangeCount");
    getStaticParam(&mLimitRadius_s, "LimitRadius");
    getStaticParam(&mChangeWaitRate_s, "ChangeWaitRate");
    getStaticParam(&mFramesStuckOnTerrainAction_s, "FramesStuckOnTerrainAction");
    getStaticParam(&mIsSendGoalPos_s, "IsSendGoalPos");
    getStaticParam(&mCheckValidStartPos_s, "CheckValidStartPos");
    getStaticParam(&mCheckLOS_s, "CheckLOS");
}

bool AnimalRoam::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x024da3ecu, this, heap); }

void AnimalRoam::leave_() { botw::abi::call<void>(0x024da450u, this); }

bool AnimalRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2f0u, 0x1048b2ecu, 0x100cae70u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2a0u, 0x1048b29cu, 0x100cae60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cae50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cae40u>>(type);
}

BOTW_EXPORT(0x024db87c, &AnimalRoam::loadParams_);

BOTW_EXPORT(0x024db4c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024da398u>);
BOTW_EXPORT(0x024db518, &AnimalRoam::init_);
BOTW_EXPORT(0x024db878, &AnimalRoam::leave_);
BOTW_EXPORT(0x024dca08, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024dca50, &AnimalRoam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
