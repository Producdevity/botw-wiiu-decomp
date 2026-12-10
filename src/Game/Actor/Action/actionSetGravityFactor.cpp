// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetGravityFactor.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetGravityFactor::loadParams_() { getStaticParam(&mValue_s, "Value"); }

bool SetGravityFactor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4ecu, 0x1048a4f0u, 0x1009b478u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b468u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b458u>>(type);
}

void SetGravityFactor::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        mFlags.set(Flag_Changeable);
        return;
    }
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mValue_s), 0x0);
    botw::abi::call<void>(0x0348cfa4u, val_1, fval_3);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x023a630c, &SetGravityFactor::enter_);
BOTW_EXPORT(0x023a6244, &constructAction<SetGravityFactor, 0x1009b498u>);
BOTW_EXPORT(0x023a62b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a6364, &SetGravityFactor::loadParams_);
BOTW_EXPORT(0x023a6484, &SetGravityFactor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
