// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkBattleRoot.h"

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

BOTW_EXPORT(0x0298e41c, &WolfLinkBattleRoot::loadParams_);

} // namespace uking::ai
