// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCSaleCollectedItem : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mTableName_d{};
    be<bool> mIsSold{};
    BOTW_PAD(0x19, 3);
    be<s32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCSaleCollectedItem, mTableName_d, 0x10);
        BOTW_CHECK_OFFSET(NPCSaleCollectedItem, mIsSold, 0x18);
        BOTW_CHECK_OFFSET(NPCSaleCollectedItem, mState, 0x1c);
    }
};
BOTW_CHECK_SIZE(NPCSaleCollectedItem, 0x20);

} // namespace uking::action
