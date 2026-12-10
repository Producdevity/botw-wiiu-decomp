// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOwnedHorseObserveAction.h"

#include "Game/Actor/Action/actionCommon.h"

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

void OwnedHorseObserveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0327eeccu, this);
    detail::writeField<u8>(this, 0x2d, static_cast<u8>(0xffffffffu));
}

BOTW_EXPORT(0x032814ac, &OwnedHorseObserveAction::enter_);
BOTW_EXPORT(0x032816fc, &OwnedHorseObserveAction::loadParams_);
BOTW_EXPORT(0x03281828, &OwnedHorseObserveAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
