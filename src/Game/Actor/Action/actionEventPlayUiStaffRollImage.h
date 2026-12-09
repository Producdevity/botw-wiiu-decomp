// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPlayUiStaffRollImage : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mClipIndex_d{};
    gptr<be<s32>> mStartIdx_d{};
    gptr<be<s32>> mEndIdx_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventPlayUiStaffRollImage, mClipIndex_d, 0x10);
        BOTW_CHECK_OFFSET(EventPlayUiStaffRollImage, mStartIdx_d, 0x14);
        BOTW_CHECK_OFFSET(EventPlayUiStaffRollImage, mEndIdx_d, 0x18);
    }
};
BOTW_CHECK_SIZE(EventPlayUiStaffRollImage, 0x1c);

} // namespace uking::action
