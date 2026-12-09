// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGolemMaterialASPlay.h"

namespace uking::action {

void ForkGolemMaterialASPlay::loadParams_() {
    getStaticParam(&mTargetPartType_s, "TargetPartType");
    getStaticParam(&mASName_s, "ASName");
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

BOTW_EXPORT(0x0220cdc4, &ForkGolemMaterialASPlay::loadParams_);

} // namespace uking::action
