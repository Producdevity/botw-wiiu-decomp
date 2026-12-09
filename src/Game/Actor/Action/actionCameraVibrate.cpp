// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraVibrate.h"

namespace uking::action {

void CameraVibrate::loadParams_() {
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
    getStaticParam(&mIsSound_s, "IsSound");
    getStaticParam(&mStartSoundName_s, "StartSoundName");
    getStaticParam(&mLoopSoundName_s, "LoopSoundName");
}

void CameraVibrate::enter_(ksys::act::ai::InlineParamPack* params) {}

bool CameraVibrate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486decu, 0x10486df0u, 0x1000b47cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b46cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b45cu>>(type);
}

BOTW_EXPORT(0x0206d0e0, &CameraVibrate::loadParams_);

BOTW_EXPORT(0x0206c92c, &CameraVibrate::enter_);
BOTW_EXPORT(0x0206d368, &CameraVibrate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
