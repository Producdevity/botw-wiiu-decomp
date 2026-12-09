// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiViewfrustumCheckTagRoot.h"

namespace uking::ai {

bool ViewfrustumCheckTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e154u, 0x1048e150u, 0x1016e000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016dff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016dfe0u>>(type);
}

bool ViewfrustumCheckTagRoot::init_(sead::Heap* heap) { return true; }

void ViewfrustumCheckTagRoot::leave_() {}

void ViewfrustumCheckTagRoot::loadParams_() {
    getMapUnitParam(&mAllwaysOnDisFromPlayer_m, "AllwaysOnDisFromPlayer");
    getMapUnitParam(&mAllwaysOnCamDir_m, "AllwaysOnCamDir");
}

BOTW_EXPORT(0x0295e1d8, &ViewfrustumCheckTagRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0295db2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0295db80, &ViewfrustumCheckTagRoot::init_);
BOTW_EXPORT(0x0295e078, &ViewfrustumCheckTagRoot::leave_);
BOTW_EXPORT(0x0295e07c, &ViewfrustumCheckTagRoot::loadParams_);

} // namespace uking::ai
