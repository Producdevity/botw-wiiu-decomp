// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCliffStopEnemyNormal.h"

namespace uking::ai {

bool CliffStopEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8a4u, 0x1048b8a0u, 0x100dc6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dc6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dc6bcu>>(type);
}

bool CliffStopEnemyNormal::init_(sead::Heap* heap) { return true; }

void CliffStopEnemyNormal::loadParams_() {
    getStaticParam(&mNoticeSoundTime_s, "NoticeSoundTime");
    getStaticParam(&mOffsetHand_s, "OffsetHand");
    getStaticParam(&mOffsetTail_s, "OffsetTail");
    getStaticParam(&mOffsetHandRotBase_s, "OffsetHandRotBase");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
    getAITreeVariable(&mIsCliffFreeze_a, "IsCliffFreeze");
}

BOTW_EXPORT(0x0254d9c8, &CliffStopEnemyNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0254bfac, &CliffStopEnemyNormal::init_);
BOTW_EXPORT(0x0254d338, &CliffStopEnemyNormal::loadParams_);

} // namespace uking::ai
