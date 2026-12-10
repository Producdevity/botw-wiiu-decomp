// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkToggleFreeMoving.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkToggleFreeMoving::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486fa0u, 0x10486fa4u, 0x1000e3a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000e398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000e388u>>(type);
}

bool ForkToggleFreeMoving::init_(sead::Heap* heap) { return true; }

void ForkToggleFreeMoving::loadParams_() {
    getStaticParam(&mEnterChoice_s, "EnterChoice");
    getStaticParam(&mLeaveChoice_s, "LeaveChoice");
}

void ForkToggleFreeMoving::calc_() {}

void ForkToggleFreeMoving::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mEnterChoice_s), 0x0);
    botw::abi::call<void>(0x0207d948u, this, val_1);
    mFlags.set(Flag_Changeable);
}

void ForkToggleFreeMoving::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mLeaveChoice_s), 0x0);
    botw::abi::tail_call<void>(0x0207d948u, this, val_1);
}

BOTW_EXPORT(0x0207d96c, &ForkToggleFreeMoving::enter_);
BOTW_EXPORT(0x0207d9b0, &ForkToggleFreeMoving::leave_);
BOTW_EXPORT(0x0207db30, &ForkToggleFreeMoving::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0207d798, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207d7ec, &ForkToggleFreeMoving::init_);
BOTW_EXPORT(0x0207d9bc, &ForkToggleFreeMoving::loadParams_);

BOTW_EXPORT(0x0207d728, &constructAction<ForkToggleFreeMoving, 0x1000e3e8u>);
BOTW_EXPORT(0x0207d9ac, &ForkToggleFreeMoving::calc_);

} // namespace uking::action
