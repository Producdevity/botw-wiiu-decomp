// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class XLinkEventCreateAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsTargetDemoSLinkUser_d{};
    sead::SafeString mELinkKey_d{};
    sead::SafeString mSLinkKey_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(XLinkEventCreateAction, mIsTargetDemoSLinkUser_d, 0x10);
        BOTW_CHECK_OFFSET(XLinkEventCreateAction, mELinkKey_d, 0x14);
        BOTW_CHECK_OFFSET(XLinkEventCreateAction, mSLinkKey_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(XLinkEventCreateAction, 0x24);

} // namespace uking::action
