// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetSwarmMaterialAnimByDist.h"

namespace uking::action {

void ForkSetSwarmMaterialAnimByDist::loadParams_() {
    getStaticParam(&mApplyMaterialAnimNumPerFrame_s, "ApplyMaterialAnimNumPerFrame");
    getStaticParam(&mSetState_s, "SetState");
    getStaticParam(&mApplyMaterialAnimDist_s, "ApplyMaterialAnimDist");
    getStaticParam(&mMaterialAnimFrame_s, "MaterialAnimFrame");
    getStaticParam(&mMaterialAnimName_s, "MaterialAnimName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0221f204, &ForkSetSwarmMaterialAnimByDist::loadParams_);

} // namespace uking::action
