// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordSlowMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAfterImage0AppearFrame_s{};
    gptr<const be<f32>> mAfterImage1AppearFrame_s{};
    gptr<const be<f32>> mAppearFrame_s{};
    gptr<be<f32>> mCurrentFrame_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveDstPos_d{};
    gptr<sead::Vector3f> mAfterImage0Pos_d{};
    gptr<sead::Vector3f> mAfterImage1Pos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordSlowMove, mAfterImage0AppearFrame_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossSwordSlowMove, mAfterImage1AppearFrame_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossSwordSlowMove, mAppearFrame_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossSwordSlowMove, mCurrentFrame_d, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossSwordSlowMove, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordSlowMove, mMoveDstPos_d, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordSlowMove, mAfterImage0Pos_d, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordSlowMove, mAfterImage1Pos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordSlowMove, 0x30);

} // namespace uking::action
