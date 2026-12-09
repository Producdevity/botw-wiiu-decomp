// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/System/Action/actionSystemApplyEnvSetAction.h"

namespace uking::action {

void SystemApplyEnvSetAction::loadParams_() { getDynamicParam(&mEnvSetName_d, "EnvSetName"); }

bool SystemApplyEnvSetAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490130u, 0x10493a08u, 0x102b81f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b81e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b81d8u>>(type);
}

void SystemApplyEnvSetAction::calc_() {}

void SystemApplyEnvSetAction::leave_() {}

BOTW_EXPORT(0x0338e3b8, &SystemApplyEnvSetAction::loadParams_);

BOTW_EXPORT(0x0338e780, &SystemApplyEnvSetAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0338e83c, &SystemApplyEnvSetAction::calc_);
BOTW_EXPORT(0x0338e840, &SystemApplyEnvSetAction::leave_);
BOTW_EXPORT(0x0338e844, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
