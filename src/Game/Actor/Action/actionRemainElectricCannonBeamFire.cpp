// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainElectricCannonBeamFire.h"

namespace uking::action {

bool RemainElectricCannonBeamFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a21cu, 0x1048a218u, 0x100925b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100925a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092594u>>(type);
}

bool RemainElectricCannonBeamFire::init_(sead::Heap* heap) { return true; }

void RemainElectricCannonBeamFire::loadParams_() {
    getStaticParam(&mAtkDamage_s, "AtkDamage");
    getStaticParam(&mMinDamage_s, "MinDamage");
    getDynamicParam(&mIsProtected_d, "IsProtected");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mSafePos_d, "SafePos");
}

void RemainElectricCannonBeamFire::leave_() { botw::abi::tail_call<void>(0x023739a4u, this); }

BOTW_EXPORT(0x023739ec, &RemainElectricCannonBeamFire::leave_);
BOTW_EXPORT(0x02374268, &RemainElectricCannonBeamFire::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02372bc4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02372c18, &RemainElectricCannonBeamFire::init_);
BOTW_EXPORT(0x023739f0, &RemainElectricCannonBeamFire::loadParams_);

} // namespace uking::action
