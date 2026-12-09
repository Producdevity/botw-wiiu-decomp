// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalBattleMoveLeave : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mCheckForwardDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalBattleMoveLeave, mCheckForwardDist_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalBattleMoveLeave, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(AnimalBattleMoveLeave, 0x28);

} // namespace uking::ai
