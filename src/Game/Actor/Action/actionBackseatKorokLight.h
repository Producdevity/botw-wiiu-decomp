// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackseatKorokLight : public ksys::act::ai::Action {
  public:
    static BackseatKorokLight* construct(BackseatKorokLight* self, const InitArg* arg);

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
    be<u8> mIsGround{};
    be<u8> mIsVisible{};
    be<u8> mFlag52{};
    u8 mPad53{};
    sead::Vector3f mPos{};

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
        BOTW_CHECK_OFFSET(BackseatKorokLight, mIsGround, 0x50);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mIsVisible, 0x51);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mFlag52, 0x52);
        BOTW_CHECK_OFFSET(BackseatKorokLight, mPos, 0x54);
    }
};
BOTW_CHECK_SIZE(BackseatKorokLight, 0x60);

} // namespace uking::action
