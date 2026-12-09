// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamosStaticBeam.h"

namespace uking::action {

void BeamosStaticBeam::loadParams_() {
    botw::abi::call<void>(0x023fe630u, this); // base::loadParams_
    getStaticParam(&mBeamRange_s, "BeamRange");
    getStaticParam(&mBeamSpeed_s, "BeamSpeed");
    getStaticParam(&mUseDynamicCutting_s, "UseDynamicCutting");
    getStaticParam(&mBeamBoneName_s, "BeamBoneName");
    getStaticParam(&mBeamActorName_s, "BeamActorName");
    getStaticParam(&mBeamActorKey_s, "BeamActorKey");
    getStaticParam(&mMuzzleOffset_s, "MuzzleOffset");
    getStaticParam(&mBeamDirection_s, "BeamDirection");
    getMapUnitParam(&mBeamRange_m, "BeamRange");
}

BOTW_EXPORT(0x02112dec, &BeamosStaticBeam::loadParams_);

} // namespace uking::action
