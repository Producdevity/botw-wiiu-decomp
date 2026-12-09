#include "Game/Actor/AI/aiPlayerAttack.h"

namespace uking::ai {

bool PlayerAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901e0u, 0x10491188u, 0x101de208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101de1f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101de1e8u>>(type);
}

BOTW_EXPORT(0x02cfef18, (&constructAiZero<PlayerAttack, kAiCtor, 0x101de398u>));
BOTW_EXPORT(0x02cffc90, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02cffccc, &aiPostLeave);
BOTW_EXPORT(0x02cffcd8, &PlayerAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cffd94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
