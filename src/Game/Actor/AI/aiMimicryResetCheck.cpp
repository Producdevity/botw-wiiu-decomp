// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMimicryResetCheck.h"

namespace uking::ai {

void MimicryResetCheck::loadParams_() {
    getStaticParam(&mResetRate_s, "ResetRate");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

BOTW_EXPORT(0x02767c58, &MimicryResetCheck::loadParams_);

} // namespace uking::ai
