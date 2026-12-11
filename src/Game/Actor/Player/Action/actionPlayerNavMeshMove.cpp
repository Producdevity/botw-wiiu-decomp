// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerNavMeshMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerNavMeshMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffc0u, 0x10491060u, 0x101d4cacu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe44u, 0x10490eb8u, 0x101d4c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d4c8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4c7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4c5cu>>(type);
}

void PlayerNavMeshMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c7fab0u, this);
    botw::abi::call<void>(0x02c7f47cu, this, params);
}

void PlayerNavMeshMove::calc_() { botw::abi::tail_call<void>(0x02c7fdd0u, this); }
void PlayerNavMeshMove::loadParams_() { botw::abi::tail_call<void>(0x02c81090u, this); }

BOTW_EXPORT(0x02cb6514, &PlayerNavMeshMove::enter_);
BOTW_EXPORT(0x02cb6558, &PlayerNavMeshMove::calc_);
BOTW_EXPORT(0x02cb673c, &PlayerNavMeshMove::loadParams_);
BOTW_EXPORT(0x02cb6a24, &PlayerNavMeshMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb6ba4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cb64b0,
            &constructActionWithPad<PlayerNavMeshMove, 0x101d4cd4u, 0x02c7f3acu, 0x30u>);

} // namespace uking::action
