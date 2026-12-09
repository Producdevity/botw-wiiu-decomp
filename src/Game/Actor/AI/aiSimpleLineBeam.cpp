#include "Game/Actor/AI/aiSimpleLineBeam.h"

namespace uking::ai {

bool SimpleLineBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da88u, 0x1048da8cu, 0x10153f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10153f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153f14u>>(type);
}

BOTW_EXPORT(0x028a6690, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a66cc, &aiPostLeave);
BOTW_EXPORT(0x028a66dc, &SimpleLineBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
