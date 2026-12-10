#include "Game/Actor/Action/actionSceneSoundSetStartProcAction.h"

namespace uking::action {

bool SceneSoundSetStartProcAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900fcu, 0x1049408cu, 0x102d3084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d3074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d3064u>>(type);
}

void SceneSoundSetStartProcAction::loadParams_() {
    getDynamicParam(&mBgmCtrlType_d, "BgmCtrlType");
    getDynamicParam(&mSeCtrlType_d, "SeCtrlType");
}

BOTW_EXPORT(0x03509838, &SceneSoundSetStartProcAction::loadParams_);
BOTW_EXPORT(0x03509308, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03509db0, &SceneSoundSetStartProcAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
