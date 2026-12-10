// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WillBallAvoidCenterDist : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<f32>> mDist_s{};
    gptr<const be<f32>> mMaxDist_s{};
    gptr<const be<f32>> mMiddleDist_s{};
    gptr<sead::Vector3f> mCenterPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallAvoidCenterDist, mDist_s, 0x5c);
        BOTW_CHECK_OFFSET(WillBallAvoidCenterDist, mMaxDist_s, 0x60);
        BOTW_CHECK_OFFSET(WillBallAvoidCenterDist, mMiddleDist_s, 0x64);
        BOTW_CHECK_OFFSET(WillBallAvoidCenterDist, mCenterPos_d, 0x68);
    }
};
BOTW_CHECK_SIZE(WillBallAvoidCenterDist, 0x6c);

} // namespace uking::action
