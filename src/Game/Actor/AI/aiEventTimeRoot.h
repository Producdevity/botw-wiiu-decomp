// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EventTimeRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTimeLimit_s{};
    gptr<const be<bool>> mIsCountDown_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventTimeRoot, mTimeLimit_s, 0x20);
        BOTW_CHECK_OFFSET(EventTimeRoot, mIsCountDown_s, 0x24);
    }
};
BOTW_CHECK_SIZE(EventTimeRoot, 0x28);

} // namespace uking::ai
