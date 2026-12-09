// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectThreeActionBase.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RandomSelectThreeActionBase::loadParams_() {
    getStaticParam(&mCorrectRatioA_s, "CorrectRatioA");
    getStaticParam(&mCorrectRatioB_s, "CorrectRatioB");
    getStaticParam(&mCorrectRatioC_s, "CorrectRatioC");
}

void RandomSelectThreeActionBase::leave_() {}

bool RandomSelectThreeActionBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d628u, 0x1048d62cu, 0x10145388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10145378u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10145368u>>(type);
}

bool RandomSelectThreeActionBase::isFinished() const {
    return forwardOrFlagBool<0x01u, 0x2cu>(this);
}

bool RandomSelectThreeActionBase::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0284ccec, &RandomSelectThreeActionBase::loadParams_);

BOTW_EXPORT(0x0284c94c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0284cce8, &RandomSelectThreeActionBase::leave_);
BOTW_EXPORT(0x0284cdfc, &RandomSelectThreeActionBase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0284ceb8, &RandomSelectThreeActionBase::isFinished);
BOTW_EXPORT(0x0284cf1c, &RandomSelectThreeActionBase::isFailed);

} // namespace uking::ai
