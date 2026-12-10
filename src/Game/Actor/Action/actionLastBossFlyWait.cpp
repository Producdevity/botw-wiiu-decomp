// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossFlyWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void LastBossFlyWait::loadParams_() {
    getStaticParam(&mDamageCounter_s, "DamageCounter");
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mMoveRate_s, "MoveRate");
    getStaticParam(&mEndTime_s, "EndTime");
    getStaticParam(&mEndTimeRandRange_s, "EndTimeRandRange");
    getStaticParam(&mBaseYOffset_s, "BaseYOffset");
    getStaticParam(&mIsChemicalOff_s, "IsChemicalOff");
    getStaticParam(&mWaitAS_s, "WaitAS");
    getDynamicParam(&mIsResetEndTime_d, "IsResetEndTime");
}

bool LastBossFlyWait::init_(sead::Heap* heap) { return true; }

bool LastBossFlyWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898d4u, 0x104898d8u, 0x10077598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077578u>>(type);
}

bool LastBossFlyWait::isChangeable() const { return true; }

void LastBossFlyWait::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x022d11f8, &LastBossFlyWait::leave_);
BOTW_EXPORT(0x022d1254, &LastBossFlyWait::loadParams_);

BOTW_EXPORT(0x022d0e88, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022d0edc, &LastBossFlyWait::init_);
BOTW_EXPORT(0x022d1a18, &LastBossFlyWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022d1ad4, &LastBossFlyWait::isChangeable);

} // namespace uking::action
