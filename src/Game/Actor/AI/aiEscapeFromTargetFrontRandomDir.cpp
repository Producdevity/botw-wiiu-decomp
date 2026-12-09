// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEscapeFromTargetFrontRandomDir.h"

namespace uking::ai {

void EscapeFromTargetFrontRandomDir::loadParams_() {
    botw::abi::call<void>(0x02607194u, this); // uking::ai::EscapeFromTargetFront::loadParams_
    getStaticParam(&mInverseDirRatio_s, "InverseDirRatio");
}

BOTW_EXPORT(0x02607814, &EscapeFromTargetFrontRandomDir::loadParams_);

} // namespace uking::ai
