// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReqCreateManufactedEquipItem.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ReqCreateManufactedEquipItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2d0u, 0x1048a2d4u, 0x100949acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009499cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009498cu>>(type);
}

BOTW_EXPORT(0x02383f80, &constructAction<ReqCreateManufactedEquipItem, 0x100949c4u>);
BOTW_EXPORT(0x02383fe4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023841b8, &ReqCreateManufactedEquipItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
