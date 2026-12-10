// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EquipedAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1029a85cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029a83cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029a82cu>>(type);
}

void EquipedAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag_Changeable);
    detail::vcallAt<void>(this, 0xc, 0x104, params);
    detail::vcallAt<void>(this, 0xc, 0x114);
}

void EquipedAction::leave_() { detail::vcallAt<void>(this, 0xc, 0x11c); }

BOTW_EXPORT(0x03267784, &EquipedAction::enter_);
BOTW_EXPORT(0x03267a58, &EquipedAction::leave_);
BOTW_EXPORT(0x03268584, &EquipedAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03268640, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
