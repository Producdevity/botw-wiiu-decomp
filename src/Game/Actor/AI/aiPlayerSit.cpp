#include "Game/Actor/AI/aiPlayerSit.h"

namespace uking::ai {

bool PlayerSit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490230u, 0x10491278u, 0x101e1ca4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e1c94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e1c84u>>(type);
}

BOTW_EXPORT(0x02d2bcbc, (&constructAiZero<PlayerSit, kAiCtor, 0x101e1cf0u>));
BOTW_EXPORT(0x02d2c220, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d2c25c, &aiPostLeave);
BOTW_EXPORT(0x02d2c268, &PlayerSit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d2c324, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
