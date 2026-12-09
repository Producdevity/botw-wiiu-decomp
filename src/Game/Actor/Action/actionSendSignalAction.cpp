// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendSignalAction.h"

namespace uking::action {

void SendSignalAction::loadParams_() {
    getDynamicParam(&mSignalType_d, "SignalType");
    getDynamicParam(&mValue_d, "Value");
}

bool SendSignalAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490108u, 0x104925f0u, 0x10282350u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10282340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10282330u>>(type);
}

BOTW_EXPORT(0x0311746c, &SendSignalAction::loadParams_);
BOTW_EXPORT(0x03117d30, &SendSignalAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03117dec, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
