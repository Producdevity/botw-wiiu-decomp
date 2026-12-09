// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossWeaponAttackRoot.h"

namespace uking::ai {

bool LastBossWeaponAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c904u, 0x1048c908u, 0x1011e404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011e3f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011e3e4u>>(type);
}

bool LastBossWeaponAttackRoot::init_(sead::Heap* heap) { return true; }

void LastBossWeaponAttackRoot::loadParams_() {
    getStaticParam(&mEnemyType_s, "EnemyType");
    getStaticParam(&mIsStartBossBgm_s, "IsStartBossBgm");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getStaticParam(&mReappearanceDist_s, "ReappearanceDist");
    getStaticParam(&mReappearanceDistOffset_s, "ReappearanceDistOffset");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
}

BOTW_EXPORT(0x02728a48, &LastBossWeaponAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02727340, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02727394, &LastBossWeaponAttackRoot::init_);
BOTW_EXPORT(0x027280e8, &LastBossWeaponAttackRoot::loadParams_);

} // namespace uking::ai
