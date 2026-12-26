// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWolfLinkAmiiboWarp.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WolfLinkAmiiboWarp::loadParams_() { getDynamicParam(&mTargetPos_d, "TargetPos"); }

bool WolfLinkAmiiboWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b058u, 0x1048b05cu, 0x100be3a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be354u>>(type);
}

bool WolfLinkAmiiboWarp::handleAck_(const ksys::MessageAck& ack) {
    constexpr u32 kWarpMessage = 0x080000a8u;
    constexpr s32 kGetType = 0x2c;
    const auto* type = detail::vcallAt<const void*>(&ack, 0x00, kGetType);
    if (detail::readField<u32>(type, 0) != kWarpMessage)
        return false;
    detail::setFinished(this);
    return true;
}

BOTW_EXPORT(0x0246daec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246dc10, &WolfLinkAmiiboWarp::loadParams_);
BOTW_EXPORT(0x0246e2a0, &WolfLinkAmiiboWarp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0246dd78, &WolfLinkAmiiboWarp::handleAck_);

} // namespace uking::action
