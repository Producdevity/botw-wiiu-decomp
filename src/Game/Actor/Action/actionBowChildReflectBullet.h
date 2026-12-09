// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BowChildReflectBullet : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mOffsetLength_s{};
    gptr<const be<f32>> mTargetOffsetY_s{};
    gptr<const be<f32>> mTargetMoveOffset_s{};
    gptr<const be<f32>> mTargetMoveOffsetRandRange_s{};
    gptr<const be<f32>> mMoveRotateRate_s{};
    gptr<const be<f32>> mMoveRotateMax_s{};
    gptr<const be<f32>> mMoveRotateMin_s{};
    gptr<be<s32>> mID_d{};
    gptr<be<f32>> mXRotateAngle_d{};
    gptr<be<bool>> mIsReflectAmongChild_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mParentActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mMoveSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mOffsetLength_s, 0x14);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mTargetOffsetY_s, 0x18);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mTargetMoveOffset_s, 0x1c);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mTargetMoveOffsetRandRange_s, 0x20);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mMoveRotateRate_s, 0x24);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mMoveRotateMax_s, 0x28);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mMoveRotateMin_s, 0x2c);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mID_d, 0x30);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mXRotateAngle_d, 0x34);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mIsReflectAmongChild_d, 0x38);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mMoveTargetPos_d, 0x40);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mParentActor_d, 0x44);
    }
};
BOTW_CHECK_SIZE(BowChildReflectBullet, 0x48);

} // namespace uking::action
