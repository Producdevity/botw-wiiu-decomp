// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AppearFromTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mDist_s{};
    gptr<const be<f32>> mTeraDist_s{};
    gptr<const be<s32>> mNearCreateAppearID_m{};
    gptr<be<bool>> mIsStopFallCheck_a{};
    be<u32> mRandDelay{};
    u8 mField34[0x14]{};
    be<f32> mMinDist{};
    u8 mFlag4c{};
    u8 mUseTeraDist{};
    u8 mFlag4e{};
    u8 mPad4f{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AppearFromTarget, mDist_s, 0x20);
        BOTW_CHECK_OFFSET(AppearFromTarget, mTeraDist_s, 0x24);
        BOTW_CHECK_OFFSET(AppearFromTarget, mNearCreateAppearID_m, 0x28);
        BOTW_CHECK_OFFSET(AppearFromTarget, mIsStopFallCheck_a, 0x2c);
        BOTW_CHECK_OFFSET(AppearFromTarget, mRandDelay, 0x30);
        BOTW_CHECK_OFFSET(AppearFromTarget, mField34, 0x34);
        BOTW_CHECK_OFFSET(AppearFromTarget, mMinDist, 0x48);
        BOTW_CHECK_OFFSET(AppearFromTarget, mFlag4c, 0x4c);
        BOTW_CHECK_OFFSET(AppearFromTarget, mUseTeraDist, 0x4d);
        BOTW_CHECK_OFFSET(AppearFromTarget, mFlag4e, 0x4e);
    }
};
BOTW_CHECK_SIZE(AppearFromTarget, 0x50);

} // namespace uking::ai
