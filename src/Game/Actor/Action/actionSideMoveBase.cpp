// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideMoveBase.h"

namespace uking::action {

void SideMoveBase::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this); // base::loadParams_
    getStaticParam(&mLeftMove_s, "LeftMove");
}

BOTW_EXPORT(0x023b655c, &SideMoveBase::loadParams_);

} // namespace uking::action
