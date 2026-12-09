// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqTimeredTwoAction.h"

namespace uking::ai {

void SeqTimeredTwoAction::loadParams_() {
    getStaticParam(&mFirstActionTime_s, "FirstActionTime");
    getStaticParam(&mSecondActionTime_s, "SecondActionTime");
    getStaticParam(&mAllActionTime_s, "AllActionTime");
}

BOTW_EXPORT(0x0289783c, &SeqTimeredTwoAction::loadParams_);

} // namespace uking::ai
