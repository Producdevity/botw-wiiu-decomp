// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StopASPlay::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x100a9dd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a9dc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a9db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a9da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a9d98u>>(type);
}

void StopASPlay::calc_() { botw::abi::tail_call<void>(0x023fe96cu, this); }

void StopASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    void* ptr_1 = detail::readPtr(this, 0x1c);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(detail::fieldPtr(this, 0x1c), 0x4, 0x1c);
    void* ptr_4 = detail::readPtr(this, 0x18);
    u32 val_5 = detail::readField<u32>(this, 0x1c);
    u8 val_6 = detail::readField<u8>(ptr_4, 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_5, val_6, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x023fe5b0, &StopASPlay::enter_);
BOTW_EXPORT(0x023fe62c, &StopASPlay::calc_);
BOTW_EXPORT(0x023fe754, &StopASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023fe898, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
