// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianSearch : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mWaitFrame_s{};
    gptr<const be<bool>> mLost_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianSearch, mWaitFrame_s, 0x18);
        BOTW_CHECK_OFFSET(GuardianSearch, mLost_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(GuardianSearch, 0x20);

} // namespace uking::action
