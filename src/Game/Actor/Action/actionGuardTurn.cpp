// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardTurn.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GuardTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489388u, 0x10489384u, 0x1006a508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x1006a4f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006a4e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006a4d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006a4c8u>>(type);
}

void GuardTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02438238u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1006a51cu), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0227984c, &GuardTurn::enter_);
BOTW_EXPORT(0x022799b0, &GuardTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022797e8, &constructActionWithPad<GuardTurn, 0x1006a534u, 0x02437f54u, 0x50u>);

} // namespace uking::action
