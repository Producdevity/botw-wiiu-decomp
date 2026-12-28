// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FishGoToAndNibble : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mNumTimeNibbleMin_s{};
    gptr<const be<s32>> mNumTimeNibbleRand_s{};
    gptr<const be<f32>> mDistStartNibble_s{};
    gptr<const be<f32>> mDistBackward_s{};
    gptr<const be<f32>> mDepthGiveUp_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    BOTW_PAD(0x3c, 0x18);
    sead::Vector3f mTargetBoxMin{};
    sead::Vector3f mTargetBoxMax{};
    BOTW_PAD(0x6c, 0x4);
    be<f32> mSelfBoxMinY{};
    be<f32> mSelfBoxMinZ{};
    BOTW_PAD(0x78, 0x4);
    be<f32> mSelfBoxMaxY{};
    be<f32> mSelfBoxMaxZ{};
    be<f32> mNibbleRadius{};
    BOTW_PAD(0x88, 0x4);
    u8 mNibbleCount{};
    u8 mPad8D[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mNumTimeNibbleMin_s, 0x20);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mNumTimeNibbleRand_s, 0x24);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mDistStartNibble_s, 0x28);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mDistBackward_s, 0x2c);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mDepthGiveUp_s, 0x30);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mTargetActor_d, 0x38);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mTargetBoxMin, 0x54);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mTargetBoxMax, 0x60);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mSelfBoxMinY, 0x70);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mSelfBoxMinZ, 0x74);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mSelfBoxMaxY, 0x7c);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mSelfBoxMaxZ, 0x80);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mNibbleRadius, 0x84);
        BOTW_CHECK_OFFSET(FishGoToAndNibble, mNibbleCount, 0x8c);
    }
};
BOTW_CHECK_SIZE(FishGoToAndNibble, 0x90);

} // namespace uking::ai
