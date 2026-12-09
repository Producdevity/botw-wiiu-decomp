// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastWeakPointOff.h"

namespace uking::action {

bool ForkGanonBeastWeakPointOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b48u, 0x10488b4cu, 0x10053d60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488b30u, 0x10488b34u, 0x10053d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10053d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10053d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10053d10u>>(type);
}

bool ForkGanonBeastWeakPointOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022092c0u, this, heap);
}
void ForkGanonBeastWeakPointOff::calc_() { botw::abi::tail_call<void>(0x022093e4u, this); }
void ForkGanonBeastWeakPointOff::leave_() { botw::abi::tail_call<void>(0x022094c4u, this); }
void ForkGanonBeastWeakPointOff::loadParams_() { botw::abi::tail_call<void>(0x022094c8u, this); }

BOTW_EXPORT(0x0220bed8, &ForkGanonBeastWeakPointOff::init_);
BOTW_EXPORT(0x0220bf88, &ForkGanonBeastWeakPointOff::calc_);
BOTW_EXPORT(0x0220bf8c, &ForkGanonBeastWeakPointOff::leave_);
BOTW_EXPORT(0x0220bf90, &ForkGanonBeastWeakPointOff::loadParams_);
BOTW_EXPORT(0x0220be84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0220926cu>);
BOTW_EXPORT(0x0220c084, &ForkGanonBeastWeakPointOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
