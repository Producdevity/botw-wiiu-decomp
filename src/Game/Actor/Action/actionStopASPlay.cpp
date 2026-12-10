// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopASPlay.h"

namespace uking::action {

bool StopASPlay::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x100a9dd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a9dc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a9db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a9da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a9d98u>>(type);
}

void StopASPlay::calc_() { botw::abi::tail_call<void>(0x023fe96cu, this); }

BOTW_EXPORT(0x023fe62c, &StopASPlay::calc_);
BOTW_EXPORT(0x023fe754, &StopASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023fe898, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
