// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamNeckSpin.h"

namespace uking::action {

void BeamNeckSpin::loadParams_() {
    botw::abi::call<void>(0x02309b98u, this); // uking::action::NeckSpin::loadParams_
    getStaticParam(&mBeamRange_s, "BeamRange");
    getStaticParam(&mBeamBoneName_s, "BeamBoneName");
    getStaticParam(&mBeamActorKey_s, "BeamActorKey");
    getStaticParam(&mBeamActorName_s, "BeamActorName");
    getStaticParam(&mMuzzleOffset_s, "MuzzleOffset");
    getStaticParam(&mBeamDirection_s, "BeamDirection");
    getMapUnitParam(&mBeamRange_m, "BeamRange");
}

BOTW_EXPORT(0x02112678, &BeamNeckSpin::loadParams_);

} // namespace uking::action
