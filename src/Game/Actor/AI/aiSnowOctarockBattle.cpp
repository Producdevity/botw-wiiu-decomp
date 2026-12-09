#include "Game/Actor/AI/aiSnowOctarockBattle.h"

namespace uking::ai {

void SnowOctarockBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool SnowOctarockBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool SnowOctarockBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dbecu, 0x1048dbe8u, 0x1015c54cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x1015c53cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015c52cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015c51cu>>(type);
}

BOTW_EXPORT(0x028ea768, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028eaa10, &SnowOctarockBattle::leave_);
BOTW_EXPORT(0x028eaf98, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028eafd4, &aiPostLeave);
BOTW_EXPORT(0x028eafe0, &SnowOctarockBattle::isChangeable);
BOTW_EXPORT(0x028eb050, &SnowOctarockBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
