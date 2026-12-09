#include "Game/Actor/AI/aiDamageTypeSelect.h"

namespace uking::ai {

bool DamageTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b920u, 0x1048b924u, 0x100deaf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100deae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dead0u>>(type);
}

bool DamageTypeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool DamageTypeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0255ae30, (&constructAiZero<DamageTypeSelect, kAiCtor, 0x100deb28u>));
BOTW_EXPORT(0x0255ae9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0255b050, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255b08c, &aiPostLeave);
BOTW_EXPORT(0x0255b098, &DamageTypeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0255b154, &DamageTypeSelect::isFinished);
BOTW_EXPORT(0x0255b190, &DamageTypeSelect::isFailed);

} // namespace uking::ai
