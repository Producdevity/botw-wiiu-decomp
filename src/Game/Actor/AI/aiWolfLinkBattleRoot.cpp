// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkBattleRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WolfLinkBattleRoot::loadParams_() {
    if (getStaticParam(&mAttackIntiationRange_s, "AttackIntiationRange")) {
        const f32 range = *mAttackIntiationRange_s;
        mAttackIntiationRangeSq = range * range;
    }
    getStaticParam(&mChanceToBarkOnAttackFail_s, "ChanceToBarkOnAttackFail");
    getStaticParam(&mUseChainAttack_s, "UseChainAttack");
    getDynamicParam(&mKeepTargetRange_d, "KeepTargetRange");
}

bool WolfLinkBattleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e330u, 0x1048e334u, 0x10174f88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10174f78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10174f68u>>(type);
}

BOTW_EXPORT(0x0298e41c, &WolfLinkBattleRoot::loadParams_);

BOTW_EXPORT(0x0298c640, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0298eb4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0298eb94, &WolfLinkBattleRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
