#include "Game/Actor/AI/aiWarpTagRoot.h"

namespace uking::ai {

bool WarpTagRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1f4u, 0x1048e1f8u, 0x1016ffdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ffccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ffbcu>>(type);
}

BOTW_EXPORT(0x0296b06c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296b0a8, &aiPostLeave);
BOTW_EXPORT(0x0296b0b4, &WarpTagRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0296b170, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
