// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAerialAcrobatics.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkAerialAcrobatics::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887bcu, 0x104887c0u, 0x1004aca4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004ac94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004ac84u>>(type);
}

bool ForkAerialAcrobatics::init_(sead::Heap* heap) { return true; }

void ForkAerialAcrobatics::loadParams_() {
    getStaticParam(&mSpeedKeepRatio_s, "SpeedKeepRatio");
    getStaticParam(&mRotSpeedKeepRatio_s, "RotSpeedKeepRatio");
    getStaticParam(&mMinGravityScale_s, "MinGravityScale");
    getStaticParam(&mGravityPer_s, "GravityPer");
    getStaticParam(&mRetGravityPer_s, "RetGravityPer");
    getStaticParam(&mIsStopGravitySpeed_s, "IsStopGravitySpeed");
}

void ForkAerialAcrobatics::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        mFlags.set(Flag_Changeable);
        return;
    }
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0xe0);
    detail::writeField<f32>(this, 0x34, fval_3);
    mFlags.set(Flag_Changeable);
}

void ForkAerialAcrobatics::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(this, 0x34);
    botw::abi::call<void>(0x0344a37cu, res_1, fval_2);
}

BOTW_EXPORT(0x021e2ca0, &ForkAerialAcrobatics::enter_);
BOTW_EXPORT(0x021e2f3c, &ForkAerialAcrobatics::leave_);
BOTW_EXPORT(0x021e3164, &ForkAerialAcrobatics::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021e2c44, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e2c98, &ForkAerialAcrobatics::init_);
BOTW_EXPORT(0x021e2f7c, &ForkAerialAcrobatics::loadParams_);

} // namespace uking::action
