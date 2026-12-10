#include "Game/Actor/Action/actionSceneSoundCtrlAction.h"

namespace uking::action {

bool SceneSoundCtrlAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900ecu, 0x1049407cu, 0x102d2aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2a88u>>(type);
}

void SceneSoundCtrlAction::loadParams_() {
    getDynamicParam(&mBgmCtrlType_d, "BgmCtrlType");
    getDynamicParam(&mSeCtrlType_d, "SeCtrlType");
}

BOTW_EXPORT(0x03507718, &SceneSoundCtrlAction::loadParams_);
BOTW_EXPORT(0x03506e68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03507c90, &SceneSoundCtrlAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
