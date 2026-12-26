// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppear.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Appear::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875a8u, 0x104875acu, 0x1001a14cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1001a13cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1001a12cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1001a11cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001a10cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001a0fcu>>(type);
}

void Appear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(0x037946f0u, this, detail::globalPtr(0x1001a160u), 0u, 0u, 0u,
                               -1.0f);
}

bool Appear::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x020d411c, &Appear::enter_);
BOTW_EXPORT(0x020d41d8, &Appear::isFinished);
BOTW_EXPORT(0x020d4228, &Appear::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020d43a8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x020d40b8, &constructActionWithPad<Appear, 0x1001a168u, 0x023455c0u, 0x8u>);

} // namespace uking::action
