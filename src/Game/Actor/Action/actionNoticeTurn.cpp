// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNoticeTurn.h"

namespace uking::action {

void NoticeTurn::loadParams_() {
    botw::abi::call<void>(0x020ec0a8u, this); // base::loadParams_
    getStaticParam(&mNoDoubleNoticeTime_s, "NoDoubleNoticeTime");
}

BOTW_EXPORT(0x0230bb84, &NoticeTurn::loadParams_);

} // namespace uking::action
