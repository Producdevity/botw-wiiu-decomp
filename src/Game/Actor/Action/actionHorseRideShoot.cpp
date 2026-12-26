// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideShoot.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void HorseRideShoot::loadParams_() {
    botw::abi::call<void>(0x02296ae0u, this); // base::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mOffsetRangeMin_s, "OffsetRangeMin");
    getStaticParam(&mOffsetRangeMax_s, "OffsetRangeMax");
    getStaticParam(&mOffsetRateByDist_s, "OffsetRateByDist");
    getStaticParam(&mOffsetRangeMinOutOfScreen_s, "OffsetRangeMinOutOfScreen");
    getStaticParam(&mOffsetRangeMaxOutOfScreen_s, "OffsetRangeMaxOutOfScreen");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool HorseRideShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048957cu, 0x10489578u, 0x1006f060u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006f050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f030u>>(type);
}

bool HorseRideShoot::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}

void HorseRideShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02296ad4u, this, params);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x30);
    botw::abi::call<void>(0x02296894u, this, val_1, 1u);
    botw::abi::call<void>(0x02296854u, this, detail::ptrOf(mTargetPos_d));
    detail::writeField<u8>(this, 0x3c, static_cast<u8>(0u));
}

void HorseRideShoot::leave_() {
    botw::abi::call<void>(0x0295083cu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x0229685cu, this);
    botw::abi::call<void>(0x02296adcu, this);
}

BOTW_EXPORT(0x0229b2c4, &HorseRideShoot::enter_);
BOTW_EXPORT(0x0229b928, &HorseRideShoot::leave_);
BOTW_EXPORT(0x0229b2c0, &HorseRideShoot::init_);
BOTW_EXPORT(0x0229b968, &HorseRideShoot::loadParams_);

BOTW_EXPORT(0x0229b26c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229c050, &HorseRideShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
