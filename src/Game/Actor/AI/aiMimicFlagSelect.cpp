#include "Game/Actor/AI/aiMimicFlagSelect.h"

namespace uking::ai {

bool MimicFlagSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc70u, 0x1048cc74u, 0x10128328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10128318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10128308u>>(type);
}

bool MimicFlagSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool MimicFlagSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027674e0, (&constructAiZero<MimicFlagSelect, kAiCtor, 0x1012835cu>));
BOTW_EXPORT(0x0276754c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0276768c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027676c8, &aiPostLeave);
BOTW_EXPORT(0x027676d4, &MimicFlagSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02767790, &MimicFlagSelect::isFinished);
BOTW_EXPORT(0x027677cc, &MimicFlagSelect::isFailed);

} // namespace uking::ai
