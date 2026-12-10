// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeredNeckSpin.h"

namespace uking::action {

void TimeredNeckSpin::loadParams_() {
    botw::abi::call<void>(0x02309b98u, this); // uking::action::NeckSpin::loadParams_
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mSpinSpeedRatio_s, "SpinSpeedRatio");
    getStaticParam(&mInitSpinSpeed_s, "InitSpinSpeed");
}

bool TimeredNeckSpin::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac9cu, 0x1048aca0u, 0x100b2910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487964u, 0x10487968u, 0x100b2900u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x100b28f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b28e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b28d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b28c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b28b0u>>(type);
}

void TimeredNeckSpin::leave_() { botw::abi::tail_call<void>(0x02309b60u, this); }

BOTW_EXPORT(0x0242afa0, &TimeredNeckSpin::leave_);
BOTW_EXPORT(0x0242afa4, &TimeredNeckSpin::loadParams_);

BOTW_EXPORT(0x0242b120, &TimeredNeckSpin::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
