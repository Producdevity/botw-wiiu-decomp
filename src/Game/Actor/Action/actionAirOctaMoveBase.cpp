// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaMoveBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AirOctaMoveBase::loadParams_() {
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mGoalInSuccessEnd_s, "GoalInSuccessEnd");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

bool AirOctaMoveBase::init_(sead::Heap* heap) { return true; }

bool AirOctaMoveBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872d0u, 0x104872ccu, 0x10015ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015a90u>>(type);
}

void AirOctaMoveBase::leave_() {
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x4c));
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0xc0));
}

BOTW_EXPORT(0x020bb418, &AirOctaMoveBase::leave_);
BOTW_EXPORT(0x020bb458, &AirOctaMoveBase::loadParams_);

BOTW_EXPORT(0x020ba8f8, &AirOctaMoveBase::init_);
BOTW_EXPORT(0x020bbdb0, &AirOctaMoveBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
