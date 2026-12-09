// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonThrowMultiActorRoot.h"

namespace uking::ai {

void GanonThrowMultiActorRoot::loadParams_() {
    botw::abi::call<void>(0x026485a4u, this); // uking::ai::GanonThrowActorRoot::loadParams_
    getStaticParam(&mPartsName1_s, "PartsName1");
    getStaticParam(&mPartsName2_s, "PartsName2");
    getStaticParam(&mPartsName3_s, "PartsName3");
    getStaticParam(&mPartsName4_s, "PartsName4");
    getStaticParam(&mPartsName5_s, "PartsName5");
    getStaticParam(&mPartsName6_s, "PartsName6");
    getStaticParam(&mPartsName7_s, "PartsName7");
    getStaticParam(&mPartsName8_s, "PartsName8");
}

BOTW_EXPORT(0x0264a558, &GanonThrowMultiActorRoot::loadParams_);

} // namespace uking::ai
