#include "Game/Actor/AI/aiKeeseSwarmRoam.h"

namespace uking::ai {

void KeeseSwarmRoam::leave_() { botw::abi::call<void>(0x0254720cu, this); }

bool KeeseSwarmRoam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c794u, 0x1048c798u, 0x10116b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b854u, 0x1048b850u, 0x10116b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10116b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116b2cu>>(type);
}

void KeeseSwarmRoam::loadParams_() {
    botw::abi::call<void>(0x02547210u, this);
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

BOTW_EXPORT(0x026e48fc, &KeeseSwarmRoam::loadParams_);
BOTW_EXPORT(0x026e4004, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02546094u>);
BOTW_EXPORT(0x026e48f8, &KeeseSwarmRoam::leave_);
BOTW_EXPORT(0x026e4e80, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e4ebc, &aiPostLeave);
BOTW_EXPORT(0x026e4ed4, &KeeseSwarmRoam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
