#include "Game/Actor/AI/aiBowShoot.h"

namespace uking::ai {

bool BowShoot::isChangeable() const { return forwardChildBool<0x34u>(this); }

void BowShoot::leave_() { botw::abi::call<void>(0x0252af5cu, this); }

bool BowShoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6d0u, 0x1048b6ccu, 0x100d6a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d6a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d6a10u>>(type);
}

BOTW_EXPORT(0x025267d0, &BowShoot::isChangeable);
BOTW_EXPORT(0x0252b128, &BowShoot::leave_);
BOTW_EXPORT(0x0252b97c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0252b9b8, &aiPostLeave);
BOTW_EXPORT(0x0252b9c4, &BowShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
