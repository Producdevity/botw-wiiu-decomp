// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackseatKorokLight : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mAppearDist_s{};
    gptr<const be<f32>> mDisappearDist_s{};
    sead::SafeString mGroundWaitASName_s{};
    sead::SafeString mGroundAppearASName_s{};
    sead::SafeString mGroundDisappearASName_s{};
    sead::SafeString mFlyWaitASName_s{};
    sead::SafeString mFlyAppearASName_s{};
    sead::SafeString mFlyDisappearASName_s{};
    sead::SafeString mPlacementType_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackseatKorokLight, mAppearDist_s, 0x10);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mDisappearDist_s, 0x14);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mGroundWaitASName_s, 0x18);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mGroundAppearASName_s, 0x20);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mGroundDisappearASName_s, 0x28);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mFlyWaitASName_s, 0x30);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mFlyAppearASName_s, 0x38);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mFlyDisappearASName_s, 0x40);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mPlacementType_m, 0x48);
    }
};
BOTW_CHECK_SIZE(BackseatKorokLight, 0x50);

} // namespace uking::action
