// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossStun.h"

namespace uking::action {

bool LastBossStun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489928u, 0x10489924u, 0x1007871cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007870cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100786fcu>>(type);
}

bool LastBossStun::init_(sead::Heap* heap) { return true; }

void LastBossStun::loadParams_() {
    getStaticParam(&mStunTime_s, "StunTime");
    getStaticParam(&mAddStunTime_s, "AddStunTime");
    getStaticParam(&mShockWaveDownTime_s, "ShockWaveDownTime");
}

BOTW_EXPORT(0x022df110, &LastBossStun::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022de18c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022de1e0, &LastBossStun::init_);
BOTW_EXPORT(0x022ded3c, &LastBossStun::loadParams_);

} // namespace uking::action
