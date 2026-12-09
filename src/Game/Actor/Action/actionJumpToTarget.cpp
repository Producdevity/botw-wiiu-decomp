// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpToTarget.h"

namespace uking::action {

void JumpToTarget::loadParams_() {
    botw::abi::call<void>(0x022c0f2cu, this); // base::loadParams_
    getStaticParam(&mPreJumpAS_s, "PreJumpAS");
    getStaticParam(&mJumpAS_s, "JumpAS");
    getStaticParam(&mLandAS_s, "LandAS");
}

BOTW_EXPORT(0x022c00bc, &JumpToTarget::loadParams_);

} // namespace uking::action
