// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHornUse.h"

namespace uking::action {

void HornUse::loadParams_() {
    botw::abi::call<void>(0x021958e4u, this); // uking::action::EquipHornUseBase::loadParams_
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSpreadTime_s, "SpreadTime");
    getStaticParam(&mTerrorLevel_s, "TerrorLevel");
    getStaticParam(&mNoticeMaskState_s, "NoticeMaskState");
}

BOTW_EXPORT(0x0227e5f0, &HornUse::loadParams_);

} // namespace uking::action
