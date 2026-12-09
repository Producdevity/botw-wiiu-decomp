// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RandomSelectThreeAction : public ksys::act::ai::Action {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x28]{};
    gptr<const be<f32>> mRateActionA_s{};
    gptr<const be<f32>> mRateActionB_s{};
    gptr<const be<f32>> mRateActionC_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RandomSelectThreeAction, mRateActionA_s, 0x38);
        BOTW_CHECK_OFFSET(RandomSelectThreeAction, mRateActionB_s, 0x3c);
        BOTW_CHECK_OFFSET(RandomSelectThreeAction, mRateActionC_s, 0x40);
    }
};
BOTW_CHECK_SIZE(RandomSelectThreeAction, 0x44);

} // namespace uking::ai
