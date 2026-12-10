// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TeleportForceApperPosition : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x38]{};
    gptr<const be<s32>> mArriveAtTargetTimeOut_s{};
    gptr<const be<f32>> mArriveAtTargetRange_s{};
    gptr<const be<bool>> mIsArriveAtTarget_s{};
    sead::SafeString mHideEffectName_s{};
    gptr<sead::Vector3f> mAppearPosition_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TeleportForceApperPosition, mArriveAtTargetTimeOut_s, 0x48);
        BOTW_CHECK_OFFSET(TeleportForceApperPosition, mArriveAtTargetRange_s, 0x4c);
        BOTW_CHECK_OFFSET(TeleportForceApperPosition, mIsArriveAtTarget_s, 0x50);
        BOTW_CHECK_OFFSET(TeleportForceApperPosition, mHideEffectName_s, 0x54);
        BOTW_CHECK_OFFSET(TeleportForceApperPosition, mAppearPosition_d, 0x5c);
    }
};
BOTW_CHECK_SIZE(TeleportForceApperPosition, 0x60);

} // namespace uking::action
