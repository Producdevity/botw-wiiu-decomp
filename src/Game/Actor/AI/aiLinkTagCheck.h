// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LinkTagCheck : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mSignalType_s{};
    gptr<const be<s32>> mSetEnableJobTimerTiming_s{};
    gptr<const be<bool>> mIsNotConnectOn_s{};
    gptr<const be<bool>> mIsCheckChildEnd_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LinkTagCheck, mSignalType_s, 0x20);
        BOTW_CHECK_OFFSET(LinkTagCheck, mSetEnableJobTimerTiming_s, 0x24);
        BOTW_CHECK_OFFSET(LinkTagCheck, mIsNotConnectOn_s, 0x28);
        BOTW_CHECK_OFFSET(LinkTagCheck, mIsCheckChildEnd_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(LinkTagCheck, 0x30);

} // namespace uking::ai
