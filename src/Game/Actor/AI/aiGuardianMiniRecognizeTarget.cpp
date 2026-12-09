#include "Game/Actor/AI/aiGuardianMiniRecognizeTarget.h"

namespace uking::ai {

bool GuardianMiniRecognizeTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4d8u, 0x1048c4dcu, 0x1010b190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010b180u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010b170u>>(type);
}

bool GuardianMiniRecognizeTarget::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x02692d24, (&constructAiZero<GuardianMiniRecognizeTarget, kAiCtor, 0x1010b1d0u>));
BOTW_EXPORT(0x02692d88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0269306c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026930a8, &aiPostLeave);
BOTW_EXPORT(0x026930b4, &GuardianMiniRecognizeTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02693170, &GuardianMiniRecognizeTarget::isChangeable);

} // namespace uking::ai
