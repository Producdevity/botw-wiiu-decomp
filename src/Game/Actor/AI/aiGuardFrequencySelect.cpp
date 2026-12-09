#include "Game/Actor/AI/aiGuardFrequencySelect.h"

namespace uking::ai {

bool GuardFrequencySelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c334u, 0x1048c338u, 0x10105dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10105dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10105db0u>>(type);
}

BOTW_EXPORT(0x02672820, (&constructAiZero<GuardFrequencySelect, kAiCtor, 0x10105e48u>));
BOTW_EXPORT(0x02672884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02672e18, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02672e54, &aiPostLeave);
BOTW_EXPORT(0x02672e60, &GuardFrequencySelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
