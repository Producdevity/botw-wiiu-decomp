#include "Game/Actor/AI/aiAppearNearTargetOutOfScrnGnd.h"

namespace uking::ai {

bool AppearNearTargetOutOfScrnGnd::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024df864u, this, heap);
}

void AppearNearTargetOutOfScrnGnd::leave_() { botw::abi::call<void>(0x024e1094u, this); }

bool AppearNearTargetOutOfScrnGnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b38cu, 0x1048b388u, 0x100cc070u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b36cu, 0x1048b368u, 0x100cc060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cc050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cc040u>>(type);
}

void AppearNearTargetOutOfScrnGnd::loadParams_() { botw::abi::call<void>(0x024e1284u, this); }

BOTW_EXPORT(0x024e2d54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024df7dcu>);
BOTW_EXPORT(0x024e2da8, &AppearNearTargetOutOfScrnGnd::init_);
BOTW_EXPORT(0x024e2db4, &AppearNearTargetOutOfScrnGnd::leave_);
BOTW_EXPORT(0x024e2f40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e2f7c, &aiPostLeave);
BOTW_EXPORT(0x024e2f90, &AppearNearTargetOutOfScrnGnd::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024e2db8, &AppearNearTargetOutOfScrnGnd::loadParams_);

} // namespace uking::ai
