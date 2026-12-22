// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChangeScheduleAnchor : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mScheduleName_d{};
    sead::SafeString mAnchorUniqueName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeScheduleAnchor, mScheduleName_d, 0x10);
        BOTW_CHECK_OFFSET(ChangeScheduleAnchor, mAnchorUniqueName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(ChangeScheduleAnchor, 0x20);

} // namespace uking::action
