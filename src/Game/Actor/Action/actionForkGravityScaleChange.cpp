// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGravityScaleChange.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkGravityScaleChange::loadParams_() { getStaticParam(&mScale_s, "Scale"); }

bool ForkGravityScaleChange::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b78u, 0x10488b7cu, 0x10054504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100544f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100544e4u>>(type);
}

void ForkGravityScaleChange::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_2 == 0) {
            mFlags.set(Flag_Changeable);
            return;
        } else {
            f32 fres_4 = botw::abi::call<f32>(0x0348d008u, val_2);
            detail::writeField<f32>(this, 0x14, fres_4);
            f32 fval_5 = detail::readField<f32>(detail::ptrOf(mScale_s), 0x0);
            botw::abi::call<void>(0x0348cfa4u, val_2, fval_5);
            mFlags.set(Flag_Changeable);
            return;
        }
    } else {
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_1), 0xe0);
        detail::writeField<f32>(this, 0x14, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::ptrOf(mScale_s), 0x0);
        botw::abi::call<void>(0x0344a37cu, res_1, fval_8);
        mFlags.set(Flag_Changeable);
        return;
    }
}

void ForkGravityScaleChange::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        f32 fval_2 = detail::readField<f32>(this, 0x14);
        botw::abi::call<void>(0x0344a37cu, res_1, fval_2);
        return;
    }
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_3 == 0) {
        return;
    }
    f32 fval_4 = detail::readField<f32>(this, 0x14);
    botw::abi::call<void>(0x0348cfa4u, val_3, fval_4);
}

BOTW_EXPORT(0x0220d620, &ForkGravityScaleChange::enter_);
BOTW_EXPORT(0x0220d6c0, &ForkGravityScaleChange::leave_);
BOTW_EXPORT(0x0220d5c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220d72c, &ForkGravityScaleChange::loadParams_);
BOTW_EXPORT(0x0220d84c, &ForkGravityScaleChange::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
