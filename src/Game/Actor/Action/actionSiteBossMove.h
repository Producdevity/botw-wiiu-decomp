// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mAccRatio_s{};
    gptr<const be<f32>> mUpdownSpeed_s{};
    gptr<const be<f32>> mAmplitude_s{};
    gptr<const be<f32>> mRotateRate_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveDstPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossMove, mSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossMove, mAccRatio_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossMove, mUpdownSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossMove, mAmplitude_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossMove, mRotateRate_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossMove, mASName_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossMove, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossMove, mMoveDstPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(SiteBossMove, 0x34);

} // namespace uking::action
