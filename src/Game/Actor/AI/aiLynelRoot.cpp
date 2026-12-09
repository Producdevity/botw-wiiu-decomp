#include "Game/Actor/AI/aiLynelRoot.h"

namespace uking::ai {

bool LynelRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb5cu, 0x1048cb60u, 0x10124118u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x101240a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10124080u>>(type);
}

BOTW_EXPORT(0x02752e04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275302c, &LynelRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
