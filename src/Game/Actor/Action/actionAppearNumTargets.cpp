// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearNumTargets.h"

namespace uking::action {

void AppearNumTargets::loadParams_() {
    getDynamicParam(&mGameDataIntTargetCounter_d, "GameDataIntTargetCounter");
}

bool AppearNumTargets::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875f4u, 0x104875f8u, 0x1001b094u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b074u>>(type);
}

bool AppearNumTargets::oneShot_() {
    botw::abi::call<void>(0x03077504u, &mGameDataIntTargetCounter_d);
    return true;
}

BOTW_EXPORT(0x020da458, &AppearNumTargets::oneShot_);
BOTW_EXPORT(0x020da404, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020da488, &AppearNumTargets::loadParams_);
BOTW_EXPORT(0x020daa60, &AppearNumTargets::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
