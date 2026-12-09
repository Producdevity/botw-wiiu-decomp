// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSmallDamageBackward.h"

namespace uking::action {

void SmallDamageBackward::loadParams_() {
    botw::abi::call<void>(0x022c4434u, this); // base::loadParams_
    getStaticParam(&mIsReStartASByDamage_s, "IsReStartASByDamage");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x023ec1a0, &SmallDamageBackward::loadParams_);

} // namespace uking::action
