// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SimpleOpenMessageDialogAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mMstxt_d{};
    sead::SafeString mLabel_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleOpenMessageDialogAction, mMstxt_d, 0x10);
        BOTW_CHECK_OFFSET(SimpleOpenMessageDialogAction, mLabel_d, 0x18);
    }
};
BOTW_CHECK_SIZE(SimpleOpenMessageDialogAction, 0x20);

} // namespace uking::action
