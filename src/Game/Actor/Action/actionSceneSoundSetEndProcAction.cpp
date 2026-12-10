#include "Game/Actor/Action/actionSceneSoundSetEndProcAction.h"

namespace uking::action {

bool SceneSoundSetEndProcAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900f8u, 0x10494088u, 0x102d2f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2f28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2f18u>>(type);
}

void SceneSoundSetEndProcAction::loadParams_() { getDynamicParam(&mCtrlType_d, "CtrlType"); }

BOTW_EXPORT(0x03508d44, &SceneSoundSetEndProcAction::loadParams_);
BOTW_EXPORT(0x03508be0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03509188, &SceneSoundSetEndProcAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
