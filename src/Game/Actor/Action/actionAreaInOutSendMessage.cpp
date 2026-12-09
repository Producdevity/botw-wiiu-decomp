// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaInOutSendMessage.h"

namespace uking::action {

void AreaInOutSendMessage::loadParams_() { getStaticParam(&mBufferNum_s, "BufferNum"); }

BOTW_EXPORT(0x020deda0, &AreaInOutSendMessage::loadParams_);

} // namespace uking::action
