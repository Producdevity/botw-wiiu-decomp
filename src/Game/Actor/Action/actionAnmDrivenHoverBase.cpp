// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenHoverBase.h"

namespace uking::action {

void AnmDrivenHoverBase::loadParams_() {
    getStaticParam(&mMoveYLimit_s, "MoveYLimit");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mBaseHeight_d, "BaseHeight");
}

BOTW_EXPORT(0x020cfa10, &AnmDrivenHoverBase::loadParams_);

} // namespace uking::action
