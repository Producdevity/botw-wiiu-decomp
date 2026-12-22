#include "Game/Actor/Action/actionSceneSoundStopDuckingAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SceneSoundStopDuckingAction::oneShot_() {
    void* mgr = detail::readGlobalPtr(0x1047c390u);
    botw::abi::call<void>(0x0357aa14u, detail::readPtr(mgr, 0x40), &mDuckerType_d, 0u);
    return true;
}

bool SceneSoundStopDuckingAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490104u, 0x10494094u, 0x102d3360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d3350u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d3340u>>(type);
}

void SceneSoundStopDuckingAction::loadParams_() { getDynamicParam(&mDuckerType_d, "DuckerType"); }

BOTW_EXPORT(0x0350a57c, &SceneSoundStopDuckingAction::oneShot_);
BOTW_EXPORT(0x0350a5bc, &SceneSoundStopDuckingAction::loadParams_);
BOTW_EXPORT(0x0350a528, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0350aa00, &SceneSoundStopDuckingAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
