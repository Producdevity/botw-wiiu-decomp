// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BrightBowSlowFall : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mGravity_s{};
    gptr<const be<f32>> mFloatWaveCycle_s{};
    gptr<const be<f32>> mFloatWaveWidth_s{};
    gptr<const be<f32>> mFloatHeight_s{};
    gptr<const be<f32>> mFloatSpring_s{};
    gptr<const be<f32>> mFloatDamper_s{};
    gptr<const be<f32>> mFallBrakeHeight_s{};
    gptr<const be<f32>> mFallBrake_s{};
    gptr<const be<f32>> mAttractionRange_s{};
    gptr<const be<f32>> mAttractionRate_s{};
    sead::SafeString mTailEffectKeyName_s{};
    gptr<const sead::Vector3f> mInitRotate_s{};
    gptr<const sead::Vector3f> mRotateSpeed_s{};
    BOTW_PAD(0x48, 0x10);
    sead::Vector3f mFloatBasePos{};
    sead::Vector3f mStartPos{};
    be<u8> mFlag70{};
    be<u8> mFlag71{};
    BOTW_PAD(0x72, 0x02);
    be<f32> mTimer74{};
    be<f32> mTimer78{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mGravity_s, 0x10);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFloatWaveCycle_s, 0x14);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFloatWaveWidth_s, 0x18);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFloatHeight_s, 0x1c);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFloatSpring_s, 0x20);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFloatDamper_s, 0x24);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFallBrakeHeight_s, 0x28);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFallBrake_s, 0x2c);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mAttractionRange_s, 0x30);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mAttractionRate_s, 0x34);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mTailEffectKeyName_s, 0x38);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mInitRotate_s, 0x40);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mRotateSpeed_s, 0x44);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFloatBasePos, 0x58);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mStartPos, 0x64);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mFlag70, 0x70);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mTimer74, 0x74);
        BOTW_CHECK_OFFSET(BrightBowSlowFall, mTimer78, 0x78);
    }
};
BOTW_CHECK_SIZE(BrightBowSlowFall, 0x7c);

} // namespace uking::action
