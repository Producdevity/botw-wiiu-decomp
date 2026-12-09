#include "Game/Actor/AI/aiClusterRenderCheckTag.h"

namespace uking::ai {

bool ClusterRenderCheckTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8b8u, 0x1048b8bcu, 0x100dcd18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dcd08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dccf8u>>(type);
}

BOTW_EXPORT(0x0254ef38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0254f1f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0254f230, &aiPostLeave);
BOTW_EXPORT(0x0254f23c, &ClusterRenderCheckTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
