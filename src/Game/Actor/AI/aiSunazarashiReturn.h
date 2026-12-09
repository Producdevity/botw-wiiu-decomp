// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SunazarashiReturn : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsForceReturnHome_s{};
    gptr<sead::Vector3f> mSunazarashiReturnPos_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SunazarashiReturn, mIsForceReturnHome_s, 0x20);
        BOTW_CHECK_OFFSET(SunazarashiReturn, mSunazarashiReturnPos_a, 0x24);
    }
};
BOTW_CHECK_SIZE(SunazarashiReturn, 0x28);

} // namespace uking::ai
