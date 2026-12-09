// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBlownOff.h"

namespace uking::ai {

bool GuardianMiniBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c498u, 0x1048c494u, 0x10109590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10109580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10109570u>>(type);
}

void GuardianMiniBlownOff::leave_() {}

void GuardianMiniBlownOff::loadParams_() {
    getStaticParam(&mRotNeckAngle_s, "RotNeckAngle");
    getStaticParam(&mRotNeckSpeed_s, "RotNeckSpeed");
}

BOTW_EXPORT(0x026889c8, &GuardianMiniBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026887c8, &GuardianMiniBlownOff::leave_);
BOTW_EXPORT(0x026887cc, &GuardianMiniBlownOff::loadParams_);

} // namespace uking::ai
