// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsWaterBattleRoot.h"

namespace uking::ai {

bool RemainsWaterBattleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d76cu, 0x1048d768u, 0x10148f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148efcu>>(type);
}

bool RemainsWaterBattleRoot::init_(sead::Heap* heap) { return true; }

void RemainsWaterBattleRoot::loadParams_() {
    getStaticParam(&mCallClearDemoTimer_s, "CallClearDemoTimer");
    getStaticParam(&mAfterDamageTimer_s, "AfterDamageTimer");
    getStaticParam(&mAfterPaooonTimer_s, "AfterPaooonTimer");
    getStaticParam(&mAfterHellTimer_s, "AfterHellTimer");
    getStaticParam(&mFirstBulletTimer_s, "FirstBulletTimer");
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

BOTW_EXPORT(0x02864c30, &RemainsWaterBattleRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028638f4, &RemainsWaterBattleRoot::init_);
BOTW_EXPORT(0x02864688, &RemainsWaterBattleRoot::loadParams_);

} // namespace uking::ai
