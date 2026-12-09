#include "Game/Actor/AI/aiGuardianMiniTransformSelect.h"

namespace uking::ai {

bool GuardianMiniTransformSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4f4u, 0x1048c4f8u, 0x1010c33cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010c32cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010c31cu>>(type);
}

bool GuardianMiniTransformSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GuardianMiniTransformSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool GuardianMiniTransformSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0269f6f0, (&constructAiZero<GuardianMiniTransformSelect, kAiCtor, 0x1010c388u>));
BOTW_EXPORT(0x0269f75c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0269f960, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0269f99c, &aiPostLeave);
BOTW_EXPORT(0x0269f9a8, &GuardianMiniTransformSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0269fa64, &GuardianMiniTransformSelect::isChangeable);
BOTW_EXPORT(0x0269faa0, &GuardianMiniTransformSelect::isFailed);
BOTW_EXPORT(0x0269fadc, &GuardianMiniTransformSelect::isFinished);

} // namespace uking::ai
