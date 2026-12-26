// Camera shake requests of the rumble actions. Verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "math/seadVector.h"

namespace uking::action {

inline constexpr u32 kCameraShakeMgr = 0x1047b444u;
inline constexpr u32 kVector3Zero = 0x10549dd0u;
inline constexpr u32 kVector3Ex = 0x10549ddcu;
inline constexpr u32 kVector3Ey = 0x10549de8u;
inline constexpr u32 kCameraShakeType = 4;
inline constexpr f32 kCameraShakeDistance = 100.0f;

/// Request that the setup functions of the camera library fill in.
struct CameraShake {
    be<u32> mWords[11];
};

} // namespace uking::action
