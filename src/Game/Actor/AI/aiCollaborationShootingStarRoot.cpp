#include "Game/Actor/AI/aiCollaborationShootingStarRoot.h"

namespace uking::ai {

bool CollaborationShootingStarRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8c8u, 0x1048b8ccu, 0x100dd024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dd014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dd004u>>(type);
}

BOTW_EXPORT(0x0254f9a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02550204, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02550240, &aiPostLeave);
BOTW_EXPORT(0x0255024c, &CollaborationShootingStarRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
