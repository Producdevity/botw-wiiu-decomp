// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBeamOnFloor.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GanonBeamOnFloor::loadParams_() {
    botw::abi::call<void>(0x02724aa4u,
                          this); // uking::ai::LastBossShootNormalArrowRoot::loadParams_
    getStaticParam(&mTurnStartAng_s, "TurnStartAng");
    getStaticParam(&mKeepMinDist_s, "KeepMinDist");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mWalkAS_s, "WalkAS");
    getStaticParam(&mTurnAS_s, "TurnAS");
}

bool GanonBeamOnFloor::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027231fcu, this, heap);
}

void GanonBeamOnFloor::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027233b4u, this, params);
    mIsWalking = false;
    mIsTurning = false;
    mFlags.set(Flag_Changeable);
}

bool GanonBeamOnFloor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0d8u, 0x1048c0d4u, 0x100fc1bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c0d0u, 0x1048c0ccu, 0x100fc19cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fc18cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fc17cu>>(type);
}

BOTW_EXPORT(0x02635fb0, &GanonBeamOnFloor::loadParams_);

BOTW_EXPORT(0x02635828, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02722ee0u>);
BOTW_EXPORT(0x0263587c, &GanonBeamOnFloor::init_);
BOTW_EXPORT(0x02635880, &GanonBeamOnFloor::enter_);
BOTW_EXPORT(0x0263637c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026363c4, &GanonBeamOnFloor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
