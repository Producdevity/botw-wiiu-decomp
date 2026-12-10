// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysForceGetUpWithOffset.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAlwaysForceGetUpWithOffset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887fcu, 0x10488800u, 0x1004b5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104887e8u, 0x104887e4u, 0x1004b5d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b5b8u>>(type);
}

bool ForkAlwaysForceGetUpWithOffset::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e4384u, this, heap);
}
void ForkAlwaysForceGetUpWithOffset::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021e45b4u, this, params);
}
void ForkAlwaysForceGetUpWithOffset::leave_() { botw::abi::tail_call<void>(0x021e4860u, this); }

void ForkAlwaysForceGetUpWithOffset::loadParams_() {
    botw::abi::call<void>(0x021e4924u, this);
    getStaticParam(&mRotCenterPos_s, "RotCenterPos");
}

BOTW_EXPORT(0x021e5038, &ForkAlwaysForceGetUpWithOffset::loadParams_);
BOTW_EXPORT(0x021e4ee8, &ForkAlwaysForceGetUpWithOffset::init_);
BOTW_EXPORT(0x021e4eec, &ForkAlwaysForceGetUpWithOffset::enter_);
BOTW_EXPORT(0x021e5034, &ForkAlwaysForceGetUpWithOffset::leave_);
BOTW_EXPORT(0x021e4e94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e4268u>);
BOTW_EXPORT(0x021e5180, &ForkAlwaysForceGetUpWithOffset::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x021e4e28,
    &constructActionWithPad<ForkAlwaysForceGetUpWithOffset, 0x1004b610u, 0x021e4194u, 0x4cu>);

} // namespace uking::action
