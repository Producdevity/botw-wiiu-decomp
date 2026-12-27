// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkGanonBeastAppearHolyWall : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mShowDist_s{};
    gptr<const be<f32>> mAppearDist_s{};
    gptr<const be<f32>> mEffectYOffset_s{};
    gptr<const be<f32>> mUiDist_s{};
    sead::SafeString mKeyName_s{};
    gptr<const sead::Vector3f> mBasePos_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGanonBeastAppearHolyWall, mShowDist_s, 0x10);
        BOTW_CHECK_OFFSET(ForkGanonBeastAppearHolyWall, mAppearDist_s, 0x14);
        BOTW_CHECK_OFFSET(ForkGanonBeastAppearHolyWall, mEffectYOffset_s, 0x18);
        BOTW_CHECK_OFFSET(ForkGanonBeastAppearHolyWall, mUiDist_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkGanonBeastAppearHolyWall, mKeyName_s, 0x20);
        BOTW_CHECK_OFFSET(ForkGanonBeastAppearHolyWall, mBasePos_s, 0x28);
    }
};
BOTW_CHECK_SIZE(ForkGanonBeastAppearHolyWall, 0x2c);

} // namespace uking::action
