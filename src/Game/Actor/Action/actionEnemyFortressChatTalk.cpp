// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressChatTalk.h"

namespace uking::action {

void EnemyFortressChatTalk::loadParams_() {
    getStaticParam(&mTryNum_s, "TryNum");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mTimeOut_s, "TimeOut");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

bool EnemyFortressChatTalk::init_(sead::Heap* heap) { return true; }

void EnemyFortressChatTalk::leave_() {}

bool EnemyFortressChatTalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488168u, 0x1048816cu, 0x10039300u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100392c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100392b0u>>(type);
}

BOTW_EXPORT(0x02186940, &EnemyFortressChatTalk::loadParams_);

BOTW_EXPORT(0x02186780, &EnemyFortressChatTalk::init_);
BOTW_EXPORT(0x0218693c, &EnemyFortressChatTalk::leave_);
BOTW_EXPORT(0x02187680, &EnemyFortressChatTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
