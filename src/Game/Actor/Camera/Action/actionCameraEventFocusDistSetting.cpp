// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventFocusDistSetting.h"

namespace uking::action {

void CameraEventFocusDistSetting::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mFocusDistStart_d, "FocusDistStart");
    getDynamicParam(&mFocusDistEnd_d, "FocusDistEnd");
}

bool CameraEventFocusDistSetting::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc18u, 0x1049057cu, 0x101b5440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b5430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b5420u>>(type);
}

BOTW_EXPORT(0x02ba914c, &CameraEventFocusDistSetting::loadParams_);

BOTW_EXPORT(0x02baa0dc, &CameraEventFocusDistSetting::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
