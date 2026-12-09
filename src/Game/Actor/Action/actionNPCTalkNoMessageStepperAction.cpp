// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTalkNoMessageStepperAction.h"

namespace uking::action {

void NPCTalkNoMessageStepperAction::loadParams_() { getDynamicParam(&mMessageId_d, "MessageId"); }

bool NPCTalkNoMessageStepperAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe24u, 0x10492e38u, 0x102b0eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b0ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b0e98u>>(type);
}

BOTW_EXPORT(0x03326e9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0332722c, &NPCTalkNoMessageStepperAction::loadParams_);
BOTW_EXPORT(0x03327660, &NPCTalkNoMessageStepperAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
