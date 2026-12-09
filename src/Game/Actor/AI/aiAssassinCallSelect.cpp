// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinCallSelect.h"

namespace uking::ai {

void AssassinCallSelect::loadParams_() {
    botw::abi::call<void>(0x025989a4u, this); // base::loadParams_
    getStaticParam(&mChangeDemoName_s, "ChangeDemoName");
    getStaticParam(&mChangeDemoEPName_s, "ChangeDemoEPName");
}

BOTW_EXPORT(0x024f8028, &AssassinCallSelect::loadParams_);

} // namespace uking::ai
