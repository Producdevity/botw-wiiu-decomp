#include "Game/Actor/AI/aiLynelRodeo.h"

namespace uking::ai {

bool LynelRodeo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb50u, 0x1048cb4cu, 0x10123e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123e68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10123e58u>>(type);
}

BOTW_EXPORT(0x02750920, (&constructAiZero<LynelRodeo, kAiCtor, 0x10123f50u>));
BOTW_EXPORT(0x0275098c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02751744, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02751780, &aiPostLeave);
BOTW_EXPORT(0x0275178c, &LynelRodeo::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
