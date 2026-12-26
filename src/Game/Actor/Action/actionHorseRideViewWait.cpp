// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideViewWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HorseRideViewWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489560u, 0x10489564u, 0x1006f610u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006f600u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f5f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f5e0u>>(type);
}

bool HorseRideViewWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}

void HorseRideViewWait::loadParams_() {
    botw::abi::call<void>(0x02296ae0u, this);
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseRideViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02296ad4u, this, params);
    void* ptr_1 = detail::readPtr(this, 0x1c);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        mFlags.set(Flag_Changeable);
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_5 = detail::readField<u32>(this, 0x1c);
    botw::abi::call<void>(0x02296894u, this, val_5, 1u);
    mFlags.set(Flag_Changeable);
}

void HorseRideViewWait::calc_() {
    botw::abi::call<void>(0x02296ad8u, this);
    botw::abi::call<void>(0x02950718u, detail::ptrOf(mActor), detail::ptrOf(mTargetPos_d));
}

void HorseRideViewWait::leave_() {
    botw::abi::call<void>(0x02296adcu, this);
    botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0229cbcc, &HorseRideViewWait::enter_);
BOTW_EXPORT(0x0229cc40, &HorseRideViewWait::calc_);
BOTW_EXPORT(0x0229cc78, &HorseRideViewWait::leave_);
BOTW_EXPORT(0x0229ccac, &HorseRideViewWait::loadParams_);
BOTW_EXPORT(0x0229cbc8, &HorseRideViewWait::init_);
BOTW_EXPORT(0x0229cb74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229d120, &HorseRideViewWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
