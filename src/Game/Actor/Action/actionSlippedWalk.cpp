// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSlippedWalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SlippedWalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a860u, 0x1048a864u, 0x100a727cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a85cu, 0x1048a858u, 0x100a726cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a725cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a724cu>>(type);
}

bool SlippedWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023ea8b0u, this, heap);
}
void SlippedWalk::calc_() { botw::abi::tail_call<void>(0x023eac04u, this); }
void SlippedWalk::leave_() { botw::abi::tail_call<void>(0x023eb334u, this); }

void SlippedWalk::loadParams_() {
    botw::abi::call<void>(0x023eb338u, this);
    getStaticParam(&mASName_s, "ASName");
}

void SlippedWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023ea8b8u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x6c);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x023eba2c, &SlippedWalk::enter_);
BOTW_EXPORT(0x023eba94, &SlippedWalk::loadParams_);
BOTW_EXPORT(0x023eba28, &SlippedWalk::init_);
BOTW_EXPORT(0x023eba8c, &SlippedWalk::calc_);
BOTW_EXPORT(0x023eba90, &SlippedWalk::leave_);
BOTW_EXPORT(0x023eb9d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023ea85cu>);
BOTW_EXPORT(0x023ebb88, &SlippedWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
