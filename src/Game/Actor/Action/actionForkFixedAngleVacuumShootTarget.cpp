// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFixedAngleVacuumShootTarget.h"

namespace uking::action {

bool ForkFixedAngleVacuumShootTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ab0u, 0x10488aacu, 0x10052400u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100523f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100523e0u>>(type);
}

bool ForkFixedAngleVacuumShootTarget::init_(sead::Heap* heap) { return true; }

void ForkFixedAngleVacuumShootTarget::leave_() {}

void ForkFixedAngleVacuumShootTarget::loadParams_() {
    getStaticParam(&mShootSpeedMin_s, "ShootSpeedMin");
    getStaticParam(&mShootSpeedMax_s, "ShootSpeedMax");
    getStaticParam(&mAngle_s, "Angle");
    getStaticParam(&mMaxNoiseDist_s, "MaxNoiseDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getStaticParam(&mIsReuseBullet_s, "IsReuseBullet");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mPartsKey_s, "PartsKey");
    getStaticParam(&mShootOffset_s, "ShootOffset");
    getStaticParam(&mShootRotate_s, "ShootRotate");
    getStaticParam(&mShootRotSpeed_s, "ShootRotSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x022046a0, &ForkFixedAngleVacuumShootTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02203a54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02203aa8, &ForkFixedAngleVacuumShootTarget::init_);
BOTW_EXPORT(0x02204110, &ForkFixedAngleVacuumShootTarget::leave_);
BOTW_EXPORT(0x02204114, &ForkFixedAngleVacuumShootTarget::loadParams_);

} // namespace uking::action
