// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DomesticNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x240]{};
    gptr<const be<s32>> mWaitFramesAfterRunMax_s{};
    gptr<const be<s32>> mNumFailPathHomeFadeout_s{};
    gptr<const be<f32>> mDistUntilReturnToHomePos_s{};
    gptr<const be<f32>> mWaitFramesAfterRunMin_s{};
    gptr<const be<f32>> mStaggerVelocityThreshold_s{};
    gptr<const be<f32>> mDistHomePosFadeout_s{};
    gptr<sead::SafeString> mDomesticAnimalRailName_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DomesticNormal, mWaitFramesAfterRunMax_s, 0x260);
        BOTW_CHECK_OFFSET(DomesticNormal, mNumFailPathHomeFadeout_s, 0x264);
        BOTW_CHECK_OFFSET(DomesticNormal, mDistUntilReturnToHomePos_s, 0x268);
        BOTW_CHECK_OFFSET(DomesticNormal, mWaitFramesAfterRunMin_s, 0x26c);
        BOTW_CHECK_OFFSET(DomesticNormal, mStaggerVelocityThreshold_s, 0x270);
        BOTW_CHECK_OFFSET(DomesticNormal, mDistHomePosFadeout_s, 0x274);
        BOTW_CHECK_OFFSET(DomesticNormal, mDomesticAnimalRailName_a, 0x278);
    }
};
BOTW_CHECK_SIZE(DomesticNormal, 0x27c);

} // namespace uking::ai
