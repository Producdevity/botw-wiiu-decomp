// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LookAtObjectSeachAwareness : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x70]{};
    gptr<be<bool>> mIsRetrySearchBaseProc_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LookAtObjectSeachAwareness, mIsRetrySearchBaseProc_d, 0x80);
    }
};
BOTW_CHECK_SIZE(LookAtObjectSeachAwareness, 0x84);

} // namespace uking::action
