// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemFindPlayer.h"

namespace uking::ai {

void GolemFindPlayer::loadParams_() {
    botw::abi::call<void>(0x02653034u, this); // base::loadParams_
    getStaticParam(&mSearchExplosiveDist_s, "SearchExplosiveDist");
}

BOTW_EXPORT(0x0265a9d4, &GolemFindPlayer::loadParams_);

} // namespace uking::ai
