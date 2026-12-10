// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FreeMoveToTarget : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x64]{};
    gptr<const be<s32>> mTargetUpdateInterval_s{};
    gptr<const be<f32>> mFinishRadius_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreeMoveToTarget, mTargetUpdateInterval_s, 0x74);
        BOTW_CHECK_OFFSET(FreeMoveToTarget, mFinishRadius_s, 0x78);
        BOTW_CHECK_OFFSET(FreeMoveToTarget, mTargetPos_d, 0x7c);
    }
};
BOTW_CHECK_SIZE(FreeMoveToTarget, 0x80);

} // namespace uking::action
