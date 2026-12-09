// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLookAtObjectSeachAwareness.h"

namespace uking::action {

void LookAtObjectSeachAwareness::loadParams_() {
    botw::abi::call<void>(0x022e78a4u, this); // base::loadParams_
    getDynamicParam(&mIsRetrySearchBaseProc_d, "IsRetrySearchBaseProc");
}

BOTW_EXPORT(0x022e7fdc, &LookAtObjectSeachAwareness::loadParams_);

} // namespace uking::action
