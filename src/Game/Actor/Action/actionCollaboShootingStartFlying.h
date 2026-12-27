// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include <math/seadVector.h>

namespace uking::action {

class CollaboShootingStartFlying : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mMaxTime_s{};
    gptr<const be<f32>> mMinTime_s{};
    gptr<const be<f32>> mLookSuccessRate_s{};
    gptr<sead::SafeString> mCollaboShootingStarId_a{};
    be<u32> mStarIdHash{};
    sead::SafeString mStarIdName{};
    BOTW_PAD(0x2c, 0x10);
    sead::Vector3f mVec3c{};
    be<f32> mDuration48{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mMaxTime_s, 0x10);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mMinTime_s, 0x14);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mLookSuccessRate_s, 0x18);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mCollaboShootingStarId_a, 0x1c);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mStarIdHash, 0x20);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mStarIdName, 0x24);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mVec3c, 0x3c);
        BOTW_CHECK_OFFSET(CollaboShootingStartFlying, mDuration48, 0x48);
    }
};
BOTW_CHECK_SIZE(CollaboShootingStartFlying, 0x4c);

} // namespace uking::action
