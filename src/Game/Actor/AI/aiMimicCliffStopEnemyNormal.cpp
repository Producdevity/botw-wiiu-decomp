// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMimicCliffStopEnemyNormal.h"

namespace uking::ai {

bool MimicCliffStopEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc58u, 0x1048cc5cu, 0x10127aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b8a4u, 0x1048b8a0u, 0x10127a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10127a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10127a50u>>(type);
}

bool MimicCliffStopEnemyNormal::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0254bfacu, this, heap);
}

void MimicCliffStopEnemyNormal::loadParams_() {
    botw::abi::call<void>(0x0254d338u, this); // uking::ai::CliffStopEnemyNormal::loadParams_
    getStaticParam(&mJumpDistXZ_s, "JumpDistXZ");
}

BOTW_EXPORT(0x02764b7c, &MimicCliffStopEnemyNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027640f4, &MimicCliffStopEnemyNormal::init_);
BOTW_EXPORT(0x02764760, &MimicCliffStopEnemyNormal::loadParams_);

} // namespace uking::ai
