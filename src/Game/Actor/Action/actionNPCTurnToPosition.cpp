// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTurnToPosition.h"

namespace uking::action {

void NPCTurnToPosition::loadParams_() {
    getDynamicParam(&mPosX_d, "PosX");
    getDynamicParam(&mPosY_d, "PosY");
    getDynamicParam(&mPosZ_d, "PosZ");
}

bool NPCTurnToPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ec8u, 0x10489ec4u, 0x100881e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100881d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100881c4u>>(type);
}

BOTW_EXPORT(0x02339778, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0233a1f0, &NPCTurnToPosition::loadParams_);
BOTW_EXPORT(0x0233aa00, &NPCTurnToPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
