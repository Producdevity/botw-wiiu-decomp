// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossMeta.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool PriestBossMeta::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486fb0u, 0x1048d4a0u, 0x101409f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101409e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101409d8u>>(type);
}

bool PriestBossMeta::init_(sead::Heap* heap) { return true; }

void PriestBossMeta::enter_(ksys::act::ai::InlineParamPack* params) {}

void PriestBossMeta::leave_() {}

void PriestBossMeta::loadParams_() {
    getAITreeVariable(&mMetaAILife_a, "MetaAILife");
    getAITreeVariable(&mMetaAIMaxLife_a, "MetaAIMaxLife");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x02830308, &PriestBossMeta::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0282fe60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028303c4, &PriestBossMeta::init_);
BOTW_EXPORT(0x028303cc, &PriestBossMeta::enter_);
BOTW_EXPORT(0x028303d4, &PriestBossMeta::leave_);
BOTW_EXPORT(0x02830000, &PriestBossMeta::loadParams_);

BOTW_EXPORT(0x0282fdd4, (&constructAiZero<PriestBossMeta, kAiCtor, 0x10140ac4u>));

} // namespace uking::ai
