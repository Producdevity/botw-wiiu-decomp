// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnetimeMoveASPlay.h"

namespace uking::action {

bool OnetimeMoveASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f84u, 0x10489f88u, 0x1008a7e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1008a7d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1008a7c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1008a7b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008a7a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008a790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008a780u>>(type);
}

void OnetimeMoveASPlay::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void OnetimeMoveASPlay::loadParams_() {
    botw::abi::call<void>(0x02344994u, this); // base::loadParams_
    getStaticParam(&mIsChangable_s, "IsChangable");
}

BOTW_EXPORT(0x023446b0, &OnetimeMoveASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02344518, &OnetimeMoveASPlay::leave_);
BOTW_EXPORT(0x0234451c, &OnetimeMoveASPlay::loadParams_);

} // namespace uking::action
