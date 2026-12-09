// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PreyDefWanderAI : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<s32>> mTimesStuckLimit_s{};
    gptr<const be<f32>> mFramesStuckLimit_s{};
    gptr<be<f32>> mFramesStuckOnTerrain_a{};
    gptr<be<bool>> mIsStuckOnTerrain_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PreyDefWanderAI, mTimesStuckLimit_s, 0x50);
        BOTW_CHECK_OFFSET(PreyDefWanderAI, mFramesStuckLimit_s, 0x54);
        BOTW_CHECK_OFFSET(PreyDefWanderAI, mFramesStuckOnTerrain_a, 0x58);
        BOTW_CHECK_OFFSET(PreyDefWanderAI, mIsStuckOnTerrain_a, 0x5c);
    }
};
BOTW_CHECK_SIZE(PreyDefWanderAI, 0x60);

} // namespace uking::ai
