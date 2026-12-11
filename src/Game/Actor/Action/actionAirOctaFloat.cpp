// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaFloat.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AirOctaFloat::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872d8u, 0x104872d4u, 0x1001565cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104872d0u, 0x104872ccu, 0x1001564cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001563cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001562cu>>(type);
}

bool AirOctaFloat::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020ba8f8u, this, heap);
}
void AirOctaFloat::leave_() { botw::abi::tail_call<void>(0x020bb418u, this); }
namespace {

struct AirOctaFloatPayload {
    be<s32> mKind{};
    BOTW_PAD(0x04, 0x08);
    be<f32> mValue{};
};
BOTW_CHECK_OFFSET(AirOctaFloatPayload, mKind, 0x00);
BOTW_CHECK_OFFSET(AirOctaFloatPayload, mValue, 0x0c);

} // namespace

void AirOctaFloat::loadParams_() { botw::abi::tail_call<void>(0x020bb458u, this); }

bool AirOctaFloat::handleMessage_(const ksys::Message& message) {
    const auto* msg_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) != 0x080000c8u)
        return false;
    const auto* payload = detail::vcallAt<const AirOctaFloatPayload*>(&message, 0x00, 0x2c);
    if (!payload || static_cast<s32>(payload->mKind) != 12)
        return false;
    mFloatHeight = static_cast<f32>(payload->mValue);
    return true;
}

void AirOctaFloat::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020ba91cu, this);
    u32 res_1 = botw::abi::call<u32>(0x020ba9ecu, this);
    if (res_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x0378da88u, (res_1 + 0x10u));
    if (res_2 != 0) {
        detail::writeField<f32>(this, 0x140, 0.00499999989f);
        detail::writeField<f32>(this, 0x13c, 1.70000005f);
        detail::writeField<f32>(this, 0x138, 0.00499999989f);
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x10549dd0u);
    detail::writePtr(this, 0x138, gval_3);
    auto* gval_4 = detail::readGlobalPtr(0x10549dd4u);
    detail::writePtr(this, 0x13c, gval_4);
    auto* gval_5 = detail::readGlobalPtr(0x10549dd8u);
    detail::writePtr(this, 0x140, gval_5);
}

BOTW_EXPORT(0x020b6084, &AirOctaFloat::enter_);
BOTW_EXPORT(0x020b6080, &AirOctaFloat::init_);
BOTW_EXPORT(0x020b6354, &AirOctaFloat::leave_);
BOTW_EXPORT(0x020b6358, &AirOctaFloat::loadParams_);
BOTW_EXPORT(0x020b635c, &AirOctaFloat::handleMessage_);
BOTW_EXPORT(0x020b602c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020ba87cu>);
BOTW_EXPORT(0x020b7498, &AirOctaFloat::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
