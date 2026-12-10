// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossDie : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mWarpWaitTime_s{};
    gptr<const be<bool>> mIsUseYAxisSignal_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossDie, mWarpWaitTime_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossDie, mIsUseYAxisSignal_s, 0x14);
    }
};
BOTW_CHECK_SIZE(SiteBossDie, 0x18);

} // namespace uking::action
