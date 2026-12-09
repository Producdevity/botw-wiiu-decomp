// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMini2ndBattleAttack.h"

namespace uking::ai {

bool GuardianMini2ndBattleAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c454u, 0x1048c458u, 0x10107f58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10107f20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10107f10u>>(type);
}

void GuardianMini2ndBattleAttack::loadParams_() {
    getStaticParam(&mAscendingCurrentName_s, "AscendingCurrentName");
    getStaticParam(&mAscendingCurrentTime_s, "AscendingCurrentTime");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

BOTW_EXPORT(0x0267dfa0, &GuardianMini2ndBattleAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0267db2c, &GuardianMini2ndBattleAttack::loadParams_);

} // namespace uking::ai
