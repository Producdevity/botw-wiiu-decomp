#include "Game/Actor/AI/aiBeeBattle.h"

namespace uking::ai {

void BeeBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool BeeBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool BeeBattle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5c0u, 0x1048b5c4u, 0x100d3778u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100d3758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d3748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d3738u>>(type);
}

void BeeBattle::loadParams_() { botw::abi::call<void>(0x025964c4u, this); }

BOTW_EXPORT(0x0250d7e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0250d844, &BeeBattle::leave_);
BOTW_EXPORT(0x0250da34, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250da70, &aiPostLeave);
BOTW_EXPORT(0x0250da7c, &BeeBattle::isChangeable);
BOTW_EXPORT(0x0250daf8, &BeeBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0250d77c, (&constructAiZero<BeeBattle, 0x02596418u, 0x100d3790u, 0x0u>));
BOTW_EXPORT(0x0250d848, &BeeBattle::loadParams_);

} // namespace uking::ai
