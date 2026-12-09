// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDoorOpenAndClose.h"

namespace uking::action {

void DoorOpenAndClose::loadParams_() {
    getDynamicParam(&mDynASKey_d, "DynASKey");
    getDynamicParam(&mDynOwner_d, "DynOwner");
}

bool DoorOpenAndClose::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f30u, 0x10487f34u, 0x10032d80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10032d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10032d60u>>(type);
}

BOTW_EXPORT(0x02163b24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02163d2c, &DoorOpenAndClose::loadParams_);
BOTW_EXPORT(0x02164604, &DoorOpenAndClose::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
