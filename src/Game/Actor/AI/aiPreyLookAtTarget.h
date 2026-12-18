// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::ai {

class PreyLookAtTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<f32>> mLimitAngle_s{};
    gptr<const be<bool>> mIsUpdateViewPos_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    sead::Vector3f mViewPos{};
    u8 mFlag38{};
    BOTW_PAD(0x39, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PreyLookAtTarget, mLimitAngle_s, 0x20);
        BOTW_CHECK_OFFSET(PreyLookAtTarget, mIsUpdateViewPos_s, 0x24);
        BOTW_CHECK_OFFSET(PreyLookAtTarget, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(PreyLookAtTarget, mViewPos, 0x2c);
        BOTW_CHECK_OFFSET(PreyLookAtTarget, mFlag38, 0x38);
    }
};
BOTW_CHECK_SIZE(PreyLookAtTarget, 0x3c);

} // namespace uking::ai
