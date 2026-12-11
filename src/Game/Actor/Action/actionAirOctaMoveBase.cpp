// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaMoveBase.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>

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

void AirOctaMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    mPhase = (std::bit_cast<f32>((r >> 9) | 0x3f800000u) - 1.0f) * 3.1415927410125732f;
    botw::abi::call<void>(0x020ba900u, this);
    const auto* s1 =
        detail::ptrOf(*reinterpret_cast<const gptr<const char>*>(detail::globalPtr(0x10462ff0u)));
    botw::GuestLocal<sead::SafeString> str1(s1);
    botw::abi::call<void>(0x03124a4cu, mKeyA, str1.ptr());
    const auto* s2 =
        detail::ptrOf(*reinterpret_cast<const gptr<const char>*>(detail::globalPtr(0x10462ff4u)));
    botw::GuestLocal<sead::SafeString> str2(s2);
    botw::abi::call<void>(0x03124a4cu, mKeyB, str2.ptr());
    botw::abi::call<void>(0x0379888cu, detail::ptrOf(mActor), mKeyA, 0u);
    botw::abi::call<void>(0x0379888cu, detail::ptrOf(mActor), mKeyB, 0u);
}

void AirOctaMoveBase::leave_() {
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x4c));
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0xc0));
}

BOTW_EXPORT(0x020ba91c, &AirOctaMoveBase::enter_);
BOTW_EXPORT(0x020bb418, &AirOctaMoveBase::leave_);
BOTW_EXPORT(0x020bb458, &AirOctaMoveBase::loadParams_);

BOTW_EXPORT(0x020ba8f8, &AirOctaMoveBase::init_);
BOTW_EXPORT(0x020bbdb0, &AirOctaMoveBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
