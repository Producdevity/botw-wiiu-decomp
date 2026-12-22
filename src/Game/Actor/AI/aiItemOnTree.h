// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ItemOnTree : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<s32>> mFallPowerMin_s{};
    gptr<const be<s32>> mFallPowerMax_s{};
    gptr<const be<s32>> mFallOddsMin_s{};
    gptr<const be<s32>> mFallOddsMax_s{};
    gptr<const be<f32>> mFallIntervalRange_s{};
    gptr<const be<f32>> mFallCheckSpeedTh_s{};
    sead::SafeString mAttOnTree_s{};
    sead::SafeString mAttOnGround_s{};
    BOTW_PAD(0x54, 0x8);
    be<f32> mFallTimer{};
    be<f32> mFallInterval{};
    u8 mPad64{};
    u8 mIsFallen{};
    u8 mPad66[0x2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ItemOnTree, mFallPowerMin_s, 0x2c);
        BOTW_CHECK_OFFSET(ItemOnTree, mFallPowerMax_s, 0x30);
        BOTW_CHECK_OFFSET(ItemOnTree, mFallOddsMin_s, 0x34);
        BOTW_CHECK_OFFSET(ItemOnTree, mFallOddsMax_s, 0x38);
        BOTW_CHECK_OFFSET(ItemOnTree, mFallIntervalRange_s, 0x3c);
        BOTW_CHECK_OFFSET(ItemOnTree, mFallCheckSpeedTh_s, 0x40);
        BOTW_CHECK_OFFSET(ItemOnTree, mAttOnTree_s, 0x44);
        BOTW_CHECK_OFFSET(ItemOnTree, mAttOnGround_s, 0x4c);
        BOTW_CHECK_OFFSET(ItemOnTree, mFallTimer, 0x5c);
        BOTW_CHECK_OFFSET(ItemOnTree, mFallInterval, 0x60);
        BOTW_CHECK_OFFSET(ItemOnTree, mIsFallen, 0x65);
    }
};
BOTW_CHECK_SIZE(ItemOnTree, 0x68);

} // namespace uking::ai
