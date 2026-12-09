// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AssassinBossIronBallAppear : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mIronBallNum_s{};
    gptr<const be<f32>> mCreateDist_s{};
    gptr<const be<f32>> mBackDist_s{};
    gptr<const be<f32>> mTopOffsetY_s{};
    gptr<const be<f32>> mBaseOffsetY_s{};
    gptr<const be<f32>> mUDLimit_s{};
    sead::SafeString mIronBallPartsName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mIronBallNum_s, 0x10);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mCreateDist_s, 0x14);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mBackDist_s, 0x18);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mTopOffsetY_s, 0x1c);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mBaseOffsetY_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mUDLimit_s, 0x24);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAppear, mIronBallPartsName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(AssassinBossIronBallAppear, 0x30);

} // namespace uking::action
