// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TimeSpecControllerRumble : public ksys::act::ai::Action {
  public:
    static TimeSpecControllerRumble* construct(TimeSpecControllerRumble* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mPattern_s{};
    gptr<be<s32>> mSeconds_d{};
    gptr<be<bool>> mIsWait_d{};
    BOTW_PAD(0x1c, 4);
    be<u32> mStartTimeHi{};
    be<u32> mStartTimeLo{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TimeSpecControllerRumble, mPattern_s, 0x10);
        BOTW_CHECK_OFFSET(TimeSpecControllerRumble, mSeconds_d, 0x14);
        BOTW_CHECK_OFFSET(TimeSpecControllerRumble, mIsWait_d, 0x18);
        BOTW_CHECK_OFFSET(TimeSpecControllerRumble, mStartTimeHi, 0x20);
        BOTW_CHECK_OFFSET(TimeSpecControllerRumble, mStartTimeLo, 0x24);
    }
};
BOTW_CHECK_SIZE(TimeSpecControllerRumble, 0x28);

} // namespace uking::action
