// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIgniteToTargetDir.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool IgniteToTargetDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489654u, 0x10489650u, 0x100715ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048964cu, 0x10489648u, 0x100715dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100715ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100715bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100715acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007159cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007158cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007157cu>>(type);
}

void IgniteToTargetDir::loadParams_() { botw::abi::tail_call<void>(0x022a6960u, this); }

bool IgniteToTargetDir::isFinished() const {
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

BOTW_EXPORT(0x022a64ec, &IgniteToTargetDir::isFinished);
BOTW_EXPORT(0x022a6094, &IgniteToTargetDir::loadParams_);
BOTW_EXPORT(0x022a6040, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022a686cu>);
BOTW_EXPORT(0x022a653c, &IgniteToTargetDir::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022a5fdc,
            &constructActionWithPad<IgniteToTargetDir, 0x10071620u, 0x022a6794u, 0x3cu>);

} // namespace uking::action
