#include "Game/Actor/Action/actionSceneSoundKillDuckingAction.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

constexpr u32 kSceneSoundMgr = 0x1047c390u;
constexpr u32 kKillDucking = 0x0357aa14u;

} // namespace

bool SceneSoundKillDuckingAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900f0u, 0x10494080u, 0x102d2c90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2c80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2c70u>>(type);
}

void SceneSoundKillDuckingAction::loadParams_() { getDynamicParam(&mDuckerType_d, "DuckerType"); }

bool SceneSoundKillDuckingAction::oneShot_() {
    auto* ducker = detail::readPtr(detail::readGlobalPtr(kSceneSoundMgr), 0x40);
    botw::abi::call<void>(kKillDucking, ducker, &mDuckerType_d, 1);
    return true;
}

BOTW_EXPORT(0x03507e74, &SceneSoundKillDuckingAction::loadParams_);
BOTW_EXPORT(0x03507de0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x035082b8, &SceneSoundKillDuckingAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03507e34, &SceneSoundKillDuckingAction::oneShot_);

} // namespace uking::action
