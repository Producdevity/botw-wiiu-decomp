// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPlayASAdapt.h"

namespace uking::action {

void PlayerPlayASAdapt::loadParams_() {
    botw::abi::call<void>(0x02358bdcu, this); // uking::action::PlayASForDemo::loadParams_
    getDynamicParam(&mIsOneTimeEndKeep_d, "IsOneTimeEndKeep");
    getDynamicParam(&mNoErrorCheck_d, "NoErrorCheck");
}

BOTW_EXPORT(0x02cbd158, &PlayerPlayASAdapt::loadParams_);

} // namespace uking::action
