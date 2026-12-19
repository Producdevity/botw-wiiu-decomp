// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ArrowShootMove : public ksys::act::ai::Action {
  public:
    static ArrowShootMove* construct(ArrowShootMove* self, const InitArg* arg);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsShootByPlayer_d{};
    gptr<sead::Vector3f> mFirstSpeed_d{};
    gptr<be<f32>> mAccel_d{};
    gptr<be<f32>> mAimSpeed_d{};
    gptr<be<f32>> mFallAccel_d{};
    gptr<be<f32>> mFallAimSpeed_d{};
    gptr<be<f32>> mGravity_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<be<f32>> mAtPoint_d{};
    gptr<be<f32>> mAtRange_d{};
    gptr<be<f32>> mAtImpulse_d{};
    gptr<be<f32>> mAtImpact_d{};
    gptr<sead::Vector3f> mRelativeVel_d{};
    gptr<be<s32>> mAtAttr_d{};
    gptr<be<s32>> mAtMinDamage_d{};
    gptr<const be<f32>> mFallSpeedRatioByRange_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ArrowShootMove, mIsShootByPlayer_d, 0x10);
        BOTW_CHECK_OFFSET(ArrowShootMove, mFirstSpeed_d, 0x14);
        BOTW_CHECK_OFFSET(ArrowShootMove, mAccel_d, 0x18);
        BOTW_CHECK_OFFSET(ArrowShootMove, mAimSpeed_d, 0x1c);
        BOTW_CHECK_OFFSET(ArrowShootMove, mFallAccel_d, 0x20);
        BOTW_CHECK_OFFSET(ArrowShootMove, mFallAimSpeed_d, 0x24);
        BOTW_CHECK_OFFSET(ArrowShootMove, mGravity_d, 0x28);
        BOTW_CHECK_OFFSET(ArrowShootMove, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(ArrowShootMove, mAtPoint_d, 0x30);
        BOTW_CHECK_OFFSET(ArrowShootMove, mAtRange_d, 0x34);
        BOTW_CHECK_OFFSET(ArrowShootMove, mAtImpulse_d, 0x38);
        BOTW_CHECK_OFFSET(ArrowShootMove, mAtImpact_d, 0x3c);
        BOTW_CHECK_OFFSET(ArrowShootMove, mRelativeVel_d, 0x40);
        BOTW_CHECK_OFFSET(ArrowShootMove, mAtAttr_d, 0x44);
        BOTW_CHECK_OFFSET(ArrowShootMove, mAtMinDamage_d, 0x48);
        BOTW_CHECK_OFFSET(ArrowShootMove, mFallSpeedRatioByRange_s, 0x4c);
    }
};
BOTW_CHECK_SIZE(ArrowShootMove, 0x50);

} // namespace uking::action
