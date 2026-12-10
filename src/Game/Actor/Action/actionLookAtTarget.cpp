// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLookAtTarget.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LookAtTarget::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899c0u, 0x104899bcu, 0x1007a5f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x1007a5e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007a5d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a5b4u>>(type);
}

void LookAtTarget::calc_() { botw::abi::tail_call<void>(0x024384e0u, this); }
void LookAtTarget::leave_() { botw::abi::tail_call<void>(0x02438dfcu, this); }

void LookAtTarget::loadParams_() {
    botw::abi::call<void>(0x0243800cu, this);
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void LookAtTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02438238u, this);
    void* ptr_1 = detail::readPtr(this, 0x60);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        mFlags.set(Flag_Changeable);
        return;
    }
    detail::vcallAt<void>(&mASKeyName_s, 0x4, 0x1c);
    u32 val_5 = detail::readField<u32>(this, 0x60);
    botw::abi::call<void>(0x037946f0u, this, val_5, 1u, 0u, 0u, -1.0f);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x022e8f64, &LookAtTarget::enter_);
BOTW_EXPORT(0x022e8ff0, &LookAtTarget::loadParams_);
BOTW_EXPORT(0x022e8fe8, &LookAtTarget::calc_);
BOTW_EXPORT(0x022e8fec, &LookAtTarget::leave_);
BOTW_EXPORT(0x022e9184, &LookAtTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
