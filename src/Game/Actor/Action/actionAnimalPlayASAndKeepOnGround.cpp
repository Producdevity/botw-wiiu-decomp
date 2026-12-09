// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalPlayASAndKeepOnGround.h"

namespace uking::action {

void AnimalPlayASAndKeepOnGround::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mDownImpulseScale_s, "DownImpulseScale");
    getStaticParam(&mIsUseDownImpulse_s, "IsUseDownImpulse");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
}

BOTW_EXPORT(0x020c88b4, &AnimalPlayASAndKeepOnGround::loadParams_);

} // namespace uking::action
