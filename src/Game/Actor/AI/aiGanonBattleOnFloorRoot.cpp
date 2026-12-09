// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBattleOnFloorRoot.h"

namespace uking::ai {

bool GanonBattleOnFloorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0b4u, 0x1048c0b8u, 0x100fba84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fba74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fba64u>>(type);
}

void GanonBattleOnFloorRoot::leave_() {}

void GanonBattleOnFloorRoot::loadParams_() {
    getStaticParam(&mFarAttackDist_s, "FarAttackDist");
    getDynamicParam(&mIsNoWait_d, "IsNoWait");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x026329a4, &GanonBattleOnFloorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026315a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02631e00, &GanonBattleOnFloorRoot::leave_);
BOTW_EXPORT(0x02631e04, &GanonBattleOnFloorRoot::loadParams_);

} // namespace uking::ai
