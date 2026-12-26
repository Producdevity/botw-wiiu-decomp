// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TargetPosRotFromMyPos : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mMinDist_s{};
    gptr<const be<bool>> mIsRandSign_s{};
    gptr<const sead::Vector3f> mAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    sead::Vector3f mCurrentAngle{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetPosRotFromMyPos, mMinDist_s, 0x24);
        BOTW_CHECK_OFFSET(TargetPosRotFromMyPos, mIsRandSign_s, 0x28);
        BOTW_CHECK_OFFSET(TargetPosRotFromMyPos, mAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(TargetPosRotFromMyPos, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(TargetPosRotFromMyPos, mCurrentAngle, 0x34);
    }
};
BOTW_CHECK_SIZE(TargetPosRotFromMyPos, 0x40);

} // namespace uking::ai
