// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSimpleGrab.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkSimpleGrab::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488dc4u, 0x10488dc8u, 0x1005962cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488b68u, 0x10488b6cu, 0x1005961cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005960cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100595fcu>>(type);
}

bool ForkSimpleGrab::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0220d110u, this, heap);
}
void ForkSimpleGrab::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0220d118u, this, params);
}
void ForkSimpleGrab::calc_() { botw::abi::tail_call<void>(0x0220d124u, this); }
void ForkSimpleGrab::leave_() { botw::abi::tail_call<void>(0x0220d308u, this); }

void ForkSimpleGrab::loadParams_() {
    botw::abi::call<void>(0x0220d320u, this);
    getStaticParam(&mCheckRadius_s, "CheckRadius");
}

BOTW_EXPORT(0x0221fa30, &ForkSimpleGrab::loadParams_);
BOTW_EXPORT(0x0221fa20, &ForkSimpleGrab::init_);
BOTW_EXPORT(0x0221fa24, &ForkSimpleGrab::enter_);
BOTW_EXPORT(0x0221fa28, &ForkSimpleGrab::calc_);
BOTW_EXPORT(0x0221fa2c, &ForkSimpleGrab::leave_);
BOTW_EXPORT(0x0221f9cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0220d0bcu>);
BOTW_EXPORT(0x0221fce0, &ForkSimpleGrab::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0221f960, &constructActionWithPad<ForkSimpleGrab, 0x10059660u, 0x0220d048u, 0xcu>);

} // namespace uking::action
