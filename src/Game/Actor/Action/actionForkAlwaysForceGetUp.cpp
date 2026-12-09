// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysForceGetUp.h"

namespace uking::action {

void ForkAlwaysForceGetUp::loadParams_() {
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mRotSpdMin_s, "RotSpdMin");
    getStaticParam(&mRotSpdMax_s, "RotSpdMax");
    getStaticParam(&mIsUseCRBOffsetUnit_s, "IsUseCRBOffsetUnit");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

BOTW_EXPORT(0x021e4924, &ForkAlwaysForceGetUp::loadParams_);

} // namespace uking::action
