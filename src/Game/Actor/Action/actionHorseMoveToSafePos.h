// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseMoveToSafePos : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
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
    gptr<void> mField54{};
    be<u8> mFlag58{};
    BOTW_PAD(0x59, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mSearchRadius_s, 0x40);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mAreaThreshold_s, 0x44);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mResolvePenetrationRadiusScale_s, 0x48);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mResolvePenetrationSearchRadius_s, 0x4c);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mSetEndIfCurrentFaceIsSafe_s, 0x50);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mField54, 0x54);
        BOTW_CHECK_OFFSET(HorseMoveToSafePos, mFlag58, 0x58);
    }
};
BOTW_CHECK_SIZE(HorseMoveToSafePos, 0x5c);

} // namespace uking::action
