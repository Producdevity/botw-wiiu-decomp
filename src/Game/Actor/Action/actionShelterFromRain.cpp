// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShelterFromRain.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ShelterFromRain::loadParams_() {
    getMapUnitParam(&mShelterFromRainTagType_m, "ShelterFromRainTagType");
}

void ShelterFromRain::leave_() {}

bool ShelterFromRain::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5bcu, 0x1048a5c0u, 0x1009d0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1009d0e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d0d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d0c8u>>(type);
}

void ShelterFromRain::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}

void ShelterFromRain::calc_() {
    botw::abi::call<void>(0x0327eed4u, this);
    detail::writeField<u8>(this, 0x29, static_cast<u8>(0u));
}

BOTW_EXPORT(0x023ac7c8, &ShelterFromRain::calc_);
BOTW_EXPORT(0x023ac7c4, &ShelterFromRain::enter_);
BOTW_EXPORT(0x023ac800, &ShelterFromRain::loadParams_);

BOTW_EXPORT(0x023ac7fc, &ShelterFromRain::leave_);
BOTW_EXPORT(0x023aca8c, &ShelterFromRain::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
