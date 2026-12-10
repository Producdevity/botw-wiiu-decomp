// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowShootMoveWithStickOffset.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ArrowShootMoveWithStickOffset::loadParams_() {
    botw::abi::call<void>(0x020e29acu, this); // uking::action::ArrowShootMove::loadParams_
    getStaticParam(&mStickOffset_s, "StickOffset");
}

bool ArrowShootMoveWithStickOffset::init_(sead::Heap* heap) { return true; }

bool ArrowShootMoveWithStickOffset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104876bcu, 0x104876c0u, 0x1001d048u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876a4u, 0x104876a0u, 0x1001d038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001d028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001d018u>>(type);
}

void ArrowShootMoveWithStickOffset::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020e3f5cu, this, params);
}
void ArrowShootMoveWithStickOffset::calc_() { botw::abi::tail_call<void>(0x020e45dcu, this); }
void ArrowShootMoveWithStickOffset::leave_() { botw::abi::tail_call<void>(0x020e5140u, this); }

BOTW_EXPORT(0x020e8de0, &ArrowShootMoveWithStickOffset::enter_);
BOTW_EXPORT(0x020e8de4, &ArrowShootMoveWithStickOffset::calc_);
BOTW_EXPORT(0x020e8de8, &ArrowShootMoveWithStickOffset::leave_);
BOTW_EXPORT(0x020e8dec, &ArrowShootMoveWithStickOffset::loadParams_);

BOTW_EXPORT(0x020e8dd8, &ArrowShootMoveWithStickOffset::init_);
BOTW_EXPORT(0x020e9050, &ArrowShootMoveWithStickOffset::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x020e8d10,
    &constructActionWithPad<ArrowShootMoveWithStickOffset, 0x1001d080u, 0x020e26fcu, 0xe4u>);

} // namespace uking::action
