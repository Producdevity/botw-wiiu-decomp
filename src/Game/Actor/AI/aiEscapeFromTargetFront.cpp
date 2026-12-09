// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEscapeFromTargetFront.h"

namespace uking::ai {

void EscapeFromTargetFront::loadParams_() {
    getStaticParam(&mMaxTime_s, "MaxTime");
    getStaticParam(&mMinTime_s, "MinTime");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mUseCameraFrontByTargetPlayer_s, "UseCameraFrontByTargetPlayer");
}

bool EscapeFromTargetFront::init_(sead::Heap* heap) { return true; }

void EscapeFromTargetFront::leave_() {}

bool EscapeFromTargetFront::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf18u, 0x1048bf14u, 0x100f5528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5508u>>(type);
}

BOTW_EXPORT(0x02607194, &EscapeFromTargetFront::loadParams_);

BOTW_EXPORT(0x02606a00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02606a54, &EscapeFromTargetFront::init_);
BOTW_EXPORT(0x02607190, &EscapeFromTargetFront::leave_);
BOTW_EXPORT(0x02607688, &EscapeFromTargetFront::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
