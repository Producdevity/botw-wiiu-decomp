#include "Game/Actor/Action/actionSceneBgmCtrlAction.h"

namespace uking::action {

bool SceneBgmCtrlAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900e8u, 0x10494068u, 0x102d26a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2684u>>(type);
}

void SceneBgmCtrlAction::loadParams_() { getDynamicParam(&mCtrlType_d, "CtrlType"); }

BOTW_EXPORT(0x035068e4, &SceneBgmCtrlAction::loadParams_);
BOTW_EXPORT(0x0350566c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03506ce8, &SceneBgmCtrlAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
