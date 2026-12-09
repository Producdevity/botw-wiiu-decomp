// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFortressChat.h"

namespace uking::ai {

bool EnemyFortressChat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcd0u, 0x1048bcd4u, 0x100eaf54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eaf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eaf34u>>(type);
}

bool EnemyFortressChat::init_(sead::Heap* heap) { return true; }

void EnemyFortressChat::loadParams_() {
    getStaticParam(&mNextPer_s, "NextPer");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

BOTW_EXPORT(0x025ad874, &EnemyFortressChat::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025acef8, &EnemyFortressChat::init_);
BOTW_EXPORT(0x025ad620, &EnemyFortressChat::loadParams_);

} // namespace uking::ai
