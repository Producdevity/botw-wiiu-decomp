// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemyNoHeadWait.h"

namespace uking::ai {

bool StalEnemyNoHeadWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc2cu, 0x1048dc28u, 0x1015d110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015d100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015d0f0u>>(type);
}

bool StalEnemyNoHeadWait::init_(sead::Heap* heap) { return true; }

void StalEnemyNoHeadWait::leave_() {}

void StalEnemyNoHeadWait::loadParams_() {
    getStaticParam(&mRebootDistance_s, "RebootDistance");
    getStaticParam(&mRebootTimer_s, "RebootTimer");
    getDynamicParam(&mIsExistLivingHead_d, "IsExistLivingHead");
    getDynamicParam(&mIsExistActiveActor_d, "IsExistActiveActor");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028efb0c, &StalEnemyNoHeadWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028ee454, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028ee4a8, &StalEnemyNoHeadWait::init_);
BOTW_EXPORT(0x028eee50, &StalEnemyNoHeadWait::leave_);
BOTW_EXPORT(0x028eee54, &StalEnemyNoHeadWait::loadParams_);

} // namespace uking::ai
