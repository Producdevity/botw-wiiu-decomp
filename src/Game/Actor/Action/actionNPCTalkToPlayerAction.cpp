// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTalkToPlayerAction.h"

namespace uking::action {

void NPCTalkToPlayerAction::loadParams_() {
    getDynamicParam(&mMessageId_d, "MessageId");
    getDynamicParam(&mASKeyName_d, "ASKeyName");
}

bool NPCTalkToPlayerAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe28u, 0x10492e3cu, 0x102b106cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b105cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b104cu>>(type);
}

BOTW_EXPORT(0x03327988, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03327bb0, &NPCTalkToPlayerAction::loadParams_);
BOTW_EXPORT(0x033280f0, &NPCTalkToPlayerAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
