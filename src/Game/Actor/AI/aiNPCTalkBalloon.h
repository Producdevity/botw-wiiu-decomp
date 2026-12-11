// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NPCTalkBalloon : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mDurationTime_s{};
    gptr<const be<s32>> mDelayFrame_s{};
    sead::SafeString mMessageId_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTalkBalloon, mDurationTime_s, 0x20);
        BOTW_CHECK_OFFSET(NPCTalkBalloon, mDelayFrame_s, 0x24);
        BOTW_CHECK_OFFSET(NPCTalkBalloon, mMessageId_d, 0x28);
        BOTW_CHECK_OFFSET(NPCTalkBalloon, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(NPCTalkBalloon, 0x34);

} // namespace uking::ai
