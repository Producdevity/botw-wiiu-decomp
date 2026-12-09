#include "Game/Actor/AI/aiSwitchLinkTagCheck.h"

namespace uking::ai {

bool SwitchLinkTagCheck::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0291296cu, this, heap);
}

void SwitchLinkTagCheck::leave_() { botw::abi::call<void>(0x02912b24u, this); }

bool SwitchLinkTagCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dda4u, 0x1048dda8u, 0x101634acu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dd74u, 0x1048dd78u, 0x1016349cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016348cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016347cu>>(type);
}

BOTW_EXPORT(0x029147a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02912918u>);
BOTW_EXPORT(0x029147f8, &SwitchLinkTagCheck::init_);
BOTW_EXPORT(0x02914804, &SwitchLinkTagCheck::leave_);
BOTW_EXPORT(0x02914bc0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02914bfc, &aiPostLeave);
BOTW_EXPORT(0x02914c0c, &SwitchLinkTagCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
