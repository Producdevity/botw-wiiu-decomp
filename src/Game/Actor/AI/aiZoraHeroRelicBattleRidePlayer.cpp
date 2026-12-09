#include "Game/Actor/AI/aiZoraHeroRelicBattleRidePlayer.h"

namespace uking::ai {

bool ZoraHeroRelicBattleRidePlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3c8u, 0x1048e3ccu, 0x10177ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10177ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10177ec0u>>(type);
}

BOTW_EXPORT(0x029ab064, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029ab0a0, &aiPostLeave);
BOTW_EXPORT(0x029ab0b0, &ZoraHeroRelicBattleRidePlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
