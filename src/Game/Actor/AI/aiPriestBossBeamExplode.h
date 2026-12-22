// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossBeamExplode : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mMaxDistance_s{};
    gptr<const be<s32>> mMaxDistanceChangeableBorder_s{};
    gptr<const be<s32>> mMaxDistanceChangeableRevise_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossBeamExplode, mMaxDistance_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossBeamExplode, mMaxDistanceChangeableBorder_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossBeamExplode, mMaxDistanceChangeableRevise_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(PriestBossBeamExplode, 0x40);

} // namespace uking::ai
