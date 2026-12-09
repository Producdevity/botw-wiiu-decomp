// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossShadowCloneThrow.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossShadowCloneThrow::loadParams_() {
    getStaticParam(&mShadowCloneOffsetY_s, "ShadowCloneOffsetY");
    getStaticParam(&mShadowCloneRadius_s, "ShadowCloneRadius");
    getStaticParam(&mShadowCloneAngleOffset_s, "ShadowCloneAngleOffset");
    getStaticParam(&mPrepareTimer_s, "PrepareTimer");
    getStaticParam(&mShadowCloneLefeBoneName_s, "ShadowCloneLefeBoneName");
    getStaticParam(&mShadowCloneRightBoneName_s, "ShadowCloneRightBoneName");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossShadowCloneThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d530u, 0x1048d534u, 0x10142fccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142fbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10142facu>>(type);
}

BOTW_EXPORT(0x0283da20, &PriestBossShadowCloneThrow::loadParams_);

BOTW_EXPORT(0x0283eabc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283ece0, &PriestBossShadowCloneThrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
