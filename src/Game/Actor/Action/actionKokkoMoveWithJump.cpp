// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoMoveWithJump.h"

namespace uking::action {

void KokkoMoveWithJump::loadParams_() {
    botw::abi::call<void>(0x022c7020u, this); // uking::action::KokkoMove::loadParams_
    getStaticParam(&mJumpSpeed_s, "JumpSpeed");
    getStaticParam(&mJumpDir_s, "JumpDir");
    getDynamicParam(&mIsJump_d, "IsJump");
}

BOTW_EXPORT(0x022c7874, &KokkoMoveWithJump::loadParams_);

} // namespace uking::action
