// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardLoop.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GuardLoop::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048937cu, 0x10489380u, 0x1006a3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006a39cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006a38cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006a37cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006a36cu>>(type);
}

void GuardLoop::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1006a3c0u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0227955c, &GuardLoop::enter_);
BOTW_EXPORT(0x02279654, &GuardLoop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02279794, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x022794f8, &constructActionWithPad<GuardLoop, 0x1006a3c8u, 0x023fe8ecu, 0x8u>);

} // namespace uking::action
