// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class KeepPosInWater : public ksys::act::ai::Action {
  public:
    void calc_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<f32>> mForceTurnLimitSpeedStream_s{};
    gptr<const be<f32>> mChaceFrontRate_s{};
    gptr<const be<f32>> mChaceAngSpeedMax_s{};
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KeepPosInWater, mForceTurnLimitSpeedStream_s, 0x2c);
        BOTW_CHECK_OFFSET(KeepPosInWater, mChaceFrontRate_s, 0x30);
        BOTW_CHECK_OFFSET(KeepPosInWater, mChaceAngSpeedMax_s, 0x34);
        BOTW_CHECK_OFFSET(KeepPosInWater, mASKeyName_s, 0x38);
    }
};
BOTW_CHECK_SIZE(KeepPosInWater, 0x40);

} // namespace uking::action
