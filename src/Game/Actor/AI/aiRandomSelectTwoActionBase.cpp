// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectTwoActionBase.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RandomSelectTwoActionBase::loadParams_() {
    getStaticParam(&mCorrectRateToA_s, "CorrectRateToA");
    getStaticParam(&mCorrectRateToB_s, "CorrectRateToB");
}

void RandomSelectTwoActionBase::leave_() {}

bool RandomSelectTwoActionBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d638u, 0x1048d63cu, 0x101456bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101456acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014569cu>>(type);
}

bool RandomSelectTwoActionBase::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool RandomSelectTwoActionBase::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0284d5a4, &RandomSelectTwoActionBase::loadParams_);

BOTW_EXPORT(0x0284d378, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0284d5a0, &RandomSelectTwoActionBase::leave_);
BOTW_EXPORT(0x0284d704, &RandomSelectTwoActionBase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0284d7c0, &RandomSelectTwoActionBase::isFinished);
BOTW_EXPORT(0x0284d824, &RandomSelectTwoActionBase::isFailed);

} // namespace uking::ai
