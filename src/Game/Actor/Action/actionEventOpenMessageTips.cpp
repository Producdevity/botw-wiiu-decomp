// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOpenMessageTips.h"

namespace uking::action {

void EventOpenMessageTips::loadParams_() {
    getDynamicParam(&mTipsType_d, "TipsType");
    getDynamicParam(&mMessageId_d, "MessageId");
}

BOTW_EXPORT(0x021acf54, &EventOpenMessageTips::loadParams_);

} // namespace uking::action
