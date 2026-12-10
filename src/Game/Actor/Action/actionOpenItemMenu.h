// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenItemMenu : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<be<s32>> mMenuType_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OpenItemMenu, mMenuType_d, 0x10); }
};
BOTW_CHECK_SIZE(OpenItemMenu, 0x14);

} // namespace uking::action
