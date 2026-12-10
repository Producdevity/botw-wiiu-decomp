// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideOneTimeASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HorseRideOneTimeASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489558u, 0x1048955cu, 0x1006e8e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006e8d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006e8c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006e8b8u>>(type);
}

bool HorseRideOneTimeASPlay::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}
void HorseRideOneTimeASPlay::leave_() { botw::abi::tail_call<void>(0x02296adcu, this); }

void HorseRideOneTimeASPlay::loadParams_() {
    botw::abi::call<void>(0x02296ae0u, this);
    getStaticParam(&mIgnoreSameAS_s, "IgnoreSameAS");
    getStaticParam(&mASName_s, "ASName");
}

void HorseRideOneTimeASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02296ad4u, this, params);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x1c);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIgnoreSameAS_s), 0x0);
    botw::abi::call<void>(0x02296894u, this, val_1, val_2);
}

void HorseRideOneTimeASPlay::calc_() {
    botw::abi::call<void>(0x02296ad8u, this);
    u32 res_1 = botw::abi::call<u32>(0x02296aa0u, this);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02299f34, &HorseRideOneTimeASPlay::enter_);
BOTW_EXPORT(0x02299f88, &HorseRideOneTimeASPlay::calc_);
BOTW_EXPORT(0x02299fd0, &HorseRideOneTimeASPlay::loadParams_);
BOTW_EXPORT(0x02299f30, &HorseRideOneTimeASPlay::init_);
BOTW_EXPORT(0x02299fcc, &HorseRideOneTimeASPlay::leave_);
BOTW_EXPORT(0x02299edc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229a0ec, &HorseRideOneTimeASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
