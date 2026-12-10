// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSlide.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerSlide::loadParams_() {
    getStaticParam(&mUpKeyInvalidTime_s, "UpKeyInvalidTime");
    getStaticParam(&mFrontSlideMaxSpeedF_s, "FrontSlideMaxSpeedF");
    getStaticParam(&mBackSlideMaxSpeedF_s, "BackSlideMaxSpeedF");
    getStaticParam(&mLimitAngleDegStart_s, "LimitAngleDegStart");
    getStaticParam(&mMaxSlipSpeed_s, "MaxSlipSpeed");
    getStaticParam(&mSlipSpeedAdd_s, "SlipSpeedAdd");
    getStaticParam(&mSlipSpeedDec_s, "SlipSpeedDec");
    getStaticParam(&mEffectContTime_s, "EffectContTime");
}

bool PlayerSlide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490020u, 0x104910c0u, 0x101d8690u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8680u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8650u>>(type);
}

bool PlayerSlide::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    if (val_1 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
    u32 res_3 = botw::abi::call<u32>(0x02de42bcu, val_2, 2u);
    if (res_3 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02cd4b68, &PlayerSlide::isChangeable);
BOTW_EXPORT(0x02cd57cc, &PlayerSlide::loadParams_);

BOTW_EXPORT(0x02cd5bc4, &PlayerSlide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd5d04, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
