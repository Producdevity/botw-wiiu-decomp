// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNotice.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Notice::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c68u, 0x10489c6cu, 0x100815d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100815c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100815b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100815a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10081590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10081580u>>(type);
}

void Notice::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02345624u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100815e4u), 0u, 0u, 0u, -1.0f);
}

bool Notice::isFinished() const {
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

BOTW_EXPORT(0x0230b6ec, &Notice::enter_);
BOTW_EXPORT(0x0230b7cc, &Notice::isFinished);
BOTW_EXPORT(0x0230b81c, &Notice::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0230b9a4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x0230b688, &constructActionWithPad<Notice, 0x100815ecu, 0x023455c0u, 0x8u>);

} // namespace uking::action
