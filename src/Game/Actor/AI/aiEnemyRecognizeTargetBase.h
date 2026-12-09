// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyRecognizeTargetBase : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mCryInterval_s{};
    gptr<const be<s32>> mRandomCryInterval_s{};
    gptr<const be<s32>> mRandomCryIntervalMax_s{};
    gptr<const be<f32>> mSpreadDist_s{};
    gptr<const be<f32>> mNoCryDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRecognizeTargetBase, mLostTimer_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyRecognizeTargetBase, mWeaponIdx_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRecognizeTargetBase, mCryInterval_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyRecognizeTargetBase, mRandomCryInterval_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyRecognizeTargetBase, mRandomCryIntervalMax_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyRecognizeTargetBase, mSpreadDist_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyRecognizeTargetBase, mNoCryDist_s, 0x38);
    }
};
BOTW_CHECK_SIZE(EnemyRecognizeTargetBase, 0x3c);

} // namespace uking::ai
