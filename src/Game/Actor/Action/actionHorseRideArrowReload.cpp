// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideArrowReload.h"

namespace uking::action {

bool HorseRideArrowReload::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489510u, 0x10489514u, 0x1006d6c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006d6b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006d6a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006d698u>>(type);
}

bool HorseRideArrowReload::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}

void HorseRideArrowReload::loadParams_() {
    botw::abi::call<void>(0x02296ae0u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02295b64, &HorseRideArrowReload::loadParams_);
BOTW_EXPORT(0x022958dc, &HorseRideArrowReload::init_);
BOTW_EXPORT(0x02295888, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x02295ff8, &HorseRideArrowReload::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
