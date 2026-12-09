// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MoveLOSFeedback : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mFramesCooldownFeedback_s{};
    gptr<const be<f32>> mLOSCheckLength_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveLOSFeedback, mFramesCooldownFeedback_s, 0x20);
        BOTW_CHECK_OFFSET(MoveLOSFeedback, mLOSCheckLength_s, 0x24);
        BOTW_CHECK_OFFSET(MoveLOSFeedback, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(MoveLOSFeedback, 0x2c);

} // namespace uking::ai
