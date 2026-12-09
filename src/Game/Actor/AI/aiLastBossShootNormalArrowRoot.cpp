// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossShootNormalArrowRoot.h"

namespace uking::ai {

void LastBossShootNormalArrowRoot::loadParams_() {
    getStaticParam(&mArrowNum_s, "ArrowNum");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mBattleNodeOffsetLR_s, "BattleNodeOffsetLR");
    getStaticParam(&mBattleNodeOffsetUD_s, "BattleNodeOffsetUD");
    getStaticParam(&mIsPrepreNextArrow_s, "IsPrepreNextArrow");
    getStaticParam(&mArrowName_s, "ArrowName");
    getStaticParam(&mPartsName_s, "PartsName");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02724aa4, &LastBossShootNormalArrowRoot::loadParams_);

} // namespace uking::ai
