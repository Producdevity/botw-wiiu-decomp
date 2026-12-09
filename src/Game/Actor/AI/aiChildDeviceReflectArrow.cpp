// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChildDeviceReflectArrow.h"

namespace uking::ai {

void ChildDeviceReflectArrow::loadParams_() {
    botw::abi::call<void>(0x0297d4a4u, this); // uking::ai::WithoutWeaponArrow::loadParams_
    getStaticParam(&mReflectCountMax_s, "ReflectCountMax");
    getStaticParam(&mReflectAimSpeed_s, "ReflectAimSpeed");
    getStaticParam(&mReflectAccel_s, "ReflectAccel");
}

BOTW_EXPORT(0x0253f9bc, &ChildDeviceReflectArrow::loadParams_);

} // namespace uking::ai
