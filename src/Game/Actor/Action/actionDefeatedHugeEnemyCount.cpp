// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDefeatedHugeEnemyCount.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DefeatedHugeEnemyCount::loadParams_() { getDynamicParam(&mEnemyType_d, "EnemyType"); }

bool DefeatedHugeEnemyCount::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487dc0u, 0x10487dc4u, 0x1002ef3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002ef2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002ef1cu>>(type);
}

void DefeatedHugeEnemyCount::calc_() {
    u8 val_1 = detail::readField<u8>(this, 0x14);
    if (val_1 == 0) {
        detail::setFinished(this);
    }
    detail::writeField<u8>(this, 0x14, static_cast<u8>(0u));
}

BOTW_EXPORT(0x02151318, &DefeatedHugeEnemyCount::calc_);
BOTW_EXPORT(0x021511f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02151338, &DefeatedHugeEnemyCount::loadParams_);
BOTW_EXPORT(0x02151754, &DefeatedHugeEnemyCount::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
