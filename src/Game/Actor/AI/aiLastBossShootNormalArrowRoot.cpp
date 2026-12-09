// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossShootNormalArrowRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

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

bool LastBossShootNormalArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0d0u, 0x1048c0ccu, 0x1011dcf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011dc80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011dc70u>>(type);
}

BOTW_EXPORT(0x02724aa4, &LastBossShootNormalArrowRoot::loadParams_);

BOTW_EXPORT(0x02725d40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02725d88, &LastBossShootNormalArrowRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
