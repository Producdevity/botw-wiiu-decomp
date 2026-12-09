// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAscendingCurrentFixedSize.h"

namespace uking::action {

void AscendingCurrentFixedSize::loadParams_() {
    botw::abi::call<void>(0x020eb244u, this); // base::loadParams_
    getStaticParam(&mDisableInDemo_s, "DisableInDemo");
    getStaticParam(&mSize_s, "Size");
}

BOTW_EXPORT(0x020eb618, &AscendingCurrentFixedSize::loadParams_);

} // namespace uking::action
