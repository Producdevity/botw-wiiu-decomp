// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqTimeredPlusRandomTwoAction.h"

namespace uking::ai {

void SeqTimeredPlusRandomTwoAction::loadParams_() {
    botw::abi::call<void>(0x0289783cu, this); // uking::ai::SeqTimeredTwoAction::loadParams_
    getStaticParam(&mFirstActionRandMax_s, "FirstActionRandMax");
    getStaticParam(&mSecondActionRandMax_s, "SecondActionRandMax");
}

BOTW_EXPORT(0x02897000, &SeqTimeredPlusRandomTwoAction::loadParams_);

} // namespace uking::ai
