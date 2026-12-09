// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TreasureSpot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x68]{};
    sead::SafeString mGetAttKeyForGuardian_s{};
    gptr<const be<s32>> mTresasureSpotType_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TreasureSpot, mGetAttKeyForGuardian_s, 0x88);
        BOTW_CHECK_OFFSET(TreasureSpot, mTresasureSpotType_m, 0x90);
    }
};
BOTW_CHECK_SIZE(TreasureSpot, 0x94);

} // namespace uking::ai
