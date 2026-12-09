// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFixableLiftable.h"

namespace uking::ai {

void FixableLiftable::loadParams_() {
    getStaticParam(&mCancelFixedScale_s, "CancelFixedScale");
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
}

BOTW_EXPORT(0x02614fc8, &FixableLiftable::loadParams_);

} // namespace uking::ai
