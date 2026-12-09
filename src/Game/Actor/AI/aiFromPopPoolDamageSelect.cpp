#include "Game/Actor/AI/aiFromPopPoolDamageSelect.h"

namespace uking::ai {

bool FromPopPoolDamageSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c08cu, 0x1048c090u, 0x100fad48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fad38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fad28u>>(type);
}

bool FromPopPoolDamageSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool FromPopPoolDamageSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0262ac60, (&constructAiZero<FromPopPoolDamageSelect, kAiCtor, 0x100fadb8u>));
BOTW_EXPORT(0x0262acc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0262ae84, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0262aec0, &aiPostLeave);
BOTW_EXPORT(0x0262aecc, &FromPopPoolDamageSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0262af88, &FromPopPoolDamageSelect::isFinished);
BOTW_EXPORT(0x0262afc4, &FromPopPoolDamageSelect::isFailed);

} // namespace uking::ai
