#include "Game/Actor/AI/aiPlayerRoot.h"

namespace uking::ai {

bool PlayerRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049022cu, 0x10491274u, 0x101e1b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e1b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e1b3cu>>(type);
}

BOTW_EXPORT(0x02d2b9f4, (&constructAiZero<PlayerRoot, kAiCtor, 0x101e1b74u>));
BOTW_EXPORT(0x02d2bb5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d2bb98, &aiPostLeave);
BOTW_EXPORT(0x02d2bba4, &PlayerRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d2bc60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
