// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTurnToObject.h"

namespace uking::action {

void NPCTurnToObject::loadParams_() {
    getDynamicParam(&mObjectId_d, "ObjectId");
    getDynamicParam(&mTurnDirection_d, "TurnDirection");
    getDynamicParam(&mActorName_d, "ActorName");
}

bool NPCTurnToObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489eb8u, 0x10489eb4u, 0x10087984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100878fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100878ecu>>(type);
}

void NPCTurnToObject::leave_() { botw::abi::tail_call<void>(0x02334c7cu, this); }

BOTW_EXPORT(0x02336474, &NPCTurnToObject::leave_);
BOTW_EXPORT(0x02336478, &NPCTurnToObject::loadParams_);
BOTW_EXPORT(0x023379dc, &NPCTurnToObject::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
