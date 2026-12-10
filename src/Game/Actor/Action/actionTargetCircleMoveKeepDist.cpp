// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTargetCircleMoveKeepDist.h"

namespace uking::action {

bool TargetCircleMoveKeepDist::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abb0u, 0x1048abacu, 0x100b012cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892e0u, 0x104892e4u, 0x100b011cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b010cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b00fcu>>(type);
}

bool TargetCircleMoveKeepDist::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0241e5b8u, this, heap);
}
void TargetCircleMoveKeepDist::calc_() { botw::abi::tail_call<void>(0x0241e7d0u, this); }
void TargetCircleMoveKeepDist::leave_() { botw::abi::tail_call<void>(0x0241ef84u, this); }

void TargetCircleMoveKeepDist::loadParams_() {
    botw::abi::call<void>(0x0241ef88u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0241f9f4, &TargetCircleMoveKeepDist::loadParams_);
BOTW_EXPORT(0x0241f910, &TargetCircleMoveKeepDist::init_);
BOTW_EXPORT(0x0241f9ec, &TargetCircleMoveKeepDist::calc_);
BOTW_EXPORT(0x0241f9f0, &TargetCircleMoveKeepDist::leave_);
BOTW_EXPORT(0x0241fb44, &TargetCircleMoveKeepDist::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
