// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoTriggerToggleVisible : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsVisible_d{};
    gptr<be<bool>> mIsXLinkHandling_d{};
    gptr<be<bool>> mIsClothHandling_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoTriggerToggleVisible, mIsVisible_d, 0x10);
        BOTW_CHECK_OFFSET(DemoTriggerToggleVisible, mIsXLinkHandling_d, 0x14);
        BOTW_CHECK_OFFSET(DemoTriggerToggleVisible, mIsClothHandling_d, 0x18);
    }
};
BOTW_CHECK_SIZE(DemoTriggerToggleVisible, 0x1c);

} // namespace uking::action
