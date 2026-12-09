// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaitForCloseOrWaterSide.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WaitForCloseOrWaterSide::loadParams_() {
    botw::abi::call<void>(0x02965930u, this); // uking::ai::WaitForTargetClose::loadParams_
    getStaticParam(&mDistFromWater_s, "DistFromWater");
}

void WaitForCloseOrWaterSide::leave_() { botw::abi::call<void>(0x0296592cu, this); }

bool WaitForCloseOrWaterSide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1a8u, 0x1048e1acu, 0x1016f168u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048e1a0u, 0x1048e1a4u, 0x1016f158u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016f148u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016f138u>>(type);
}

BOTW_EXPORT(0x02965054, &WaitForCloseOrWaterSide::loadParams_);

BOTW_EXPORT(0x02964f78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029653d0u>);
BOTW_EXPORT(0x02965050, &WaitForCloseOrWaterSide::leave_);
BOTW_EXPORT(0x029651fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02965244, &WaitForCloseOrWaterSide::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
