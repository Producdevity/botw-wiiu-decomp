// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossBowMoveForArrowRain : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mFirstMoveSpeed_s{};
    gptr<const be<f32>> mFirstAccelFrame_s{};
    gptr<const be<f32>> mSecondMoveSpeed_s{};
    gptr<const be<f32>> mSecondAccelFrame_s{};
    sead::SafeString mASName_s{};
    gptr<const sead::Vector3f> mMoveTarget_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossBowMoveForArrowRain, mFirstMoveSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossBowMoveForArrowRain, mFirstAccelFrame_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossBowMoveForArrowRain, mSecondMoveSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossBowMoveForArrowRain, mSecondAccelFrame_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossBowMoveForArrowRain, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossBowMoveForArrowRain, mMoveTarget_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SiteBossBowMoveForArrowRain, 0x2c);

} // namespace uking::action
