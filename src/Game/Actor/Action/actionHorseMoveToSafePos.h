// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseMoveToSafePos : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<f32>> mSearchRadius_s{};
    gptr<const be<f32>> mAreaThreshold_s{};
    gptr<const be<f32>> mResolvePenetrationRadiusScale_s{};
    gptr<const be<f32>> mResolvePenetrationSearchRadius_s{};
    gptr<const be<bool>> mSetEndIfCurrentFaceIsSafe_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mSearchRadius_s, 0x40);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mAreaThreshold_s, 0x44);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mResolvePenetrationRadiusScale_s, 0x48);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mResolvePenetrationSearchRadius_s, 0x4c);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mSetEndIfCurrentFaceIsSafe_s, 0x50);
    }
};
BOTW_CHECK_SIZE(HorseMoveToSafePos, 0x54);

} // namespace uking::action
