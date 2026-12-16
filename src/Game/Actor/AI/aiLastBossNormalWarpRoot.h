// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LastBossNormalWarpRoot : public ksys::act::ai::Ai {
  public:
    void leave_();
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<bool>> mIsKeepDisableDraw_s{};
    sead::SafeString mSleepPartsActorName_s{};
    gptr<be<bool>> mIsReturnHome_d{};
    gptr<be<bool>> mIsForceWarp_d{};
    gptr<be<bool>> mIsPartsActorTgOn_d{};
    gptr<be<bool>> mIsPartsWarpEffectSync_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossNormalWarpRoot, mIsKeepDisableDraw_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossNormalWarpRoot, mSleepPartsActorName_s, 0x24);
        BOTW_CHECK_OFFSET(LastBossNormalWarpRoot, mIsReturnHome_d, 0x2c);
        BOTW_CHECK_OFFSET(LastBossNormalWarpRoot, mIsForceWarp_d, 0x30);
        BOTW_CHECK_OFFSET(LastBossNormalWarpRoot, mIsPartsActorTgOn_d, 0x34);
        BOTW_CHECK_OFFSET(LastBossNormalWarpRoot, mIsPartsWarpEffectSync_d, 0x38);
        BOTW_CHECK_OFFSET(LastBossNormalWarpRoot, mTargetPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(LastBossNormalWarpRoot, 0x40);

} // namespace uking::ai
