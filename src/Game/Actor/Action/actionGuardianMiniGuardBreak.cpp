// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniGuardBreak.h"

namespace uking::action {

void GuardianMiniGuardBreak::loadParams_() {
    botw::abi::call<void>(0x0226c240u, this); // uking::action::GuardBreak::loadParams_
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mGuardBreakASName_s, "GuardBreakASName");
    getStaticParam(&mOtherASName_s, "OtherASName");
}

BOTW_EXPORT(0x02270bdc, &GuardianMiniGuardBreak::loadParams_);

} // namespace uking::action
