// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AdvanceTime : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mDestTime_d{};
    gptr<be<s32>> mDirectTime_d{};
    gptr<be<s32>> mPassTime_d{};
    gptr<be<bool>> mActReset_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AdvanceTime, mDestTime_d, 0x10);
        BOTW_CHECK_OFFSET(AdvanceTime, mDirectTime_d, 0x14);
        BOTW_CHECK_OFFSET(AdvanceTime, mPassTime_d, 0x18);
        BOTW_CHECK_OFFSET(AdvanceTime, mActReset_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(AdvanceTime, 0x20);

} // namespace uking::action
