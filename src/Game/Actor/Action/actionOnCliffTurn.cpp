// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnCliffTurn.h"

namespace uking::action {

bool OnCliffTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f48u, 0x10489f44u, 0x1008997cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x1008996cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008995cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008994cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008993cu>>(type);
}

void OnCliffTurn::calc_() { botw::abi::tail_call<void>(0x024384e0u, this); }

void OnCliffTurn::loadParams_() {
    botw::abi::call<void>(0x0243800cu, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02341154, &OnCliffTurn::loadParams_);
BOTW_EXPORT(0x02341104, &OnCliffTurn::calc_);
BOTW_EXPORT(0x02341334, &OnCliffTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
