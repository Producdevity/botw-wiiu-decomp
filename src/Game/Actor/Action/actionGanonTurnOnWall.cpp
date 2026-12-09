// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonTurnOnWall.h"

namespace uking::action {

void GanonTurnOnWall::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GanonTurnOnWall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fe8u, 0x10488fe4u, 0x10060e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060e04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10060df4u>>(type);
}

BOTW_EXPORT(0x0224b8e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0224bf3c, &GanonTurnOnWall::loadParams_);
BOTW_EXPORT(0x0224c4fc, &GanonTurnOnWall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
