// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTimidityEnemyDrawback.h"

namespace uking::ai {

void TimidityEnemyDrawback::loadParams_() {
    getStaticParam(&mEscapeDist_s, "EscapeDist");
    getStaticParam(&mEscapeDistFromHome_s, "EscapeDistFromHome");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02936ab0, &TimidityEnemyDrawback::loadParams_);

} // namespace uking::ai
