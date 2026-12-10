// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDoubleAttack.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DoubleAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f40u, 0x10487f44u, 0x10032f28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487f38u, 0x10487f3cu, 0x10032f18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10032ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10032ed0u>>(type);
}

void DoubleAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023f9ebcu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10032f3cu), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x021647b4, &DoubleAttack::enter_);
BOTW_EXPORT(0x021648a8, &DoubleAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021646c0, &constructActionWithPad<DoubleAttack, 0x10032f50u, 0x023f9d34u, 0x7cu>);

} // namespace uking::action
