#include "Game/Actor/AI/aiVacuumedBombDamageSelect.h"

namespace uking::ai {

bool VacuumedBombDamageSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e130u, 0x1048e134u, 0x1016d808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016d7f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016d7e8u>>(type);
}

bool VacuumedBombDamageSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool VacuumedBombDamageSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0295b644, (&constructAiZero<VacuumedBombDamageSelect, kAiCtor, 0x1016d894u>));
BOTW_EXPORT(0x0295b6b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0295b954, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0295b990, &aiPostLeave);
BOTW_EXPORT(0x0295b99c, &VacuumedBombDamageSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0295ba58, &VacuumedBombDamageSelect::isFinished);
BOTW_EXPORT(0x0295ba94, &VacuumedBombDamageSelect::isFailed);

} // namespace uking::ai
