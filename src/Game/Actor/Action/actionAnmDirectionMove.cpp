// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDirectionMove.h"

namespace uking::action {

void AnmDirectionMove::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mUsereachableCheck_s, "UsereachableCheck");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x020ceed0, &AnmDirectionMove::loadParams_);

} // namespace uking::action
