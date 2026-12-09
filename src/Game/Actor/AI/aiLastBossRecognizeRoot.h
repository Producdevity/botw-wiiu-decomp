// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LastBossRecognizeRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAttackNum_s{};
    gptr<const be<s32>> mAttackRandNum_s{};
    gptr<const be<f32>> mWarpStartDist_s{};
    gptr<const be<f32>> mForceWarpRetryDist_s{};
    gptr<be<bool>> mIsAttackPatternFixed_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossRecognizeRoot, mAttackNum_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossRecognizeRoot, mAttackRandNum_s, 0x24);
        BOTW_CHECK_OFFSET(LastBossRecognizeRoot, mWarpStartDist_s, 0x28);
        BOTW_CHECK_OFFSET(LastBossRecognizeRoot, mForceWarpRetryDist_s, 0x2c);
        BOTW_CHECK_OFFSET(LastBossRecognizeRoot, mIsAttackPatternFixed_d, 0x30);
    }
};
BOTW_CHECK_SIZE(LastBossRecognizeRoot, 0x34);

} // namespace uking::ai
