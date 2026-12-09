// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SwarmBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mFailedRiseHeight_s{};
    gptr<const be<f32>> mRiseFailedMoveDist_s{};
    gptr<const be<f32>> mAttackIntervalIntensity_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmBattle, mFailedRiseHeight_s, 0x20);
        BOTW_CHECK_OFFSET(SwarmBattle, mRiseFailedMoveDist_s, 0x24);
        BOTW_CHECK_OFFSET(SwarmBattle, mAttackIntervalIntensity_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SwarmBattle, 0x2c);

} // namespace uking::ai
