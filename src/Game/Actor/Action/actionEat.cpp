// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEat.h"

namespace uking::action {

void Eat::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mIsHeal_s, "IsHeal");
}

BOTW_EXPORT(0x0217c274, &Eat::loadParams_);

} // namespace uking::action
