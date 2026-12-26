// Verified against Wii U v208.
#pragma once

#include "Game/Actor/Action/actionCommon.h"

namespace uking::actor {

/// Whether the camera has just jumped to another place.
inline bool isCameraCut() {
    constexpr u32 kCameraState = 0x1047c210u;
    constexpr s32 kCutState = 0x13600;
    constexpr u32 kCutState_Cut = 2;
    return action::detail::readField<u32>(action::detail::readGlobalPtr(kCameraState), kCutState) ==
           kCutState_Cut;
}

} // namespace uking::actor
