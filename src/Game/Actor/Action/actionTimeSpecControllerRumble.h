// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TimeSpecControllerRumble : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mPattern_s{};
    gptr<be<s32>> mSeconds_d{};
    gptr<be<bool>> mIsWait_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TimeSpecControllerRumble, mPattern_s, 0x10);
        BOTW_CHECK_OFFSET(TimeSpecControllerRumble, mSeconds_d, 0x14);
        BOTW_CHECK_OFFSET(TimeSpecControllerRumble, mIsWait_d, 0x18);
    }
};
BOTW_CHECK_SIZE(TimeSpecControllerRumble, 0x1c);

} // namespace uking::action
