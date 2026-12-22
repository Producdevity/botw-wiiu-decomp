#include "Game/Actor/Action/actionSceneSoundStartDuckingAction.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

bool SceneSoundStartDuckingAction::oneShot_() {
    void* mgr = detail::readGlobalPtr(0x1047c390u);
    botw::abi::call<void>(0x03579e68u, detail::readPtr(mgr, 0x40), &mDuckerType_d);
    return true;
}

bool SceneSoundStartDuckingAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490100u, 0x10494090u, 0x102d321cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d320cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d31fcu>>(type);
}

void SceneSoundStartDuckingAction::loadParams_() { getDynamicParam(&mDuckerType_d, "DuckerType"); }

BOTW_EXPORT(0x03509f00, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03509f54, &SceneSoundStartDuckingAction::oneShot_);
BOTW_EXPORT(0x03509f94, &SceneSoundStartDuckingAction::loadParams_);
BOTW_EXPORT(0x0350a3d8, &SceneSoundStartDuckingAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
