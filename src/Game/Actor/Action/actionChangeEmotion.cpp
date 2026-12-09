// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeEmotion.h"

namespace uking::action {

void ChangeEmotion::loadParams_() {
    getDynamicParam(&mIsOnlyFace_d, "IsOnlyFace");
    getDynamicParam(&mEmotionType_d, "EmotionType");
}

BOTW_EXPORT(0x02135b64, &ChangeEmotion::loadParams_);

} // namespace uking::action
