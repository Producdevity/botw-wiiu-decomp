// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDropBreakWeaponUnEquiped.h"

namespace uking::action {

bool DropBreakWeaponUnEquiped::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488038u, 0x1048803cu, 0x10034f10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034f00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034ef0u>>(type);
}

bool DropBreakWeaponUnEquiped::init_(sead::Heap* heap) { return true; }

void DropBreakWeaponUnEquiped::leave_() {}

void DropBreakWeaponUnEquiped::loadParams_() {
    getStaticParam(&mBoundNum_s, "BoundNum");
    getStaticParam(&mKillTimer_s, "KillTimer");
}

BOTW_EXPORT(0x02170660, &DropBreakWeaponUnEquiped::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021702e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02170338, &DropBreakWeaponUnEquiped::init_);
BOTW_EXPORT(0x02170508, &DropBreakWeaponUnEquiped::leave_);
BOTW_EXPORT(0x0217050c, &DropBreakWeaponUnEquiped::loadParams_);

} // namespace uking::action
