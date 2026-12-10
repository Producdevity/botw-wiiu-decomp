// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSlippedBackWalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SlippedBackWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a840u, 0x1048a844u, 0x100a6ab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a838u, 0x1048a83cu, 0x100a6aa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487578u, 0x1048757cu, 0x100a6a94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a6a84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a6a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a6a64u>>(type);
}

bool SlippedBackWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023e8e00u, this, heap);
}
void SlippedBackWalk::calc_() { botw::abi::tail_call<void>(0x023e8e0cu, this); }
void SlippedBackWalk::leave_() { botw::abi::tail_call<void>(0x023e8e10u, this); }

void SlippedBackWalk::loadParams_() {
    botw::abi::call<void>(0x023e8e14u, this);
    getStaticParam(&mASName_s, "ASName");
}

void SlippedBackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023e8e08u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x80);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x023e8a60, &SlippedBackWalk::enter_);
BOTW_EXPORT(0x023e8ac8, &SlippedBackWalk::loadParams_);
BOTW_EXPORT(0x023e8a5c, &SlippedBackWalk::init_);
BOTW_EXPORT(0x023e8ac0, &SlippedBackWalk::calc_);
BOTW_EXPORT(0x023e8ac4, &SlippedBackWalk::leave_);
BOTW_EXPORT(0x023e8a08, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023e8da4u>);
BOTW_EXPORT(0x023e8bb8, &SlippedBackWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
