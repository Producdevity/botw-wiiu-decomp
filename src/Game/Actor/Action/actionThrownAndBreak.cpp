// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrownAndBreak.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ThrownAndBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac54u, 0x1048ac58u, 0x100b19a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048729cu, 0x104872a0u, 0x100b1994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b195cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b194cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b193cu>>(type);
}

void ThrownAndBreak::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02425bccu, this, params);
}
void ThrownAndBreak::calc_() { botw::abi::tail_call<void>(0x02425f40u, this); }
void ThrownAndBreak::loadParams_() { botw::abi::tail_call<void>(0x02425604u, this); }

void ThrownAndBreak::leave_() {
    botw::abi::call<void>(0x02426290u, this);
    botw::abi::call<void>(0x0294ba9cu, detail::ptrOf(mActor), 0x0u);
}

BOTW_EXPORT(0x02426d68, &ThrownAndBreak::leave_);
BOTW_EXPORT(0x02426d60, &ThrownAndBreak::enter_);
BOTW_EXPORT(0x02426d64, &ThrownAndBreak::calc_);
BOTW_EXPORT(0x02426da0, &ThrownAndBreak::loadParams_);
BOTW_EXPORT(0x02426e8c, &ThrownAndBreak::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02426c64, &constructActionWithPad<ThrownAndBreak, 0x100b19bcu, 0x024252d4u, 0x50u>);

} // namespace uking::action
