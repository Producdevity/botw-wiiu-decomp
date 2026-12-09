// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTerrainCalcCenter.h"

namespace uking::action {

void TerrainCalcCenter::loadParams_() {
    getDynamicParam(&mlevel_d, "level");
    getDynamicParam(&mtype_d, "type");
    getDynamicParam(&mmeshReso_d, "meshReso");
    getDynamicParam(&mpos_d, "pos");
}

BOTW_EXPORT(0x0326d5ac, &TerrainCalcCenter::loadParams_);

} // namespace uking::action
