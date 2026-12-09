#include "Game/Actor/AI/aiNPCChasePlayerBlueFire.h"

namespace uking::ai {

bool NPCChasePlayerBlueFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce20u, 0x1048ce1cu, 0x1012db28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012db18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012db08u>>(type);
}

BOTW_EXPORT(0x02794560, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02795a30, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02795a6c, &aiPostLeave);
BOTW_EXPORT(0x02795a78, &NPCChasePlayerBlueFire::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
