// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianRoam.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GuardianRoam::loadParams_() {
    botw::abi::call<void>(0x02674a8cu, this); // base::loadParams_
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mMoveRadius_s, "MoveRadius");
}

bool GuardianRoam::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02674a78u, this, heap);
}

void GuardianRoam::leave_() { botw::abi::call<void>(0x02674a88u, this); }

bool GuardianRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c514u, 0x1048c518u, 0x1010c790u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x1010c780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010c770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010c760u>>(type);
}

BOTW_EXPORT(0x026a1160, &GuardianRoam::loadParams_);

BOTW_EXPORT(0x026a0b48, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02674a24u>);
BOTW_EXPORT(0x026a0b9c, &GuardianRoam::init_);
BOTW_EXPORT(0x026a115c, &GuardianRoam::leave_);
BOTW_EXPORT(0x026a155c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a15a4, &GuardianRoam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
