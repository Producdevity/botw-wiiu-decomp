// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshSlippedWalk.h"

namespace uking::action {

bool NavMeshSlippedWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c24u, 0x10489c20u, 0x1008056cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1008055cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008054cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008053cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008052cu>>(type);
}

void NavMeshSlippedWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x023067f8u, this, params);
}
void NavMeshSlippedWalk::calc_() { botw::abi::tail_call<void>(0x02306c54u, this); }
void NavMeshSlippedWalk::leave_() { botw::abi::tail_call<void>(0x02306cb8u, this); }

void NavMeshSlippedWalk::loadParams_() {
    botw::abi::call<void>(0x02306df8u, this);
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02308610, &NavMeshSlippedWalk::loadParams_);
BOTW_EXPORT(0x02308604, &NavMeshSlippedWalk::enter_);
BOTW_EXPORT(0x02308608, &NavMeshSlippedWalk::calc_);
BOTW_EXPORT(0x0230860c, &NavMeshSlippedWalk::leave_);
BOTW_EXPORT(0x02308a6c, &NavMeshSlippedWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
