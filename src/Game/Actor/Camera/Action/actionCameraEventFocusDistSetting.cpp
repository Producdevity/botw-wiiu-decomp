// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventFocusDistSetting.h"
#include "Game/Actor/Action/actionVector.h"
#include "Game/Actor/Action/actionCommon.h"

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

void CameraEventFocusDistSetting::calc_() {
    constexpr u32 kEventMgr = 0x1046d3acu;
    constexpr s32 kCameraSettings = 0x550;
    auto* camera = botw::abi::call<void*>(0x02c0378cu, detail::fieldPtr(this, 0x10));
    auto* event_mgr = detail::readGlobalPtr(kEventMgr);
    if (camera == nullptr || event_mgr == nullptr)
        return;
    const f32 clip_length =
        botw::abi::call<f32>(0x031ca398u, event_mgr, static_cast<s32>(*mClipIndex_d));
    if (clip_length == 0.0f)
        return;
    const f32 clip_time =
        botw::abi::call<f32>(0x031ca378u, event_mgr, static_cast<s32>(*mClipIndex_d));
    const f32 end = *mFocusDistEnd_d;
    const f32 start = *mFocusDistStart_d;
    const f32 focus_dist = std::fma(end - start, detail::clampUnit(clip_time / clip_length), start);
    botw::abi::call<void>(0x02c10b64u, detail::fieldPtr(camera, kCameraSettings), 0, focus_dist);
}

BOTW_EXPORT(0x02ba914c, &CameraEventFocusDistSetting::loadParams_);

BOTW_EXPORT(0x02baa0dc, &CameraEventFocusDistSetting::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ba9034, &CameraEventFocusDistSetting::calc_);

} // namespace uking::action
