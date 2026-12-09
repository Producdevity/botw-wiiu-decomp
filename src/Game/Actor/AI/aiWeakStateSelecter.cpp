// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeakStateSelecter.h"

namespace uking::ai {

void WeakStateSelecter::loadParams_() {
    getStaticParam(&mIsAlwaysUpdate_s, "IsAlwaysUpdate");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
}

BOTW_EXPORT(0x0296f770, &WeakStateSelecter::loadParams_);

} // namespace uking::ai
