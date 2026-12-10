// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSlippedCircleWalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SlippedCircleWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a850u, 0x1048a854u, 0x100a6f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a84cu, 0x1048a848u, 0x100a6f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a6f20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a6f10u>>(type);
}

bool SlippedCircleWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023e93b8u, this, heap);
}
void SlippedCircleWalk::calc_() { botw::abi::tail_call<void>(0x023e9488u, this); }
void SlippedCircleWalk::leave_() { botw::abi::tail_call<void>(0x023e9bd4u, this); }

void SlippedCircleWalk::loadParams_() {
    botw::abi::call<void>(0x023e9bd8u, this);
    getStaticParam(&mASName_s, "ASName");
}

void SlippedCircleWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023e93c0u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x54);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x023ea504, &SlippedCircleWalk::enter_);
BOTW_EXPORT(0x023ea56c, &SlippedCircleWalk::loadParams_);
BOTW_EXPORT(0x023ea500, &SlippedCircleWalk::init_);
BOTW_EXPORT(0x023ea564, &SlippedCircleWalk::calc_);
BOTW_EXPORT(0x023ea568, &SlippedCircleWalk::leave_);
BOTW_EXPORT(0x023ea4ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023e9364u>);
BOTW_EXPORT(0x023ea660, &SlippedCircleWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
