// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DragonMoveTo : public ksys::act::ai::Action {
  public:
    static DragonMoveTo* construct(DragonMoveTo* self, const InitArg* arg);
    static void destroy(DragonMoveTo* self, u32 flags);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    void updateUpVector_(const void* dragon, const sead::Vector3f& dragon_pos,
                         const sead::Vector3f& horz_dir, f32 horz_len, f32 dt);
    void updateRollAndMatrix_(const sead::Vector3f& move_dir, f32 roll_target, bool is_fixed);
    void updateBoneTargets_(const void* dragon);

    struct TargetItem {
        u8 handlePad[0x10]{};
        be<f32> mTimer{};
        u8 mFlag{};
        u8 tailPad[3]{};
    };
    BOTW_CHECK_SIZE(TargetItem, 0x18);

    gptr<const be<f32>> mRollMax_s{};
    gptr<const be<f32>> mRollSpeed_s{};
    gptr<const be<f32>> mRollMaxSpeed_s{};
    gptr<const be<f32>> mRollAmount_s{};
    gptr<const be<f32>> mRestoreUp_s{};
    gptr<const be<f32>> mBackAdjustAngle_s{};
    gptr<const be<f32>> mBackAdjustRestoreUp_s{};
    gptr<const be<f32>> mFixAngle_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mFrontDir_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    TargetItem mTargetItems[3]{};
    be<s32> mSub88Count{};
    gptr<u8> mSub88Buffer{};
    be<f32> mMtx[12]{};
    sead::Vector3f mUp{};
    be<f32> mRollAngle{};
    be<f32> mFloatD0{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonMoveTo, mRollMax_s, 0x10);
        BOTW_CHECK_OFFSET(DragonMoveTo, mRollSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(DragonMoveTo, mRollMaxSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(DragonMoveTo, mRollAmount_s, 0x1c);
        BOTW_CHECK_OFFSET(DragonMoveTo, mRestoreUp_s, 0x20);
        BOTW_CHECK_OFFSET(DragonMoveTo, mBackAdjustAngle_s, 0x24);
        BOTW_CHECK_OFFSET(DragonMoveTo, mBackAdjustRestoreUp_s, 0x28);
        BOTW_CHECK_OFFSET(DragonMoveTo, mFixAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(DragonMoveTo, mASName_s, 0x30);
        BOTW_CHECK_OFFSET(DragonMoveTo, mFrontDir_d, 0x38);
        BOTW_CHECK_OFFSET(DragonMoveTo, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(DragonMoveTo, mTargetItems, 0x40);
        BOTW_CHECK_OFFSET(DragonMoveTo, mSub88Count, 0x88);
        BOTW_CHECK_OFFSET(DragonMoveTo, mSub88Buffer, 0x8c);
        BOTW_CHECK_OFFSET(DragonMoveTo, mMtx, 0x90);
        BOTW_CHECK_OFFSET(DragonMoveTo, mUp, 0xc0);
        BOTW_CHECK_OFFSET(DragonMoveTo, mRollAngle, 0xcc);
        BOTW_CHECK_OFFSET(DragonMoveTo, mFloatD0, 0xd0);
    }
};
BOTW_CHECK_SIZE(DragonMoveTo, 0xd4);

} // namespace uking::action
