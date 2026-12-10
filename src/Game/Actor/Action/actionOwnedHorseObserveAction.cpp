// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOwnedHorseObserveAction.h"

namespace uking::action {

bool OwnedHorseObserveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe3cu, 0x10492984u, 0x1029f5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1029f5d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029f5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029f5b8u>>(type);
}

void OwnedHorseObserveAction::loadParams_() { getMapUnitParam(&mSaveFlag_m, "SaveFlag"); }

BOTW_EXPORT(0x032816fc, &OwnedHorseObserveAction::loadParams_);
BOTW_EXPORT(0x03281828, &OwnedHorseObserveAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
