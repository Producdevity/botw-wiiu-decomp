// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRiddenByEnemyAI : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    gptr<const be<f32>> mAngryASPeriods_s{};
    gptr<const be<f32>> mFramesRetryNormalActionAtFailed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRiddenByEnemyAI, mAngryASPeriods_s, 0x20);
        BOTW_CHECK_OFFSET(HorseRiddenByEnemyAI, mFramesRetryNormalActionAtFailed_s, 0x24);
    }
};
BOTW_CHECK_SIZE(HorseRiddenByEnemyAI, 0x28);

} // namespace uking::ai
