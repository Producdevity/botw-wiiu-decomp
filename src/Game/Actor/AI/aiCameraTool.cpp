#include "Game/Actor/AI/aiCameraTool.h"

namespace uking::ai {

bool CameraTool::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490190u, 0x10490b00u, 0x101bed04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10490160u, 0x10490638u, 0x101becf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101bece4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101becd4u>>(type);
}

BOTW_EXPORT(0x02c0274c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02c02788, &aiPostLeave);
BOTW_EXPORT(0x02c0279c, &CameraTool::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
