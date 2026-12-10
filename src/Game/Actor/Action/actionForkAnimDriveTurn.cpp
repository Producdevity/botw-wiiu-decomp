// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAnimDriveTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAnimDriveTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488860u, 0x1048885cu, 0x1004c778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488854u, 0x10488858u, 0x1004c768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004c758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004c748u>>(type);
}

bool ForkAnimDriveTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e8a00u, this, heap);
}
void ForkAnimDriveTurn::calc_() { botw::abi::tail_call<void>(0x021e8c00u, this); }
void ForkAnimDriveTurn::leave_() { botw::abi::tail_call<void>(0x021e8c80u, this); }

void ForkAnimDriveTurn::loadParams_() {
    botw::abi::call<void>(0x021e8ca0u, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x021e90b8, &ForkAnimDriveTurn::loadParams_);
BOTW_EXPORT(0x021e8f4c, &ForkAnimDriveTurn::init_);
BOTW_EXPORT(0x021e90b0, &ForkAnimDriveTurn::calc_);
BOTW_EXPORT(0x021e90b4, &ForkAnimDriveTurn::leave_);
BOTW_EXPORT(0x021e8ef8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e89acu>);
BOTW_EXPORT(0x021e950c, &ForkAnimDriveTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021e8e8c, &constructActionWithPad<ForkAnimDriveTurn, 0x1004c7acu, 0x021e8910u, 0xcu>);

} // namespace uking::action
