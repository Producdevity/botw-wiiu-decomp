// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmAreaDamaged.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SwarmAreaDamaged::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa2cu, 0x1048aa28u, 0x100ab5b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa24u, 0x1048aa20u, 0x100ab5a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab580u>>(type);
}

bool SwarmAreaDamaged::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02407aa8u, this, heap);
}

void SwarmAreaDamaged::loadParams_() {
    botw::abi::call<void>(0x0240840cu, this);
    getStaticParam(&mDeadSubActorMax_s, "DeadSubActorMax");
}

BOTW_EXPORT(0x02405e20, &SwarmAreaDamaged::loadParams_);
BOTW_EXPORT(0x024055c8, &SwarmAreaDamaged::init_);
BOTW_EXPORT(0x02405574, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02407a34u>);
BOTW_EXPORT(0x02406194, &SwarmAreaDamaged::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02405508, &constructActionWithPad<SwarmAreaDamaged, 0x100ab610u, 0x0240794cu, 0xd0u>);

} // namespace uking::action
