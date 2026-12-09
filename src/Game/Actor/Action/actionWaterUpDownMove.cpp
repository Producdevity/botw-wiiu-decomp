// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterUpDownMove.h"

namespace uking::action {

void WaterUpDownMove::loadParams_() {
    botw::abi::call<void>(0x0245ae00u, this); // uking::action::WaterDepthMoveBase::loadParams_
    getStaticParam(&mStartDepth_s, "StartDepth");
    getStaticParam(&mTargetDepth_s, "TargetDepth");
}

BOTW_EXPORT(0x024625d8, &WaterUpDownMove::loadParams_);

} // namespace uking::action
