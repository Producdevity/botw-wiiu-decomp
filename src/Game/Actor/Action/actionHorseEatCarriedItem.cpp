// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseEatCarriedItem.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void HorseEatCarriedItem::loadParams_() {
    getStaticParam(&mThresholdForEat_s, "ThresholdForEat");
    getStaticParam(&mCarriedItemPosRTYOffset_s, "CarriedItemPosRTYOffset");
    getStaticParam(&mCarriedItemPosRTYWidth_s, "CarriedItemPosRTYWidth");
    getStaticParam(&mDelayFrames_s, "DelayFrames");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool HorseEatCarriedItem::init_(sead::Heap* heap) { return true; }

bool HorseEatCarriedItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048942cu, 0x10489428u, 0x1006bce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006bcd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006bcc0u>>(type);
}

void HorseEatCarriedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x424, params);
    if (res_1 != 0) {
        botw::abi::call<void>(0x032fe034u, (res_1 + 8u), detail::globalPtr(0x1054d6d0u), 0u);
        detail::writeField<u8>(this, 0x24, static_cast<u8>(1u));
        botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(this, 0x2c),
                              detail::globalPtr(0x10549fecu));
        return;
    }
    detail::setFailed(this);
}

void HorseEatCarriedItem::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x032fdfbcu, (res_1 + 8u), 0u);
}

BOTW_EXPORT(0x0227f8bc, &HorseEatCarriedItem::enter_);
BOTW_EXPORT(0x0227ff40, &HorseEatCarriedItem::leave_);
BOTW_EXPORT(0x0227ff84, &HorseEatCarriedItem::loadParams_);

BOTW_EXPORT(0x0227f860, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227f8b4, &HorseEatCarriedItem::init_);
BOTW_EXPORT(0x022805f0, &HorseEatCarriedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
