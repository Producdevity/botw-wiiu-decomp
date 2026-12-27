// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseEatCarriedItem : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mThresholdForEat_s{};
    gptr<const sead::Vector3f> mCarriedItemPosRTYOffset_s{};
    gptr<const sead::Vector3f> mCarriedItemPosRTYWidth_s{};
    gptr<const be<f32>> mDelayFrames_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    u8 mEatFlags{};
    BOTW_PAD(0x25, 3);
    be<f32> mDelayCounter{};
    sead::SafeString mTargetName{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseEatCarriedItem, mThresholdForEat_s, 0x10);
        BOTW_CHECK_OFFSET(HorseEatCarriedItem, mCarriedItemPosRTYOffset_s, 0x14);
        BOTW_CHECK_OFFSET(HorseEatCarriedItem, mCarriedItemPosRTYWidth_s, 0x18);
        BOTW_CHECK_OFFSET(HorseEatCarriedItem, mDelayFrames_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseEatCarriedItem, mTargetActor_d, 0x20);
        BOTW_CHECK_OFFSET(HorseEatCarriedItem, mEatFlags, 0x24);
        BOTW_CHECK_OFFSET(HorseEatCarriedItem, mDelayCounter, 0x28);
        BOTW_CHECK_OFFSET(HorseEatCarriedItem, mTargetName, 0x2c);
    }
};
BOTW_CHECK_SIZE(HorseEatCarriedItem, 0x34);

} // namespace uking::action
