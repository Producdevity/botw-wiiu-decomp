// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DungeonRotateTagWaterChemical : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mSlowDownRotRadAccel_s{};
    gptr<const be<f32>> mSlowDownTimer_s{};
    gptr<const be<f32>> mRotRadAccel_s{};
    gptr<const be<f32>> mReverseDotTh_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateTagWaterChemical, mSlowDownRotRadAccel_s, 0x20);
        BOTW_CHECK_OFFSET(DungeonRotateTagWaterChemical, mSlowDownTimer_s, 0x24);
        BOTW_CHECK_OFFSET(DungeonRotateTagWaterChemical, mRotRadAccel_s, 0x28);
        BOTW_CHECK_OFFSET(DungeonRotateTagWaterChemical, mReverseDotTh_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(DungeonRotateTagWaterChemical, 0x30);

} // namespace uking::ai
