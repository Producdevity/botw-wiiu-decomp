// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFollowAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FollowAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886f4u, 0x104886f8u, 0x10048dd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x10048da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10048d90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10048d80u>>(type);
}

bool FollowAttack::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x020eba98u, this, heap);
    if (res_1 != 0) {
        detail::vcallAt<void>(detail::fieldPtr(this, 0x4c), 0x8, 0x3c, heap);
        return true;
    }
    return false;
}

void FollowAttack::calc_() {
    botw::abi::call<void>(0x020ebf44u, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x4c), 0x8, 0x4c);
}

void FollowAttack::leave_() {
    botw::abi::call<void>(0x020ec0a4u, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x4c), 0x8, 0x54);
}

BOTW_EXPORT(0x021dba30, &FollowAttack::init_);
BOTW_EXPORT(0x021dbb20, &FollowAttack::calc_);
BOTW_EXPORT(0x021dbb60, &FollowAttack::leave_);
BOTW_EXPORT(0x021dbd48, &FollowAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
