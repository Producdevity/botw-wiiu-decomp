// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBirdEscape.h"

namespace uking::ai {

bool BirdEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b648u, 0x1048b644u, 0x100d4bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d4be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d4bd4u>>(type);
}

void BirdEscape::loadParams_() {
    getStaticParam(&mForceEndTimer_s, "ForceEndTimer");
    getStaticParam(&mIsUseEscapeBefore_s, "IsUseEscapeBefore");
    getStaticParam(&mIsUseEscapeEnd_s, "IsUseEscapeEnd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getMapUnitParam(&mIsLocatorCreate_m, "IsLocatorCreate");
}

bool BirdEscape::isChangeable() const { return false; }

BOTW_EXPORT(0x02514e74, &BirdEscape::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025148e0, &BirdEscape::loadParams_);

BOTW_EXPORT(0x02514f30, &BirdEscape::isChangeable);

} // namespace uking::ai
