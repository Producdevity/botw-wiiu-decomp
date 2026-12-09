// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddCarriedBase.h"

namespace uking::ai {

void AddCarriedBase::loadParams_() {
    getStaticParam(&mFailDistance_s, "FailDistance");
    getStaticParam(&mIsRecoverCharCtrlAxis_s, "IsRecoverCharCtrlAxis");
    getStaticParam(&mIsUseConstraint_s, "IsUseConstraint");
    getStaticParam(&mHoldOnXLinkKey_s, "HoldOnXLinkKey");
}

BOTW_EXPORT(0x024beb4c, &AddCarriedBase::loadParams_);

} // namespace uking::ai
