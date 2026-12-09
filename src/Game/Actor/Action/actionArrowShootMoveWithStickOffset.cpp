// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowShootMoveWithStickOffset.h"

namespace uking::action {

void ArrowShootMoveWithStickOffset::loadParams_() {
    botw::abi::call<void>(0x020e29acu, this); // uking::action::ArrowShootMove::loadParams_
    getStaticParam(&mStickOffset_s, "StickOffset");
}

BOTW_EXPORT(0x020e8dec, &ArrowShootMoveWithStickOffset::loadParams_);

} // namespace uking::action
