// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossFirstBattleMove.h"

namespace uking::ai {

bool AssassinBossFirstBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b42cu, 0x1048b428u, 0x100cdfc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cdfb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cdfa8u>>(type);
}

void AssassinBossFirstBattleMove::leave_() {}

void AssassinBossFirstBattleMove::loadParams_() {
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mCheckTargetDist_s, "CheckTargetDist");
    getStaticParam(&mTooFarXZ_s, "TooFarXZ");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

BOTW_EXPORT(0x024f0004, &AssassinBossFirstBattleMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024eedf8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024efbbc, &AssassinBossFirstBattleMove::leave_);
BOTW_EXPORT(0x024efbc0, &AssassinBossFirstBattleMove::loadParams_);

} // namespace uking::ai
