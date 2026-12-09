// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemPartRoot.h"

namespace uking::ai {

void GolemPartRoot::loadParams_() {
    botw::abi::call<void>(0x028750e4u, this); // base::loadParams_
    getStaticParam(&mChemFieldScale_s, "ChemFieldScale");
    getStaticParam(&mNormalAS_s, "NormalAS");
    getStaticParam(&mActiveAS_s, "ActiveAS");
    getAITreeVariable(&mGolemPartInitialIceMagic_a, "GolemPartInitialIceMagic");
    getAITreeVariable(&mGolemPartInitialBurn_a, "GolemPartInitialBurn");
}

BOTW_EXPORT(0x0265d7e8, &GolemPartRoot::loadParams_);

} // namespace uking::ai
