// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseEatCarriedItem.h"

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

BOTW_EXPORT(0x0227ff84, &HorseEatCarriedItem::loadParams_);

BOTW_EXPORT(0x0227f860, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227f8b4, &HorseEatCarriedItem::init_);
BOTW_EXPORT(0x022805f0, &HorseEatCarriedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
