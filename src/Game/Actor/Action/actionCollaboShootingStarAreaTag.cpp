// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaboShootingStarAreaTag.h"

namespace uking::action {

void CollaboShootingStarAreaTag::loadParams_() {
    getMapUnitParam(&mcollaboSSFalloutFlagName_m, "collaboSSFalloutFlagName");
}

BOTW_EXPORT(0x02070704, &CollaboShootingStarAreaTag::loadParams_);

} // namespace uking::action
