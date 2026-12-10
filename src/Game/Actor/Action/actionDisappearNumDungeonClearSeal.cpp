// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDisappearNumDungeonClearSeal.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DisappearNumDungeonClearSeal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f10u, 0x10487f14u, 0x10032970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10032960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10032950u>>(type);
}

bool DisappearNumDungeonClearSeal::oneShot_() {
    return botw::abi::tail_call<bool>(0x03074e38u, this);
}

BOTW_EXPORT(0x02162c44, &DisappearNumDungeonClearSeal::oneShot_);
BOTW_EXPORT(0x02162b8c, &constructAction<DisappearNumDungeonClearSeal, 0x10032994u>);
BOTW_EXPORT(0x02162bf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02162f0c, &DisappearNumDungeonClearSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
