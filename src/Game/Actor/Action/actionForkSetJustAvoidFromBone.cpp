// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetJustAvoidFromBone.h"

namespace uking::action {

void ForkSetJustAvoidFromBone::loadParams_() {
    botw::abi::call<void>(0x0221e060u, this); // uking::action::ForkSetJustAvoid::loadParams_
    getStaticParam(&mTransBaseBoneName_s, "TransBaseBoneName");
    getStaticParam(&mRotBaseBoneName_s, "RotBaseBoneName");
    getStaticParam(&mBaseDir_s, "BaseDir");
}

BOTW_EXPORT(0x0221e85c, &ForkSetJustAvoidFromBone::loadParams_);

} // namespace uking::action
