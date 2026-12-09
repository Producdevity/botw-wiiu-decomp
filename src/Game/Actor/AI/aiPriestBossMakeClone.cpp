// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossMakeClone.h"

namespace uking::ai {

bool PriestBossMakeClone::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d44cu, 0x1048d448u, 0x101407c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10140748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10140738u>>(type);
}

bool PriestBossMakeClone::init_(sead::Heap* heap) { return true; }

void PriestBossMakeClone::leave_() {}

void PriestBossMakeClone::loadParams_() {
    getStaticParam(&mRespawnFrame_s, "RespawnFrame");
    getStaticParam(&mBackStepDistance_s, "BackStepDistance");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x0282fd18, &PriestBossMakeClone::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0282defc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0282df50, &PriestBossMakeClone::init_);
BOTW_EXPORT(0x0282f4ec, &PriestBossMakeClone::leave_);
BOTW_EXPORT(0x0282f4f0, &PriestBossMakeClone::loadParams_);

} // namespace uking::ai
