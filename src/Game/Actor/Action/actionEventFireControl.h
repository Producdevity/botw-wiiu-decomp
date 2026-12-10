// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventFireControl : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<be<bool>> mReleaseFire_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EventFireControl, mReleaseFire_d, 0x10); }
};
BOTW_CHECK_SIZE(EventFireControl, 0x14);

} // namespace uking::action
