#include "Game/Actor/AI/aiChuchuRoot.h"

namespace uking::ai {

bool ChuchuRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b838u, 0x1048b83cu, 0x100db060u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100db018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100db008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100daff8u>>(type);
}

BOTW_EXPORT(0x025457b4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02545964, &ChuchuRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
