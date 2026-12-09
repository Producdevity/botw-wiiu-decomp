#include "Game/Actor/AI/aiRailMoveWithClose.h"

namespace uking::ai {

bool RailMoveWithClose::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02510960u, this, heap);
}

void RailMoveWithClose::leave_() { botw::abi::call<void>(0x025117b8u, this); }

bool RailMoveWithClose::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c368u, 0x1048c36cu, 0x10144ff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x10144fe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10144fd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10144fc4u>>(type);
}

BOTW_EXPORT(0x0284bc1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0251090cu>);
BOTW_EXPORT(0x0284bc70, &RailMoveWithClose::init_);
BOTW_EXPORT(0x0284bf64, &RailMoveWithClose::leave_);
BOTW_EXPORT(0x0284c384, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284c3c0, &aiPostLeave);
BOTW_EXPORT(0x0284c3d4, &RailMoveWithClose::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
