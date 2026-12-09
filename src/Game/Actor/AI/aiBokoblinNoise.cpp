// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBokoblinNoise.h"

namespace uking::ai {

bool BokoblinNoise::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b674u, 0x1048b678u, 0x100d5988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d5978u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d5968u>>(type);
}

bool BokoblinNoise::init_(sead::Heap* heap) { return true; }

void BokoblinNoise::leave_() {}

void BokoblinNoise::loadParams_() {
    getStaticParam(&mMaxContinueNum_s, "MaxContinueNum");
    getStaticParam(&mEnterNoiseRate_s, "EnterNoiseRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0251c518, &BokoblinNoise::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0251c6b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0251ba54, &BokoblinNoise::init_);
BOTW_EXPORT(0x0251be48, &BokoblinNoise::leave_);
BOTW_EXPORT(0x0251be4c, &BokoblinNoise::loadParams_);

} // namespace uking::ai
