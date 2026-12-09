// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonBeamOnFloor : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x170]{};
    gptr<const be<f32>> mTurnStartAng_s{};
    gptr<const be<f32>> mKeepMinDist_s{};
    gptr<const be<f32>> mTurnRate_s{};
    sead::SafeString mWalkAS_s{};
    sead::SafeString mTurnAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeamOnFloor, mTurnStartAng_s, 0x190);
        BOTW_CHECK_OFFSET(GanonBeamOnFloor, mKeepMinDist_s, 0x194);
        BOTW_CHECK_OFFSET(GanonBeamOnFloor, mTurnRate_s, 0x198);
        BOTW_CHECK_OFFSET(GanonBeamOnFloor, mWalkAS_s, 0x19c);
        BOTW_CHECK_OFFSET(GanonBeamOnFloor, mTurnAS_s, 0x1a4);
    }
};
BOTW_CHECK_SIZE(GanonBeamOnFloor, 0x1ac);

} // namespace uking::ai
