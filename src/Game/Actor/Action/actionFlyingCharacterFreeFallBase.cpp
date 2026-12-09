// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeFallBase.h"

namespace uking::action {

void FlyingCharacterFreeFallBase::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mIsControlRotation_s, "IsControlRotation");
    getStaticParam(&mIsSetBackLastState_s, "IsSetBackLastState");
}

BOTW_EXPORT(0x021d84e4, &FlyingCharacterFreeFallBase::loadParams_);

} // namespace uking::action
