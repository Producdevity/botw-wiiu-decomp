#include "Game/Actor/AI/aiNormalHumanEquipableShield.h"

namespace uking::ai {

bool NormalHumanEquipableShield::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cde0u, 0x1048cde4u, 0x1012ca24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ca14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012ca04u>>(type);
}

bool NormalHumanEquipableShield::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool NormalHumanEquipableShield::isFailed() const { return forwardChildBool<0x24u>(this); }

bool NormalHumanEquipableShield::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x02788514, (&constructAiZero<NormalHumanEquipableShield, kAiCtor, 0x1012ca88u>));
BOTW_EXPORT(0x02788580, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02788884, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027888c0, &aiPostLeave);
BOTW_EXPORT(0x027888cc, &NormalHumanEquipableShield::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02788988, &NormalHumanEquipableShield::isFinished);
BOTW_EXPORT(0x027889c4, &NormalHumanEquipableShield::isFailed);
BOTW_EXPORT(0x02788a00, &NormalHumanEquipableShield::isChangeable);

} // namespace uking::ai
