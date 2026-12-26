// Weak points of Dark Beast Ganon. Verified against Wii U v208.
#pragma once

#include <array>

#include "Game/Actor/linkHandle.h"

namespace uking::action {

/// Value that an action shares with other actions through an AI tree variable.
template <typename T> struct WeakPointValue {
    gptr<const void> mVtable;
    T mValue;
};

/// Effect and sound of a weak point that is visible.
struct WeakPointEffect {
    actor::LinkHandle mEffect;
    actor::LinkHandle mSound;
    be<s32> mWeakPointIdx;
};
BOTW_CHECK_SIZE(WeakPointEffect, 0x14);

using WeakPointEffects = std::array<WeakPointEffect, 4>;

} // namespace uking::action
