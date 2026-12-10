// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossAvoid.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossAvoid::loadParams_() {
    getStaticParam(&mAvoidEndTime_s, "AvoidEndTime");
    getStaticParam(&mAvoidMoveSpeed_s, "AvoidMoveSpeed");
    getDynamicParam(&mAvoidDist_d, "AvoidDist");
    getDynamicParam(&mIsAvoidHorizon_d, "IsAvoidHorizon");
    getDynamicParam(&mIsSlerp_d, "IsSlerp");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAvoidVec_d, "AvoidVec");
    getDynamicParam(&mPlayerPos_d, "PlayerPos");
}

bool SiteBossAvoid::init_(sead::Heap* heap) { return true; }

bool SiteBossAvoid::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6b0u, 0x1048a6acu, 0x100a0080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0060u>>(type);
}

void SiteBossAvoid::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x023bcaec, &SiteBossAvoid::leave_);
BOTW_EXPORT(0x023bcb24, &SiteBossAvoid::loadParams_);

BOTW_EXPORT(0x023bc3e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023bc434, &SiteBossAvoid::init_);
BOTW_EXPORT(0x023bd8b4, &SiteBossAvoid::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
