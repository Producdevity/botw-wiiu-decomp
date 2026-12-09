// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerAreaInOutSendMessage.h"

namespace uking::action {

void PlayerAreaInOutSendMessage::loadParams_() {
    botw::abi::call<void>(0x020deda0u, this); // uking::action::AreaInOutSendMessage::loadParams_
    getStaticParam(&mMessageSet_s, "MessageSet");
}

BOTW_EXPORT(0x0235ca04, &PlayerAreaInOutSendMessage::loadParams_);

} // namespace uking::action
