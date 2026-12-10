// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossStun : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mStunTime_s{};
    gptr<const be<f32>> mAddStunTime_s{};
    gptr<const be<f32>> mShockWaveDownTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossStun, mStunTime_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossStun, mAddStunTime_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossStun, mShockWaveDownTime_s, 0x18);
    }
};
BOTW_CHECK_SIZE(LastBossStun, 0x1c);

} // namespace uking::action
