// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyRecognizeTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xa0]{};
    sead::SafeString mEquipItem1_m{};
    sead::SafeString mEquipItem2_m{};
    gptr<const be<s32>> mSummonNum_s{};
    gptr<const be<f32>> mSummonGrassHeight_s{};
    gptr<const be<f32>> mSummonCheckDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRecognizeTarget, mEquipItem1_m, 0xc0);
        BOTW_CHECK_OFFSET(EnemyRecognizeTarget, mEquipItem2_m, 0xc8);
        BOTW_CHECK_OFFSET(EnemyRecognizeTarget, mSummonNum_s, 0xd0);
        BOTW_CHECK_OFFSET(EnemyRecognizeTarget, mSummonGrassHeight_s, 0xd4);
        BOTW_CHECK_OFFSET(EnemyRecognizeTarget, mSummonCheckDist_s, 0xd8);
    }
};
BOTW_CHECK_SIZE(EnemyRecognizeTarget, 0xdc);

} // namespace uking::ai
