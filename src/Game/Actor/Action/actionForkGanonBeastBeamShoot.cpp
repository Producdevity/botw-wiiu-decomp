// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastBeamShoot.h"

namespace uking::action {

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

BOTW_EXPORT(0x022085c0, &ForkGanonBeastBeamShoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022083d8, &ForkGanonBeastBeamShoot::loadParams_);

} // namespace uking::action
