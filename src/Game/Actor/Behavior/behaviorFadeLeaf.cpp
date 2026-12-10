// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorFadeLeaf.h"

namespace uking::behavior {

bool FadeLeaf::init_(sead::Heap*) {
    for (s32 i = 0; i < 6; ++i)
        mLeafIndices[i] = -1;
    return true;
}

BOTW_EXPORT(0x029bac40, &FadeLeaf::init_);

} // namespace uking::behavior
