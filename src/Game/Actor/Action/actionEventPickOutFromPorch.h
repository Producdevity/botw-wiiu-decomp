// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPickOutFromPorch : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mPickOutItemType_s{};
    gptr<be<bool>> mIsUseCarryBox_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventPickOutFromPorch, mPickOutItemType_s, 0x10);
        BOTW_CHECK_OFFSET(EventPickOutFromPorch, mIsUseCarryBox_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventPickOutFromPorch, 0x18);

} // namespace uking::action
