// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCChangeBoots.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCChangeBoots::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ca8u, 0x10489cacu, 0x1008218cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008217cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008216cu>>(type);
}

bool NPCChangeBoots::init_(sead::Heap* heap) { return true; }

void NPCChangeBoots::loadParams_() { getDynamicParam(&mBootsNumber_d, "BootsNumber"); }

BOTW_EXPORT(0x0230f75c, &NPCChangeBoots::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0230f04c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230f334, &NPCChangeBoots::init_);
BOTW_EXPORT(0x0230f33c, &NPCChangeBoots::loadParams_);

BOTW_EXPORT(0x0230efe0, &constructAction<NPCChangeBoots, 0x100821e4u>);

} // namespace uking::action
