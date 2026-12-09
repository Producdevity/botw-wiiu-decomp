#include "Game/Actor/AI/aiCameraRoot.h"

namespace uking::ai {

bool CameraRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490184u, 0x10490afcu, 0x101be6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10490160u, 0x10490638u, 0x101be69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101be68cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101be67cu>>(type);
}

BOTW_EXPORT(0x02c01fe4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02c02020, &aiPostLeave);
BOTW_EXPORT(0x02c0202c, &CameraRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
