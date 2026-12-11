#include "Game/Actor/AI/aiZoraHeroWarp2Player.h"

namespace uking::ai {

bool ZoraHeroWarp2Player::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3e0u, 0x1048e3e4u, 0x101784ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101784bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101784acu>>(type);
}

void ZoraHeroWarp2Player::loadParams_() {
    getStaticParam(&mDepthOffset_s, "DepthOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x029acb78, &ZoraHeroWarp2Player::loadParams_);
BOTW_EXPORT(0x029ac778, (&constructAiZero<ZoraHeroWarp2Player, kAiCtor, 0x10178564u>));
BOTW_EXPORT(0x029ac7e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029acf5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029acf98, &aiPostLeave);
BOTW_EXPORT(0x029acfa4, &ZoraHeroWarp2Player::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
