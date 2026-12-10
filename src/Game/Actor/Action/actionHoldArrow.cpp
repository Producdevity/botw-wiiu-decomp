// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoldArrow.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HoldArrow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893e8u, 0x104893ecu, 0x1006b048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006b038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006b028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b008u>>(type);
}

void HoldArrow::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

BOTW_EXPORT(0x0227bc74, &HoldArrow::loadParams_);
BOTW_EXPORT(0x0227c018, &HoldArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227c158, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x0227bc08, &constructActionWithPad<HoldArrow, 0x1006b084u, 0x023fe8ecu, 0x8u>);

} // namespace uking::action
