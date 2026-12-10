// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LinearFlyAttackBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mAttackSpeed_s{};
    gptr<const be<f32>> mAttackSlowDownRatio_s{};
    gptr<const be<f32>> mTargetHeightOffset_s{};
    gptr<const be<f32>> mThroughDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LinearFlyAttackBase, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(LinearFlyAttackBase, mAttackSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(LinearFlyAttackBase, mAttackSlowDownRatio_s, 0x18);
        BOTW_CHECK_OFFSET(LinearFlyAttackBase, mTargetHeightOffset_s, 0x1c);
        BOTW_CHECK_OFFSET(LinearFlyAttackBase, mThroughDist_s, 0x20);
        BOTW_CHECK_OFFSET(LinearFlyAttackBase, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(LinearFlyAttackBase, 0x28);

} // namespace uking::action
