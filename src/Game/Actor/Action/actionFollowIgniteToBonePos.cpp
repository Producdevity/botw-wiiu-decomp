// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFollowIgniteToBonePos.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FollowIgniteToBonePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f54u, 0x10486f58u, 0x1000dcfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x1000dcecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000dcdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000dcccu>>(type);
}

void FollowIgniteToBonePos::calc_() {
    botw::abi::call<void>(0x020ebf44u, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x70), 0x8, 0x4c);
}

void FollowIgniteToBonePos::leave_() {
    botw::abi::call<void>(0x020ec0a4u, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x70), 0x8, 0x54);
}

bool FollowIgniteToBonePos::handleMessage_(const ksys::Message& message) {
    return detail::vcallAt<bool>(detail::fieldPtr(this, 0x70), 0x8, 0x64, &message);
}

BOTW_EXPORT(0x0207b25c, &FollowIgniteToBonePos::calc_);
BOTW_EXPORT(0x0207b29c, &FollowIgniteToBonePos::leave_);
BOTW_EXPORT(0x0207b3cc, &FollowIgniteToBonePos::handleMessage_);
BOTW_EXPORT(0x0207b7c8, &FollowIgniteToBonePos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
