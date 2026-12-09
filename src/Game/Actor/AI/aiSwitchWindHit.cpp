#include "Game/Actor/AI/aiSwitchWindHit.h"

namespace uking::ai {

bool SwitchWindHit::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0291296cu, this, heap);
}

void SwitchWindHit::leave_() { botw::abi::call<void>(0x02912b24u, this); }

bool SwitchWindHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddecu, 0x1048ddf0u, 0x101641c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dd74u, 0x1048dd78u, 0x101641b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101641a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10164198u>>(type);
}

BOTW_EXPORT(0x02917570, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02912918u>);
BOTW_EXPORT(0x029175c4, &SwitchWindHit::init_);
BOTW_EXPORT(0x029176e0, &SwitchWindHit::leave_);
BOTW_EXPORT(0x02917b00, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02917b3c, &aiPostLeave);
BOTW_EXPORT(0x02917b4c, &SwitchWindHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
