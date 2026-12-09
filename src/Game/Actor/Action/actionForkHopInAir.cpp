// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkHopInAir.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkHopInAir::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b88u, 0x10488b8cu, 0x100547b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x100547a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054780u>>(type);
}

bool ForkHopInAir::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkHopInAir::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkHopInAir::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mHopHeight_s, "HopHeight");
}

void ForkHopInAir::calc_() { botw::abi::tail_call<void>(0x0221da14u, this); }

BOTW_EXPORT(0x0220ddd0, &ForkHopInAir::calc_);
BOTW_EXPORT(0x0220e064, &ForkHopInAir::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220dd14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x0220dd68, &ForkHopInAir::init_);
BOTW_EXPORT(0x0220ddd4, &ForkHopInAir::leave_);
BOTW_EXPORT(0x0220ddd8, &ForkHopInAir::loadParams_);

BOTW_EXPORT(0x0220dca8, &constructActionWithPad<ForkHopInAir, 0x100547d4u, 0x0221d928u, 0x8u>);

} // namespace uking::action
