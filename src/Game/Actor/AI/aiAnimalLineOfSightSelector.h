// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalLineOfSightSelector : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mStartGear_s{};
    gptr<const be<s32>> mMinGear_s{};
    gptr<const be<s32>> mMaxGear_s{};
    gptr<const be<f32>> mGearUpRestrictionFrames_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalLineOfSightSelector, mStartGear_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalLineOfSightSelector, mMinGear_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalLineOfSightSelector, mMaxGear_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalLineOfSightSelector, mGearUpRestrictionFrames_s, 0x2c);
        BOTW_CHECK_OFFSET(AnimalLineOfSightSelector, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(AnimalLineOfSightSelector, 0x34);

} // namespace uking::ai
