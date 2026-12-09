// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCStartTurnToPlayer.h"

namespace uking::action {

bool NPCStartTurnToPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e10u, 0x10489e14u, 0x10085f98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085f88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085f78u>>(type);
}

bool NPCStartTurnToPlayer::init_(sead::Heap* heap) { return true; }

void NPCStartTurnToPlayer::loadParams_() { getDynamicParam(&mTurnRange_d, "TurnRange"); }

BOTW_EXPORT(0x0232221c, &NPCStartTurnToPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02321d48, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02321df4, &NPCStartTurnToPlayer::init_);
BOTW_EXPORT(0x02321dfc, &NPCStartTurnToPlayer::loadParams_);

} // namespace uking::action
