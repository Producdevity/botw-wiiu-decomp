#include "Game/Actor/AI/aiRangeSelectTwoAction.h"

namespace uking::ai {

bool RangeSelectTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b250u, 0x1048b24cu, 0x101464b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b248u, 0x1048b244u, 0x101464a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10146498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10146488u>>(type);
}

bool RangeSelectTwoAction::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool RangeSelectTwoAction::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02851b44, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028506b8u>);
BOTW_EXPORT(0x0285209c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028520d8, &aiPostLeave);
BOTW_EXPORT(0x028521ac, &RangeSelectTwoAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028520e4, &RangeSelectTwoAction::isFinished);
BOTW_EXPORT(0x02852148, &RangeSelectTwoAction::isFailed);

BOTW_EXPORT(0x02851ab8, (&constructAiZero<RangeSelectTwoAction, 0x02850628u, 0x1014652cu, 0xcu>));

} // namespace uking::ai
