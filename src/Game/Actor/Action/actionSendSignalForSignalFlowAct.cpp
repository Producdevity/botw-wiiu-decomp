// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendSignalForSignalFlowAct.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SendSignalForSignalFlowAct::loadParams_() {
    getDynamicParam(&mSignalType_d, "SignalType");
    getDynamicParam(&mValue_d, "Value");
}

bool SendSignalForSignalFlowAct::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a44cu, 0x1048a450u, 0x100992c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100992b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100992a4u>>(type);
}

BOTW_EXPORT(0x0239c1d8, &constructAction<SendSignalForSignalFlowAct, 0x100992f0u>);
BOTW_EXPORT(0x0239c248, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239c2e8, &SendSignalForSignalFlowAct::loadParams_);
BOTW_EXPORT(0x0239c804, &SendSignalForSignalFlowAct::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
