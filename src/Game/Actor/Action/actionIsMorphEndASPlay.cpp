// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIsMorphEndASPlay.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool IsMorphEndASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896d8u, 0x104896dcu, 0x10072ae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x10072ad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10072ac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10072ab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10072aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072a88u>>(type);
}

void IsMorphEndASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void IsMorphEndASPlay::calc_() { botw::abi::tail_call<void>(0x0234498cu, this); }
void IsMorphEndASPlay::loadParams_() { botw::abi::tail_call<void>(0x02344994u, this); }

BOTW_EXPORT(0x022ad93c, &IsMorphEndASPlay::enter_);
BOTW_EXPORT(0x022ad940, &IsMorphEndASPlay::calc_);
BOTW_EXPORT(0x022ad984, &IsMorphEndASPlay::loadParams_);
BOTW_EXPORT(0x022ada5c, &IsMorphEndASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022ad7c8, &constructActionWithPad<IsMorphEndASPlay, 0x10072b04u, 0x02344874u, 0x14u>);

} // namespace uking::action
