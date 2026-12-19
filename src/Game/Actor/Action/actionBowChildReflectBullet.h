// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BowChildReflectBullet : public ksys::act::ai::Action {
  public:
    static BowChildReflectBullet* construct(BowChildReflectBullet* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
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
    be<f32> mField48{};
    be<f32> mRandOffset4c{};
    be<f32> mField50{};
    be<f32> mField54{};
    be<u32> mField58{};
    be<u8> mFlag5c{};
    BOTW_PAD(0x5d, 0x03);
    be<f32> mField60{};
    be<f32> mField64{};
    be<f32> mField68{};
    BOTW_PAD(0x6c, 0x58);
    u8 mBytePairsC4[8]{};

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
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mField48, 0x48);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mRandOffset4c, 0x4c);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mField50, 0x50);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mField54, 0x54);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mField58, 0x58);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mFlag5c, 0x5c);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mField60, 0x60);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mField64, 0x64);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mField68, 0x68);
        BOTW_CHECK_OFFSET(BowChildReflectBullet, mBytePairsC4, 0xc4);
    }
};
BOTW_CHECK_SIZE(BowChildReflectBullet, 0xcc);

} // namespace uking::action
