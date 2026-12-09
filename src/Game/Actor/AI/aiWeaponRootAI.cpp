// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeaponRootAI.h"

namespace uking::ai {

void WeaponRootAI::loadParams_() {
    getStaticParam(&mBlinkFrame_s, "BlinkFrame");
    getStaticParam(&mFallOutSpeed_s, "FallOutSpeed");
    getStaticParam(&mLandNoiseLevel_s, "LandNoiseLevel");
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
    getMapUnitParam(&mIsEmitLandNoise_m, "IsEmitLandNoise");
}

BOTW_EXPORT(0x0327d848, &WeaponRootAI::loadParams_);

} // namespace uking::ai
