// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainElectricCannonCharge.h"

namespace uking::action {

void RemainElectricCannonCharge::loadParams_() { getStaticParam(&mChargeTime_s, "ChargeTime"); }

bool RemainElectricCannonCharge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a228u, 0x1048a22cu, 0x100929f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100929e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100929d0u>>(type);
}

BOTW_EXPORT(0x02375d64, &RemainElectricCannonCharge::loadParams_);
BOTW_EXPORT(0x02375e84, &RemainElectricCannonCharge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
