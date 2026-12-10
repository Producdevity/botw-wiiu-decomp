// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshLiftWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshLiftWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489be8u, 0x10489becu, 0x1007fd8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1007fd7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007fd6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007fd5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007fd4cu>>(type);
}

void NavMeshLiftWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x023067f8u, this, params);
}
void NavMeshLiftWalk::calc_() { botw::abi::tail_call<void>(0x02306c54u, this); }
void NavMeshLiftWalk::leave_() { botw::abi::tail_call<void>(0x02306cb8u, this); }
void NavMeshLiftWalk::loadParams_() { botw::abi::tail_call<void>(0x02306df8u, this); }

BOTW_EXPORT(0x02306478, &NavMeshLiftWalk::enter_);
BOTW_EXPORT(0x0230647c, &NavMeshLiftWalk::calc_);
BOTW_EXPORT(0x02306480, &NavMeshLiftWalk::leave_);
BOTW_EXPORT(0x02306484, &NavMeshLiftWalk::loadParams_);
BOTW_EXPORT(0x02306548, &NavMeshLiftWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0230640c, &constructActionWithPad<NavMeshLiftWalk, 0x1007fdacu, 0x023066e4u, 0x64u>);

} // namespace uking::action
