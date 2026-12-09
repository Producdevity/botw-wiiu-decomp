// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossFirstBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinBossFirstBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mIronBallKeyName_s, "IronBallKeyName");
    getStaticParam(&mGuardAngle_s, "GuardAngle");
    getStaticParam(&mAttackInterseptDist_s, "AttackInterseptDist");
}

bool AssassinBossFirstBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b424u, 0x1048b420u, 0x100cdd84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100cdd34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cdd24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cdcacu>>(type);
}

BOTW_EXPORT(0x024ee420, &AssassinBossFirstBattle::loadParams_);

BOTW_EXPORT(0x024eeadc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024eec04, &AssassinBossFirstBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
