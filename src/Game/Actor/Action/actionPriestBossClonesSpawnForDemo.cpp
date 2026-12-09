// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossClonesSpawnForDemo.h"

namespace uking::action {

void PriestBossClonesSpawnForDemo::loadParams_() {
    getDynamicParam(&mDurationFrame_d, "DurationFrame");
    getDynamicParam(&mDecelerationFrame_d, "DecelerationFrame");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mOffset_d, "Offset");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossClonesSpawnForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487128u, 0x10487124u, 0x10011138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011118u>>(type);
}

BOTW_EXPORT(0x0208c118, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208d074, &PriestBossClonesSpawnForDemo::loadParams_);
BOTW_EXPORT(0x0208dbf0, &PriestBossClonesSpawnForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
