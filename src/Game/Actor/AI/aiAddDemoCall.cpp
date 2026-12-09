#include "Game/Actor/AI/aiAddDemoCall.h"

namespace uking::ai {

bool AddDemoCall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b164u, 0x1048b168u, 0x100c6e2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6e1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c6e0cu>>(type);
}

bool AddDemoCall::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AddDemoCall::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x024bff50, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024bff8c, &aiPostLeave);
BOTW_EXPORT(0x024bffe0, &AddDemoCall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c009c, &AddDemoCall::isFinished);
BOTW_EXPORT(0x024c00d8, &AddDemoCall::isFailed);

} // namespace uking::ai
