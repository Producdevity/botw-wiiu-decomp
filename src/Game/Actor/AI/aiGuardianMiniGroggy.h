// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniGroggy : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mChanceTime_s{};
    sead::SafeString mRestartASName_s{};
    sead::SafeString mDefaultASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniGroggy, mChanceTime_s, 0x20);
        BOTW_CHECK_OFFSET(GuardianMiniGroggy, mRestartASName_s, 0x24);
        BOTW_CHECK_OFFSET(GuardianMiniGroggy, mDefaultASName_s, 0x2c);
        BOTW_CHECK_OFFSET(GuardianMiniGroggy, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(GuardianMiniGroggy, 0x38);

} // namespace uking::ai
