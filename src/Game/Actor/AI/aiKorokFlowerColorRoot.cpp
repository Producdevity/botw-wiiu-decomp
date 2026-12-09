// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokFlowerColorRoot.h"

namespace uking::ai {

void KorokFlowerColorRoot::loadParams_() {
    getMapUnitParam(&mKorokFlowerColorNum_m, "KorokFlowerColorNum");
}

BOTW_EXPORT(0x026ea0dc, &KorokFlowerColorRoot::loadParams_);

} // namespace uking::ai
