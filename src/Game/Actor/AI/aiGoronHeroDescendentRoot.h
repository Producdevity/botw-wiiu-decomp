// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GoronHeroDescendentRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mGuardEndDelayTime_s{};
    gptr<const be<s32>> mWhistleReactTimeGo_s{};
    gptr<const be<s32>> mWhistleReactTimeStop_s{};
    gptr<const be<s32>> mAppearWaitTime_s{};
    gptr<const be<f32>> mPlayerNearDist_s{};
    gptr<const be<f32>> mPlayerLeaveDist_s{};
    gptr<const be<f32>> mPlayerSeparateDist_s{};
    sead::SafeString mFollowModeFlagName_s{};
    gptr<const sead::Vector3f> mPlayerFollowOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mGuardEndDelayTime_s, 0x20);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mWhistleReactTimeGo_s, 0x24);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mWhistleReactTimeStop_s, 0x28);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mAppearWaitTime_s, 0x2c);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mPlayerNearDist_s, 0x30);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mPlayerLeaveDist_s, 0x34);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mPlayerSeparateDist_s, 0x38);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mFollowModeFlagName_s, 0x3c);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mPlayerFollowOffset_s, 0x44);
    }
};
BOTW_CHECK_SIZE(GoronHeroDescendentRoot, 0x48);

} // namespace uking::ai
