#include "Game/Actor/AI/aiSwitchRightAndWrong.h"

namespace uking::ai {

bool SwitchRightAndWrong::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0291296cu, this, heap);
}

void SwitchRightAndWrong::leave_() { botw::abi::call<void>(0x02912b24u, this); }

bool SwitchRightAndWrong::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddacu, 0x1048ddb0u, 0x101636b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dd74u, 0x1048dd78u, 0x101636a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163688u>>(type);
}

BOTW_EXPORT(0x02914d94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02912918u>);
BOTW_EXPORT(0x02914de8, &SwitchRightAndWrong::init_);
BOTW_EXPORT(0x02914edc, &SwitchRightAndWrong::leave_);
BOTW_EXPORT(0x029153dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02915418, &aiPostLeave);
BOTW_EXPORT(0x02915424, &SwitchRightAndWrong::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
