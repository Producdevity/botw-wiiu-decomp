// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseSwimAction.h"

namespace uking::action {

bool HorseSwimAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdf0u, 0x10492d04u, 0x102a9090u>,
        sead::RuntimeTypeInfo::TypeNode<0x104895a0u, 0x104895a4u, 0x102a9000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8fe0u>>(type);
}

bool HorseSwimAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d17f4u, this, heap);
}

void HorseSwimAction::loadParams_() {
    botw::abi::call<void>(0x032d2510u, this); // base::loadParams_
    getStaticParam(&mLandSearchRadius_s, "LandSearchRadius");
    getStaticParam(&mLandSearchNormalCos_s, "LandSearchNormalCos");
    getStaticParam(&mLandSearchMinArea_s, "LandSearchMinArea");
    getStaticParam(&mLandSearchIntervalFrames_s, "LandSearchIntervalFrames");
    getStaticParam(&mResolvePenetrationRadiusScale_s, "ResolvePenetrationRadiusScale");
    getStaticParam(&mResolvePenetrationSearchRadius_s, "ResolvePenetrationSearchRadius");
}

BOTW_EXPORT(0x032d1454, &HorseSwimAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d07d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d17a0u>);
BOTW_EXPORT(0x032d082c, &HorseSwimAction::init_);
BOTW_EXPORT(0x032d1264, &HorseSwimAction::loadParams_);

} // namespace uking::action
