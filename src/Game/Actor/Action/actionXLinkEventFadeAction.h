// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class XLinkEventFadeAction : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mELinkKey_d{};
    sead::SafeString mSLinkKey_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(XLinkEventFadeAction, mELinkKey_d, 0x10);
        BOTW_CHECK_OFFSET(XLinkEventFadeAction, mSLinkKey_d, 0x18);
    }
};
BOTW_CHECK_SIZE(XLinkEventFadeAction, 0x20);

} // namespace uking::action
