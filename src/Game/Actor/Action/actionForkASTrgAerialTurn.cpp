// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgAerialTurn.h"

namespace uking::action {

void ForkASTrgAerialTurn::loadParams_() {
    getStaticParam(&mPosStayRatio_s, "PosStayRatio");
    getStaticParam(&mRotStayRatio_s, "RotStayRatio");
    getStaticParam(&mAngSpd_s, "AngSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsOnASEventChangeable_s, "IsOnASEventChangeable");
    getStaticParam(&mIsUpdateRotSpd_s, "IsUpdateRotSpd");
}

BOTW_EXPORT(0x021eb974, &ForkASTrgAerialTurn::loadParams_);

} // namespace uking::action
