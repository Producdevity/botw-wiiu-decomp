#include "Game/Actor/AI/aiSwitchHit.h"

namespace uking::ai {

void SwitchHit::leave_() { botw::abi::call<void>(0x02912b24u, this); }

bool SwitchHit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd8cu, 0x1048dd90u, 0x10163080u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dd74u, 0x1048dd78u, 0x10163070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163050u>>(type);
}

BOTW_EXPORT(0x02913c5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02912918u>);
BOTW_EXPORT(0x02913f44, &SwitchHit::leave_);
BOTW_EXPORT(0x029142b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029142f4, &aiPostLeave);
BOTW_EXPORT(0x02914304, &SwitchHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
