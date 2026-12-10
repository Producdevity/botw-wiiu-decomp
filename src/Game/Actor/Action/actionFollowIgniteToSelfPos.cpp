// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFollowIgniteToSelfPos.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FollowIgniteToSelfPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488714u, 0x10488718u, 0x100492c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x100492b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100492a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049298u>>(type);
}

bool FollowIgniteToSelfPos::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x020eba98u, this, heap);
    if (res_1 != 0) {
        u32 res_2 = detail::vcallAt<u32>(detail::fieldPtr(this, 0x4c), 0x8, 0x3c, heap);
        return (res_2) != 0;
    }
    return false;
}

void FollowIgniteToSelfPos::calc_() {
    botw::abi::call<void>(0x020ebf44u, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x4c), 0x8, 0x4c);
}

void FollowIgniteToSelfPos::leave_() {
    botw::abi::call<void>(0x020ec0a4u, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x4c), 0x8, 0x54);
}

bool FollowIgniteToSelfPos::handleMessage_(const ksys::Message& message) {
    return detail::vcallAt<bool>(detail::fieldPtr(this, 0x4c), 0x8, 0x64, &message);
}

BOTW_EXPORT(0x021dc878, &FollowIgniteToSelfPos::init_);
BOTW_EXPORT(0x021dc944, &FollowIgniteToSelfPos::calc_);
BOTW_EXPORT(0x021dc984, &FollowIgniteToSelfPos::leave_);
BOTW_EXPORT(0x021dca04, &FollowIgniteToSelfPos::handleMessage_);
BOTW_EXPORT(0x021dcaf0, &FollowIgniteToSelfPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
