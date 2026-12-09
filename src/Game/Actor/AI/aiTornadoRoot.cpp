// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTornadoRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TornadoRoot::loadParams_() {
    getStaticParam(&mIsHitOnlyPlayer_s, "IsHitOnlyPlayer");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

bool TornadoRoot::init_(sead::Heap* heap) { return true; }

void TornadoRoot::leave_() {}

bool TornadoRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e090u, 0x1048e094u, 0x1016af08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016aef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016aee8u>>(type);
}

BOTW_EXPORT(0x02937e8c, &TornadoRoot::loadParams_);

BOTW_EXPORT(0x02937bfc, &TornadoRoot::init_);
BOTW_EXPORT(0x02937e88, &TornadoRoot::leave_);
BOTW_EXPORT(0x02937ff4, &TornadoRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02937b0c, (&constructAiZero<TornadoRoot, kAiCtor, 0x1016af6cu>));

} // namespace uking::ai
