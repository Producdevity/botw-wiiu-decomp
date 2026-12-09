// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianTargetLost.h"

namespace uking::ai {

bool GuardianTargetLost::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c534u, 0x1048c538u, 0x1010cd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x1010cd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010cd20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010cd10u>>(type);
}

bool GuardianTargetLost::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02674a78u, this, heap);
}

void GuardianTargetLost::leave_() { botw::abi::tail_call<void>(0x02674a88u, this); }

void GuardianTargetLost::loadParams_() {
    botw::abi::call<void>(0x02674a8cu, this); // base::loadParams_
    getStaticParam(&mLostCountMax_s, "LostCountMax");
    getStaticParam(&mMoveRange_s, "MoveRange");
    getStaticParam(&mBackOffset_s, "BackOffset");
    getStaticParam(&mAirThreshold_s, "AirThreshold");
}

BOTW_EXPORT(0x026a40ac, &GuardianTargetLost::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026a41a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02674a24u>);
BOTW_EXPORT(0x026a33fc, &GuardianTargetLost::init_);
BOTW_EXPORT(0x026a3c24, &GuardianTargetLost::leave_);
BOTW_EXPORT(0x026a3c28, &GuardianTargetLost::loadParams_);

} // namespace uking::ai
