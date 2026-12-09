#include "Game/Actor/AI/aiEternalPlayerTarget.h"

namespace uking::ai {

bool EternalPlayerTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf3cu, 0x1048bf40u, 0x100f5c7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5c5cu>>(type);
}

bool EternalPlayerTarget::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EternalPlayerTarget::isFailed() const { return forwardChildBool<0x24u>(this); }

bool EternalPlayerTarget::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x02609698, (&constructAiZero<EternalPlayerTarget, kAiCtor, 0x100f5d10u>));
BOTW_EXPORT(0x026096fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02609bf0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02609c2c, &aiPostLeave);
BOTW_EXPORT(0x02609c38, &EternalPlayerTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02609cf4, &EternalPlayerTarget::isFinished);
BOTW_EXPORT(0x02609d30, &EternalPlayerTarget::isFailed);
BOTW_EXPORT(0x02609d6c, &EternalPlayerTarget::isChangeable);

} // namespace uking::ai
