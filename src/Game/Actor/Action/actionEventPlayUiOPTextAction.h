// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPlayUiOPTextAction : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mClipIndex_d{};
    gptr<be<s32>> mTextType_d{};
    gptr<void> mUiObj{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventPlayUiOPTextAction, mClipIndex_d, 0x10);
        BOTW_CHECK_OFFSET(EventPlayUiOPTextAction, mTextType_d, 0x14);
        BOTW_CHECK_OFFSET(EventPlayUiOPTextAction, mUiObj, 0x18);
    }
};
BOTW_CHECK_SIZE(EventPlayUiOPTextAction, 0x1c);

} // namespace uking::action
