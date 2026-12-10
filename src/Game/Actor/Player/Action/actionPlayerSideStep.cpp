// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSideStep.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerSideStep::loadParams_() {
    getStaticParam(&mSpeedF_s, "SpeedF");
    getStaticParam(&mHeight_s, "Height");
    getStaticParam(&mFSpeedF_s, "FSpeedF");
    getStaticParam(&mFHeight_s, "FHeight");
    getStaticParam(&mUHeight_s, "UHeight");
    getStaticParam(&mNoDamageTime_s, "NoDamageTime");
    getStaticParam(&mJustAvoidTime_s, "JustAvoidTime");
    getStaticParam(&mForceSlowTime_s, "ForceSlowTime");
    getStaticParam(&mMySlowStartFrame_s, "MySlowStartFrame");
}

bool PlayerSideStep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490004u, 0x104910a4u, 0x101d7b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7ae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7ad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7ac8u>>(type);
}

bool PlayerSideStep::isChangeable() const { return true; }

bool PlayerSideStep::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a9);
    if (val_2 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    return ((1u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02cd033c, &PlayerSideStep::isFinished);
BOTW_EXPORT(0x02cd164c, &PlayerSideStep::loadParams_);

BOTW_EXPORT(0x02cd1a58, &PlayerSideStep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd1b98, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cd1bec, &PlayerSideStep::isChangeable);

} // namespace uking::action
