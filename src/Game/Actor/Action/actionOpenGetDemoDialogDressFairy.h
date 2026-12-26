// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenGetDemoDialogDressFairy : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mIsDialogOpen{};
    u8 mPad11[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenGetDemoDialogDressFairy, mIsDialogOpen, 0x10);
    }
};
BOTW_CHECK_SIZE(OpenGetDemoDialogDressFairy, 0x14);

} // namespace uking::action
