#include "Game/Actor/AI/aiCameraBow.h"

namespace uking::ai {

bool CameraBow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490164u, 0x1049063cu, 0x101bd508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10490160u, 0x10490638u, 0x101bd4f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101bd480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bd470u>>(type);
}

BOTW_EXPORT(0x02bfb49c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02bfb4d8, &aiPostLeave);
BOTW_EXPORT(0x02bfb4f0, &CameraBow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
