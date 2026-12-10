// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelDirSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;

    bool isFailed() const;

  protected:
    gptr<const be<f32>> mBasePosOffsetFront_s{};
    gptr<const be<f32>> mBasePosOffsetBack_s{};
    gptr<const be<f32>> mFrontAngle_s{};
    gptr<const be<f32>> mBackAngle_s{};
    gptr<const be<bool>> mIsCheckOnlyXZ_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelDirSelect, mBasePosOffsetFront_s, 0x20);
        BOTW_CHECK_OFFSET(LynelDirSelect, mBasePosOffsetBack_s, 0x24);
        BOTW_CHECK_OFFSET(LynelDirSelect, mFrontAngle_s, 0x28);
        BOTW_CHECK_OFFSET(LynelDirSelect, mBackAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelDirSelect, mIsCheckOnlyXZ_s, 0x30);
        BOTW_CHECK_OFFSET(LynelDirSelect, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(LynelDirSelect, 0x38);

} // namespace uking::ai
