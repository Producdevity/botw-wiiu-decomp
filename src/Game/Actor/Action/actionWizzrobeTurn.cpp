// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeTurn.h"

namespace uking::action {

void WizzrobeTurn::loadParams_() {
    botw::abi::call<void>(0x022a0ee4u, this); // base::loadParams_
    getStaticParam(&mIsWaitASFinish_s, "IsWaitASFinish");
    getStaticParam(&mSucEndWithASFinish_s, "SucEndWithASFinish");
}

BOTW_EXPORT(0x0246c244, &WizzrobeTurn::loadParams_);

} // namespace uking::action
