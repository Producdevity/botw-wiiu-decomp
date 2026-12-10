#include "Game/Actor/Action/actionSceneSoundNotifyTalkAction.h"

namespace uking::action {

bool SceneSoundNotifyTalkAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900f4u, 0x10494084u, 0x102d2dd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2dc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2db4u>>(type);
}

void SceneSoundNotifyTalkAction::loadParams_() { getDynamicParam(&mCtrlType_d, "CtrlType"); }

BOTW_EXPORT(0x0350868c, &SceneSoundNotifyTalkAction::loadParams_);
BOTW_EXPORT(0x03508408, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03508a90, &SceneSoundNotifyTalkAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
