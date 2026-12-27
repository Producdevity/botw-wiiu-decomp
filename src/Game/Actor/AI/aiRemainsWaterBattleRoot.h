// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsWaterBattleRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();
    void calc_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    gptr<const be<f32>> mCallClearDemoTimer_s{};
    gptr<const be<f32>> mAfterDamageTimer_s{};
    gptr<const be<f32>> mAfterPaooonTimer_s{};
    gptr<const be<f32>> mAfterHellTimer_s{};
    gptr<const be<f32>> mFirstBulletTimer_s{};
    gptr<void> mRemainsWaterBattleInfo_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterBattleRoot, mCallClearDemoTimer_s, 0x20);
        BOTW_CHECK_OFFSET(RemainsWaterBattleRoot, mAfterDamageTimer_s, 0x24);
        BOTW_CHECK_OFFSET(RemainsWaterBattleRoot, mAfterPaooonTimer_s, 0x28);
        BOTW_CHECK_OFFSET(RemainsWaterBattleRoot, mAfterHellTimer_s, 0x2c);
        BOTW_CHECK_OFFSET(RemainsWaterBattleRoot, mFirstBulletTimer_s, 0x30);
        BOTW_CHECK_OFFSET(RemainsWaterBattleRoot, mRemainsWaterBattleInfo_a, 0x34);
    }
};
BOTW_CHECK_SIZE(RemainsWaterBattleRoot, 0x38);

} // namespace uking::ai
