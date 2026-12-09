#include "Game/Actor/AI/aiOnEnterEventModeSelect.h"

namespace uking::ai {

bool OnEnterEventModeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf8cu, 0x1048cf90u, 0x10135b2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135b1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135b0cu>>(type);
}

bool OnEnterEventModeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool OnEnterEventModeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027e3d40, (&constructAiZero<OnEnterEventModeSelect, kAiCtor, 0x10135b60u>));
BOTW_EXPORT(0x027e3da4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e3ee8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e3f24, &aiPostLeave);
BOTW_EXPORT(0x027e3f30, &OnEnterEventModeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e3fec, &OnEnterEventModeSelect::isFinished);
BOTW_EXPORT(0x027e4028, &OnEnterEventModeSelect::isFailed);

} // namespace uking::ai
