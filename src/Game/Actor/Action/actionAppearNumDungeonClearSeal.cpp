// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearNumDungeonClearSeal.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AppearNumDungeonClearSeal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875e4u, 0x104875e8u, 0x1001ae0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001adfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001adecu>>(type);
}

bool AppearNumDungeonClearSeal::oneShot_() {
    return botw::abi::tail_call<bool>(0x03074bd4u, nullptr);
}

BOTW_EXPORT(0x020d9ba8, &AppearNumDungeonClearSeal::oneShot_);
BOTW_EXPORT(0x020d9af0, &constructAction<AppearNumDungeonClearSeal, 0x1001ae30u>);
BOTW_EXPORT(0x020d9b54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d9e74, &AppearNumDungeonClearSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
