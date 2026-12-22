// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShelterFromRain.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ShelterFromRain::destroy(ShelterFromRain* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1009d138u);
#endif
    detail::writeField<u32>(self, 0x18, 0x1009d248u);

    void* buf = detail::readPtr(self, 0x24);
    if (buf != nullptr) {
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u), buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, buf);
        detail::writeField<u32>(self, 0x20, 0u);
        detail::writeField<u32>(self, 0x24, 0u);
    }

    detail::writeField<u32>(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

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

bool ShelterFromRain::handleMessage_(const ksys::Message* message) {
    if (!message)
        return false;
    const auto* msg_type = detail::vcallAt<const be<u32>*>(message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) != 0x08000076u)
        return false;
    mIsInRain = 0;
    return true;
}

bool ShelterFromRain::handleAck_(const ksys::MessageAck* ack) {
    if (!ack)
        return false;
    const auto* msg_type = detail::vcallAt<const be<u32>*>(ack, 0x00, 0x2c);
    if (static_cast<u32>(*msg_type) != 0x08000075u)
        return false;
    if (detail::vcallAt<s32>(ack, 0x00, 0x14) == 0)
        return false;
    if (detail::vcallAt<s32>(ack, 0x00, 0x1c) == 0)
        return false;
    mIsInRain = 1u;
    return true;
}

BOTW_EXPORT(0x023ac394, &ShelterFromRain::destroy);
BOTW_EXPORT(0x023ac7c8, &ShelterFromRain::calc_);
BOTW_EXPORT(0x023ac7c4, &ShelterFromRain::enter_);
BOTW_EXPORT(0x023ac800, &ShelterFromRain::loadParams_);
BOTW_EXPORT(0x023ac840, &ShelterFromRain::handleMessage_);
BOTW_EXPORT(0x023ac8b8, &ShelterFromRain::handleAck_);

BOTW_EXPORT(0x023ac7fc, &ShelterFromRain::leave_);
BOTW_EXPORT(0x023aca8c, &ShelterFromRain::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
