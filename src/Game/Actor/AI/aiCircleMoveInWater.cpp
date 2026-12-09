#include "Game/Actor/AI/aiCircleMoveInWater.h"

namespace uking::ai {

bool CircleMoveInWater::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02547b50u, this, heap);
}

void CircleMoveInWater::leave_() { botw::abi::call<void>(0x025482b8u, this); }

bool CircleMoveInWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b868u, 0x1048b86cu, 0x100dbbecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b85cu, 0x1048b858u, 0x100dbbdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dbbccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dbbbcu>>(type);
}

BOTW_EXPORT(0x02549068, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02547afcu>);
BOTW_EXPORT(0x025490bc, &CircleMoveInWater::init_);
BOTW_EXPORT(0x02549120, &CircleMoveInWater::leave_);
BOTW_EXPORT(0x02549530, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0254956c, &aiPostLeave);
BOTW_EXPORT(0x02549578, &CircleMoveInWater::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
