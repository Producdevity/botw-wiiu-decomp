#include "Game/Actor/AI/aiRangeSelectThreeAction.h"

namespace uking::ai {

bool RangeSelectThreeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d680u, 0x1048d684u, 0x101462c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b248u, 0x1048b244u, 0x101462b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101462a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10146294u>>(type);
}

bool RangeSelectThreeAction::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool RangeSelectThreeAction::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02851224, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028506b8u>);
BOTW_EXPORT(0x028518ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028518e8, &aiPostLeave);
BOTW_EXPORT(0x028519bc, &RangeSelectThreeAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028518f4, &RangeSelectThreeAction::isFinished);
BOTW_EXPORT(0x02851958, &RangeSelectThreeAction::isFailed);

BOTW_EXPORT(0x02851198, (&constructAiZero<RangeSelectThreeAction, 0x02850628u, 0x10146368u, 0xcu>));

} // namespace uking::ai
