// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokPotRootAI.h"

namespace uking::ai {

bool KorokPotRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c804u, 0x1048c808u, 0x1011883cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011882cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011881cu>>(type);
}

bool KorokPotRootAI::init_(sead::Heap* heap) { return true; }

void KorokPotRootAI::leave_() {}

void KorokPotRootAI::loadParams_() {
    getStaticParam(&mCrayLaunchSpeedRate_s, "CrayLaunchSpeedRate");
    getStaticParam(&mCrayLaunchAngularSpeed_s, "CrayLaunchAngularSpeed");
    getMapUnitParam(&mCrayLaunchSpeed_m, "CrayLaunchSpeed");
    getMapUnitParam(&mIsCrayShot_m, "IsCrayShot");
}

BOTW_EXPORT(0x026ee1c8, &KorokPotRootAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026ed768, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026ed7bc, &KorokPotRootAI::init_);
BOTW_EXPORT(0x026ede44, &KorokPotRootAI::leave_);
BOTW_EXPORT(0x026ede48, &KorokPotRootAI::loadParams_);

} // namespace uking::ai
