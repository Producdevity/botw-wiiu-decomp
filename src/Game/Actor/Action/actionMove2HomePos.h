// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Move2HomePos : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const sead::Vector3f> mVibDirection_s{};
    gptr<const be<s32>> mVibPattern_s{};
    gptr<const be<f32>> mVibPower_s{};
    gptr<const be<f32>> mVibRange_s{};
    gptr<const be<bool>> mIsVibration_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Move2HomePos, mVibDirection_s, 0x34);
        BOTW_CHECK_OFFSET(Move2HomePos, mVibPattern_s, 0x38);
        BOTW_CHECK_OFFSET(Move2HomePos, mVibPower_s, 0x3c);
        BOTW_CHECK_OFFSET(Move2HomePos, mVibRange_s, 0x40);
        BOTW_CHECK_OFFSET(Move2HomePos, mIsVibration_s, 0x44);
    }
};
BOTW_CHECK_SIZE(Move2HomePos, 0x48);

} // namespace uking::action
