// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceMarkPosition.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForceMarkPosition::loadParams_() { getDynamicParam(&mPinColorIdx_d, "PinColorIdx"); }

bool ForceMarkPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048875cu, 0x10488760u, 0x10049c08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10049bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049be8u>>(type);
}

BOTW_EXPORT(0x021de4bc, &constructAction<ForceMarkPosition, 0x10049c38u>);
BOTW_EXPORT(0x021de528, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021de5c8, &ForceMarkPosition::loadParams_);
BOTW_EXPORT(0x021debbc, &ForceMarkPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
