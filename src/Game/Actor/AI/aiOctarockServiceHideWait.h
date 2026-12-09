// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OctarockServiceHideWait : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mSafeAreaDist_s{};
    gptr<const be<f32>> mSafeAreaDistRange_s{};
    gptr<const be<f32>> mMinWaitTime_s{};
    gptr<const be<f32>> mMinWaitTimeRand_s{};
    gptr<const be<f32>> mNoticeTerrorLevel_s{};
    gptr<const be<f32>> mNoticeWorryRange_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockServiceHideWait, mSafeAreaDist_s, 0x20);
        BOTW_CHECK_OFFSET(OctarockServiceHideWait, mSafeAreaDistRange_s, 0x24);
        BOTW_CHECK_OFFSET(OctarockServiceHideWait, mMinWaitTime_s, 0x28);
        BOTW_CHECK_OFFSET(OctarockServiceHideWait, mMinWaitTimeRand_s, 0x2c);
        BOTW_CHECK_OFFSET(OctarockServiceHideWait, mNoticeTerrorLevel_s, 0x30);
        BOTW_CHECK_OFFSET(OctarockServiceHideWait, mNoticeWorryRange_s, 0x34);
    }
};
BOTW_CHECK_SIZE(OctarockServiceHideWait, 0x38);

} // namespace uking::ai
