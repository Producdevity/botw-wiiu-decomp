// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventTrigNullASPlay : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mASSlot_d{};
    gptr<be<s32>> mSequenceBank_d{};
    gptr<be<bool>> mIsIgnoreSame_d{};
    sead::SafeString mASName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventTrigNullASPlay, mASSlot_d, 0x10);
        BOTW_CHECK_OFFSET(EventTrigNullASPlay, mSequenceBank_d, 0x14);
        BOTW_CHECK_OFFSET(EventTrigNullASPlay, mIsIgnoreSame_d, 0x18);
        BOTW_CHECK_OFFSET(EventTrigNullASPlay, mASName_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(EventTrigNullASPlay, 0x24);

} // namespace uking::action
