#include "Game/Actor/AI/aiTargetPickedItem.h"

namespace uking::ai {

bool TargetPickedItem::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02550610u, this, heap);
}

void TargetPickedItem::leave_() { botw::abi::call<void>(0x02551244u, this); }

bool TargetPickedItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df24u, 0x1048df28u, 0x10167d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3b8u, 0x1048b3bcu, 0x10167d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10167d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10167d68u>>(type);
}

BOTW_EXPORT(0x029290e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02550514u>);
BOTW_EXPORT(0x02929134, &TargetPickedItem::init_);
BOTW_EXPORT(0x029292bc, &TargetPickedItem::leave_);
BOTW_EXPORT(0x029299ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02929a28, &aiPostLeave);
BOTW_EXPORT(0x02929a3c, &TargetPickedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
