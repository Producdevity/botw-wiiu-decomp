#include "Game/Actor/AI/aiTargetLastDamagedPos.h"

namespace uking::ai {

bool TargetLastDamagedPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetLastDamagedPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetLastDamagedPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetLastDamagedPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetLastDamagedPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048deecu, 0x1048def0u, 0x101672c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x101672b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101672a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10167290u>>(type);
}

void TargetLastDamagedPos::loadParams_() { botw::abi::call<void>(0x02919b40u, this); }

BOTW_EXPORT(0x02925fe4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02926038, &TargetLastDamagedPos::init_);
BOTW_EXPORT(0x02926044, &TargetLastDamagedPos::leave_);
BOTW_EXPORT(0x02926364, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029263a0, &aiPostLeave);
BOTW_EXPORT(0x029263ac, &TargetLastDamagedPos::isFinished);
BOTW_EXPORT(0x029263e8, &TargetLastDamagedPos::isFailed);
BOTW_EXPORT(0x02926424, &TargetLastDamagedPos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02926048, &TargetLastDamagedPos::loadParams_);

} // namespace uking::ai
