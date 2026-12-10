// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionApplyHorizontalImpulse.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ApplyHorizontalImpulse::loadParams_() {
    getDynamicParam(&mDynVel_d, "DynVel");
    getDynamicParam(&mDynAngVel_d, "DynAngVel");
    getMapUnitParam(&mIsBreakable_m, "IsBreakable");
    getMapUnitParam(&mEnableToEmitSpEffect_m, "EnableToEmitSpEffect");
}

bool ApplyHorizontalImpulse::init_(sead::Heap* heap) { return true; }

void ApplyHorizontalImpulse::leave_() {}

bool ApplyHorizontalImpulse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875fcu, 0x10487600u, 0x1001b1f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b1e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b1d4u>>(type);
}

void ApplyHorizontalImpulse::calc_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x0348609cu, val_1);
    if (static_cast<s32>(res_2) == 1) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x0379a17cu, detail::ptrOf(mActor));
    if (res_3 != 0) {
        detail::writeField<u8>(this, 0x2c, static_cast<u8>(1u));
        return;
    }
    u8 val_4 = detail::readField<u8>(this, 0x2c);
    if (val_4 == 0) {
        return;
    }
    botw::abi::call<void>(0x03489294u, val_1, 1u);
}

BOTW_EXPORT(0x020dad40, &ApplyHorizontalImpulse::calc_);
BOTW_EXPORT(0x020dade8, &ApplyHorizontalImpulse::loadParams_);

BOTW_EXPORT(0x020dabb4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020dac08, &ApplyHorizontalImpulse::init_);
BOTW_EXPORT(0x020dade4, &ApplyHorizontalImpulse::leave_);
BOTW_EXPORT(0x020db340, &ApplyHorizontalImpulse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
