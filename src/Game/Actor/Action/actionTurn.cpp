// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurn.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Turn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892fcu, 0x104892f8u, 0x100b3dc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x100b3db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b3da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3d88u>>(type);
}

void Turn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02438238u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100b3ddcu), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02430a14, &Turn::enter_);
BOTW_EXPORT(0x02430b78, &Turn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024309b0, &constructActionWithPad<Turn, 0x100b3df0u, 0x02437f54u, 0x50u>);

} // namespace uking::action
