// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChemicalStayObjectRoot.h"

namespace uking::ai {

void ChemicalStayObjectRoot::loadParams_() { getStaticParam(&mIsCheckDelete_s, "IsCheckDelete"); }

BOTW_EXPORT(0x0253dafc, &ChemicalStayObjectRoot::loadParams_);

} // namespace uking::ai
