// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonRotateApp.h"

namespace uking::action {

void DungeonRotateApp::loadParams_() {
    botw::abi::call<void>(0x02176d44u, this); // uking::action::DungeonRotateBase::loadParams_
    getStaticParam(&mRotDirType_s, "RotDirType");
    getDynamicParam(&mDynTargetAng_d, "DynTargetAng");
}

BOTW_EXPORT(0x021756cc, &DungeonRotateApp::loadParams_);

} // namespace uking::action
