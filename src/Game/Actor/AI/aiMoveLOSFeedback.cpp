// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveLOSFeedback.h"

namespace uking::ai {

bool MoveLOSFeedback::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccf4u, 0x1048ccf8u, 0x1012a484u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012a474u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012a464u>>(type);
}

void MoveLOSFeedback::leave_() {}

void MoveLOSFeedback::loadParams_() {
    getStaticParam(&mFramesCooldownFeedback_s, "FramesCooldownFeedback");
    getStaticParam(&mLOSCheckLength_s, "LOSCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02776494, &MoveLOSFeedback::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027758d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02775d50, &MoveLOSFeedback::leave_);
BOTW_EXPORT(0x02775d54, &MoveLOSFeedback::loadParams_);

} // namespace uking::ai
