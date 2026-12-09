#include "Game/Actor/AI/aiAddBasicLinkOn.h"

namespace uking::ai {

bool AddBasicLinkOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b14cu, 0x1048b150u, 0x100c68a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c6888u>>(type);
}

bool AddBasicLinkOn::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AddBasicLinkOn::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x024bda00, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024bda3c, &aiPostLeave);
BOTW_EXPORT(0x024bda50, &AddBasicLinkOn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024bdb0c, &AddBasicLinkOn::isFinished);
BOTW_EXPORT(0x024bdb48, &AddBasicLinkOn::isFailed);

} // namespace uking::ai
