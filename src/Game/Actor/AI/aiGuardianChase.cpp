// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianChase.h"

namespace uking::ai {

bool GuardianChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c37cu, 0x1048c378u, 0x10106e50u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x10106e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10106e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10106e20u>>(type);
}

bool GuardianChase::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02674a78u, this, heap);
}

void GuardianChase::leave_() { botw::abi::tail_call<void>(0x02674a88u, this); }

void GuardianChase::loadParams_() {
    botw::abi::call<void>(0x02674a8cu, this); // base::loadParams_
    getMapUnitParam(&mChaseRange_m, "ChaseRange");
}

BOTW_EXPORT(0x0267a1f4, &GuardianChase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026794bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02674a24u>);
BOTW_EXPORT(0x02679510, &GuardianChase::init_);
BOTW_EXPORT(0x02679c20, &GuardianChase::leave_);
BOTW_EXPORT(0x02679c24, &GuardianChase::loadParams_);

} // namespace uking::ai
