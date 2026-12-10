// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NeckSpin : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mSpinSpeed_s{};
    gptr<const be<f32>> mNeckUDAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NeckSpin, mSpinSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(NeckSpin, mNeckUDAngle_s, 0x28);
    }
};
BOTW_CHECK_SIZE(NeckSpin, 0x2c);

} // namespace uking::action
