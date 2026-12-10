// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFixedAngleVacuumShootTarget.h"

#include "Game/Actor/Action/actionCommon.h"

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

void ForkFixedAngleVacuumShootTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkFixedAngleVacuumShootTarget::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x47u, 0u, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x02203f40u, this);
}

BOTW_EXPORT(0x02203ab0, &ForkFixedAngleVacuumShootTarget::enter_);
BOTW_EXPORT(0x022040c0, &ForkFixedAngleVacuumShootTarget::calc_);
BOTW_EXPORT(0x022046a0, &ForkFixedAngleVacuumShootTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02203a54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02203aa8, &ForkFixedAngleVacuumShootTarget::init_);
BOTW_EXPORT(0x02204110, &ForkFixedAngleVacuumShootTarget::leave_);
BOTW_EXPORT(0x02204114, &ForkFixedAngleVacuumShootTarget::loadParams_);

} // namespace uking::action
