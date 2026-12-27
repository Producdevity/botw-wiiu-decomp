// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MultiVacuumBase : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mAddTimeVacuuming_s{};
    gptr<const be<s32>> mAddTimeNearVacuuming_s{};
    gptr<const be<s32>> mVacuumNum_s{};
    gptr<const be<s32>> mChangeableTiming_s{};
    gptr<const be<f32>> mEndDist_s{};
    gptr<const be<f32>> mMaxDist_s{};
    gptr<const be<f32>> mTargetAccRate_s{};
    gptr<const be<f32>> mTargetSpeed_s{};
    gptr<const be<f32>> mBaseWeight_s{};
    gptr<const be<f32>> mVacuumAngle_s{};
    gptr<const be<f32>> mNearDist_s{};
    sead::SafeString mStartAS_s{};
    sead::SafeString mLoopAS_s{};
    sead::SafeString mEndAS_s{};
    gptr<const sead::Vector3f> mVacuumPosOffset_s{};
    BOTW_PAD(0x5c, 0x58);
    gptr<char> mVacuumBoneBuf{};
    BOTW_PAD(0xb8, 0x04);
    be<s32> mVacuumBoneBufSize{};
    char mVacuumBoneData[64]{};
    be<s32> mField100{};
    be<s32> mState{};
    sead::Vector3f mTimer108{};
    u8 mFlag114{};
    u8 mFlag115{};
    BOTW_PAD(0x116, 0x02);
    be<s32> mTimer118{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MultiVacuumBase, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mAddTimeVacuuming_s, 0x14);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mAddTimeNearVacuuming_s, 0x18);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mVacuumNum_s, 0x1c);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mChangeableTiming_s, 0x20);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mEndDist_s, 0x24);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mMaxDist_s, 0x28);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mTargetAccRate_s, 0x2c);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mTargetSpeed_s, 0x30);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mBaseWeight_s, 0x34);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mVacuumAngle_s, 0x38);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mNearDist_s, 0x3c);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mStartAS_s, 0x40);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mLoopAS_s, 0x48);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mEndAS_s, 0x50);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mVacuumPosOffset_s, 0x58);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mVacuumBoneBuf, 0xb4);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mVacuumBoneBufSize, 0xbc);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mField100, 0x100);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mState, 0x104);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mTimer108, 0x108);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mFlag114, 0x114);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mFlag115, 0x115);
        BOTW_CHECK_OFFSET(MultiVacuumBase, mTimer118, 0x118);
    }
};
BOTW_CHECK_SIZE(MultiVacuumBase, 0x11c);

} // namespace uking::action
