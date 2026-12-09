// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLandTeleportConsiderCameraDir.h"

namespace uking::action {

void LandTeleportConsiderCameraDir::loadParams_() {
    botw::abi::call<void>(0x022cc3e4u, this); // uking::action::LandTeleport::loadParams_
    getStaticParam(&mCameraDirCoeff_s, "CameraDirCoeff");
}

bool LandTeleportConsiderCameraDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487048u, 0x10487044u, 0x1000f360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487040u, 0x1048703cu, 0x1000f350u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487038u, 0x10487034u, 0x1000f340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000f330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000f320u>>(type);
}

BOTW_EXPORT(0x0208241c, &LandTeleportConsiderCameraDir::loadParams_);

BOTW_EXPORT(0x020821f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022cc174u>);
BOTW_EXPORT(0x02082578, &LandTeleportConsiderCameraDir::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
