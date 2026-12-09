// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AppearFromTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mDist_s{};
    gptr<const be<f32>> mTeraDist_s{};
    gptr<const be<s32>> mNearCreateAppearID_m{};
    gptr<be<bool>> mIsStopFallCheck_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AppearFromTarget, mDist_s, 0x20);
        BOTW_CHECK_OFFSET(AppearFromTarget, mTeraDist_s, 0x24);
        BOTW_CHECK_OFFSET(AppearFromTarget, mNearCreateAppearID_m, 0x28);
        BOTW_CHECK_OFFSET(AppearFromTarget, mIsStopFallCheck_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(AppearFromTarget, 0x30);

} // namespace uking::ai
