// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventEquipLastSetItem.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventEquipLastSetItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488380u, 0x10488384u, 0x1003dfa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003df98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003df88u>>(type);
}

bool EventEquipLastSetItem::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x10469978u);
    botw::abi::call<void>(0x02eb5d38u, gval_1);
    return true;
}

BOTW_EXPORT(0x021a41bc, &EventEquipLastSetItem::oneShot_);
BOTW_EXPORT(0x021a4104, &constructAction<EventEquipLastSetItem, 0x1003dfccu>);
BOTW_EXPORT(0x021a4168, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a44ac, &EventEquipLastSetItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
