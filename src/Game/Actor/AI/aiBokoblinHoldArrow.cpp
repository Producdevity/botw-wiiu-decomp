#include "Game/Actor/AI/aiBokoblinHoldArrow.h"

namespace uking::ai {

bool BokoblinHoldArrow::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool BokoblinHoldArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b66cu, 0x1048b670u, 0x100d5790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d5780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d5770u>>(type);
}

BOTW_EXPORT(0x0251a98c, (&constructAiZero<BokoblinHoldArrow, kAiCtor, 0x100d5858u>));
BOTW_EXPORT(0x0251a9f8, &BokoblinHoldArrow::isChangeable);
BOTW_EXPORT(0x0251b868, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0251b8a4, &aiPostLeave);
BOTW_EXPORT(0x0251b8b0, &BokoblinHoldArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0251b96c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
