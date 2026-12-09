// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantRoam.h"

namespace uking::ai {

bool ForestGiantRoam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c03cu, 0x1048c040u, 0x100f9b88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b688u, 0x1048b684u, 0x100f9b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f9b68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f9b58u>>(type);
}

bool ForestGiantRoam::init_(sead::Heap* heap) { return true; }

void ForestGiantRoam::leave_() {}

void ForestGiantRoam::loadParams_() {
    botw::abi::call<void>(0x0251fd30u, this); // uking::ai::BokoblinRoam::loadParams_
    getStaticParam(&mReturnHomeDist_s, "ReturnHomeDist");
}

BOTW_EXPORT(0x02624d4c, &ForestGiantRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02624198, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026241ec, &ForestGiantRoam::init_);
BOTW_EXPORT(0x02624880, &ForestGiantRoam::leave_);
BOTW_EXPORT(0x02624884, &ForestGiantRoam::loadParams_);

} // namespace uking::ai
