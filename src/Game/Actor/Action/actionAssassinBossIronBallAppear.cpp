// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAppear.h"

namespace uking::action {

void AssassinBossIronBallAppear::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mCreateDist_s, "CreateDist");
    getStaticParam(&mBackDist_s, "BackDist");
    getStaticParam(&mTopOffsetY_s, "TopOffsetY");
    getStaticParam(&mBaseOffsetY_s, "BaseOffsetY");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mUDLimit_s, "UDLimit");
}

BOTW_EXPORT(0x020eea84, &AssassinBossIronBallAppear::loadParams_);

} // namespace uking::action
