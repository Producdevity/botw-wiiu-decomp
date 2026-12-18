// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossDie : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mWarpWaitTime_s{};
    gptr<const be<bool>> mIsUseYAxisSignal_s{};
    gptr<void> mEffectHandle{};
    be<u32> mEffectGen{};
    be<f32> mTimer1{};
    be<f32> mTimer2{};
    be<f32> mTimer3{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossDie, mWarpWaitTime_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossDie, mIsUseYAxisSignal_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossDie, mEffectHandle, 0x18);
        BOTW_CHECK_OFFSET(SiteBossDie, mEffectGen, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossDie, mTimer1, 0x20);
        BOTW_CHECK_OFFSET(SiteBossDie, mTimer2, 0x24);
        BOTW_CHECK_OFFSET(SiteBossDie, mTimer3, 0x28);
    }
};
BOTW_CHECK_SIZE(SiteBossDie, 0x2c);

} // namespace uking::action
