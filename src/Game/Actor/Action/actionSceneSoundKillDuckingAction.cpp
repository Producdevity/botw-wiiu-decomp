#include "Game/Actor/Action/actionSceneSoundKillDuckingAction.h"

namespace uking::action {

bool SceneSoundKillDuckingAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900f0u, 0x10494080u, 0x102d2c90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2c80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2c70u>>(type);
}

void SceneSoundKillDuckingAction::loadParams_() { getDynamicParam(&mDuckerType_d, "DuckerType"); }

BOTW_EXPORT(0x03507e74, &SceneSoundKillDuckingAction::loadParams_);
BOTW_EXPORT(0x03507de0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x035082b8, &SceneSoundKillDuckingAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
