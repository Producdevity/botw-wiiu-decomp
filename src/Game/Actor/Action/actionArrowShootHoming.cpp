// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowShootHoming.h"

namespace uking::action {

void ArrowShootHoming::loadParams_() {
    botw::abi::call<void>(0x020e29acu, this); // uking::action::ArrowShootMove::loadParams_
    getStaticParam(&mSubAngMax_s, "SubAngMax");
    getStaticParam(&mHomingRate_s, "HomingRate");
    getStaticParam(&mNearDist_s, "NearDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mHomingTargetPos_d, "HomingTargetPos");
}

bool ArrowShootHoming::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104876acu, 0x104876a8u, 0x1001c924u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876a4u, 0x104876a0u, 0x1001c904u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001c8f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001c8e4u>>(type);
}

void ArrowShootHoming::calc_() { botw::abi::tail_call<void>(0x020e45dcu, this); }

BOTW_EXPORT(0x020e1534, &ArrowShootHoming::calc_);
BOTW_EXPORT(0x020e1538, &ArrowShootHoming::loadParams_);

BOTW_EXPORT(0x020e2600, &ArrowShootHoming::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
