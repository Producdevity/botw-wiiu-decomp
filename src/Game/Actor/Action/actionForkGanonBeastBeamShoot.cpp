// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastBeamShoot.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkGanonBeastBeamShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mBeamActive = false;
    mFlags.set(Flag_Changeable);
    botw::abi::call<void>(0x02b144e4u, mBeamCtrl, detail::ptrOf(mBeamDir_s));
    const auto* offset = detail::ptrOf(mMuzzleOffset_s);
    mSavedMuzzleOffset.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(offset->x)));
    mSavedMuzzleOffset.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(offset->y)));
    mSavedMuzzleOffset.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(offset->z)));
}

bool ForkGanonBeastBeamShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b04u, 0x10488b00u, 0x10053248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10053238u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10053228u>>(type);
}

void ForkGanonBeastBeamShoot::loadParams_() {
    getStaticParam(&mBeamRange_s, "BeamRange");
    getStaticParam(&mBeamBoneName_s, "BeamBoneName");
    getStaticParam(&mBeamActorKey_s, "BeamActorKey");
    getStaticParam(&mBeamActorName_s, "BeamActorName");
    getStaticParam(&mMuzzleOffset_s, "MuzzleOffset");
    getStaticParam(&mBeamDir_s, "BeamDir");
}

BOTW_EXPORT(0x022082c4, &ForkGanonBeastBeamShoot::enter_);
BOTW_EXPORT(0x022085c0, &ForkGanonBeastBeamShoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022083d8, &ForkGanonBeastBeamShoot::loadParams_);

} // namespace uking::action
