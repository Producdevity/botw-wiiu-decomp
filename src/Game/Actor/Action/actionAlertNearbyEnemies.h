// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AlertNearbyEnemies : public ksys::act::ai::Action {
  public:
    static AlertNearbyEnemies* construct(AlertNearbyEnemies* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<f32>> mAlertRange_s{};
    gptr<const be<f32>> mAlertTime_s{};
    gptr<const be<f32>> mNoiseLevel_s{};
    gptr<const be<bool>> mUseNoise_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AlertNearbyEnemies, mAlertRange_s, 0x34);
        BOTW_CHECK_OFFSET(AlertNearbyEnemies, mAlertTime_s, 0x38);
        BOTW_CHECK_OFFSET(AlertNearbyEnemies, mNoiseLevel_s, 0x3c);
        BOTW_CHECK_OFFSET(AlertNearbyEnemies, mUseNoise_s, 0x40);
    }
};
BOTW_CHECK_SIZE(AlertNearbyEnemies, 0x44);

} // namespace uking::action
