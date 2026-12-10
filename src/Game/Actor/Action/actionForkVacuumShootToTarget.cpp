// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkVacuumShootToTarget.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkVacuumShootToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488bf8u, 0x10488bfcu, 0x1005b47cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b46cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b45cu>>(type);
}

bool ForkVacuumShootToTarget::init_(sead::Heap* heap) {
    (void)heap;
    return botw::abi::tail_call<bool>(0x02b7e15cu, detail::fieldPtr(this, 0x10));
}

void ForkVacuumShootToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    u32 res_2 = botw::abi::call<u32>(0x02b7e1d4u, detail::fieldPtr(this, 0x10));
    if (res_2 != 0) {
        void* ptr_3 = detail::readPtr(this, 0x64);
        u8 val_4 = detail::readField<u8>(ptr_3, 0x0);
        detail::writeField<u8>(this, 0x60, static_cast<u8>(val_4));
        return;
    }
    detail::setFailed(this);
}

void ForkVacuumShootToTarget::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x02b7e7bcu, detail::fieldPtr(this, 0x10));
    if (res_3 == 0) {
        return;
    }
    detail::vcallAt<void>(this, 0xc, 0x104);
}

BOTW_EXPORT(0x02227bf0, &ForkVacuumShootToTarget::init_);
BOTW_EXPORT(0x02227bf8, &ForkVacuumShootToTarget::enter_);
BOTW_EXPORT(0x02227c68, &ForkVacuumShootToTarget::calc_);
BOTW_EXPORT(0x02227e28, &ForkVacuumShootToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
