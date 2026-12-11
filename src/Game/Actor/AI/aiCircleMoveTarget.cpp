#include "Game/Actor/AI/aiCircleMoveTarget.h"

namespace uking::ai {

bool CircleMoveTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025460e8u, this, heap);
}

void CircleMoveTarget::leave_() { botw::abi::call<void>(0x0254720cu, this); }

bool CircleMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b878u, 0x1048b87cu, 0x100dbf14u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b854u, 0x1048b850u, 0x100dbf04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dbef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dbee4u>>(type);
}

void CircleMoveTarget::loadParams_() {
    botw::abi::call<void>(0x02547210u, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02549d1c, &CircleMoveTarget::loadParams_);
BOTW_EXPORT(0x02549cb8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02546094u>);
BOTW_EXPORT(0x02549d0c, &CircleMoveTarget::init_);
BOTW_EXPORT(0x02549d18, &CircleMoveTarget::leave_);
BOTW_EXPORT(0x0254a0d0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0254a10c, &aiPostLeave);
BOTW_EXPORT(0x0254a124, &CircleMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
