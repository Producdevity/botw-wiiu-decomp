// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPlayUiStaffRoll : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mClipIndex_d{};
    gptr<be<s32>> mStartIdx_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventPlayUiStaffRoll, mClipIndex_d, 0x10);
        BOTW_CHECK_OFFSET(EventPlayUiStaffRoll, mStartIdx_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventPlayUiStaffRoll, 0x18);

} // namespace uking::action
