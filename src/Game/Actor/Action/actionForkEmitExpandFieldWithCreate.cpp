// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitExpandFieldWithCreate.h"

namespace uking::action {

void ForkEmitExpandFieldWithCreate::loadParams_() {
    botw::abi::call<void>(0x02200044u, this); // uking::action::ForkEmitExpandField::loadParams_
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mIsReuseActor_s, "IsReuseActor");
    getStaticParam(&mIsSetPartsLink_s, "IsSetPartsLink");
}

BOTW_EXPORT(0x02200e84, &ForkEmitExpandFieldWithCreate::loadParams_);

} // namespace uking::action
