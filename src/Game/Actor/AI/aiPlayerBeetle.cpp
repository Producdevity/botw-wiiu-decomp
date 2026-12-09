#include "Game/Actor/AI/aiPlayerBeetle.h"

namespace uking::ai {

bool PlayerBeetle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901e8u, 0x10491190u, 0x101de6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101de69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101de68cu>>(type);
}

BOTW_EXPORT(0x02d006ec, (&constructAiZero<PlayerBeetle, kAiCtor, 0x101de6f4u>));
BOTW_EXPORT(0x02d00cf8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d00d34, &aiPostLeave);
BOTW_EXPORT(0x02d00d50, &PlayerBeetle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d00e0c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
