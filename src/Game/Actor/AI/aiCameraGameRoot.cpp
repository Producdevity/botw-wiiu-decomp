#include "Game/Actor/AI/aiCameraGameRoot.h"

namespace uking::ai {

bool CameraGameRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490180u, 0x10490658u, 0x101be444u>,
        sead::RuntimeTypeInfo::TypeNode<0x10490160u, 0x10490638u, 0x101be434u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101be424u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101be414u>>(type);
}

BOTW_EXPORT(0x02bff5dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02bff618, &aiPostLeave);
BOTW_EXPORT(0x02bff638, &CameraGameRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
