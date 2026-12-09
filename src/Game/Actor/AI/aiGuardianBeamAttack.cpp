// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianBeamAttack.h"

namespace uking::ai {

bool GuardianBeamAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c360u, 0x1048c35cu, 0x101068e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c358u, 0x1048c354u, 0x101068d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101068c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101068b0u>>(type);
}

void GuardianBeamAttack::loadParams_() {
    botw::abi::call<void>(0x0267ac74u, this); // base::loadParams_
    getStaticParam(&mLightRadius_s, "LightRadius");
    getStaticParam(&mLightLength_s, "LightLength");
    getStaticParam(&mLightLengthOffset_s, "LightLengthOffset");
    getStaticParam(&mEarSpeed_s, "EarSpeed");
    getStaticParam(&mAdjustRadius_s, "AdjustRadius");
}

BOTW_EXPORT(0x02678b5c, &GuardianBeamAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02678328, &GuardianBeamAttack::loadParams_);

} // namespace uking::ai
