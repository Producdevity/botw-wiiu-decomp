#include "Game/Actor/AI/aiKokkoAngryTargetSelect.h"

namespace uking::ai {

bool KokkoAngryTargetSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7bcu, 0x1048c7c0u, 0x101171e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101171d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101171c8u>>(type);
}

bool KokkoAngryTargetSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool KokkoAngryTargetSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x026e64e8, (&constructAiZero<KokkoAngryTargetSelect, kAiCtor, 0x10117260u>));
BOTW_EXPORT(0x026e654c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026e692c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e6968, &aiPostLeave);
BOTW_EXPORT(0x026e6974, &KokkoAngryTargetSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026e6a30, &KokkoAngryTargetSelect::isFinished);
BOTW_EXPORT(0x026e6a94, &KokkoAngryTargetSelect::isFailed);

} // namespace uking::ai
