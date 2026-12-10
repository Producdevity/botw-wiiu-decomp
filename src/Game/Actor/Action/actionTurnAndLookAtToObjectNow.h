// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TurnAndLookAtToObjectNow : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x70);
    gptr<be<bool>> mIsConfront_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TurnAndLookAtToObjectNow, mIsConfront_d, 0x80);
    }
};
BOTW_CHECK_SIZE(TurnAndLookAtToObjectNow, 0x84);

} // namespace uking::action
