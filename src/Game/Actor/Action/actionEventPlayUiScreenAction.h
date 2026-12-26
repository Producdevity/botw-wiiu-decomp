// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPlayUiScreenAction : public ksys::act::ai::Action {
  public:
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mClipIndex_d{};
    sead::SafeString mScreenName_d{};
    be<u32> mScreenId{};
    gptr<void> mScreen{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventPlayUiScreenAction, mClipIndex_d, 0x10);
        BOTW_CHECK_OFFSET(EventPlayUiScreenAction, mScreenName_d, 0x14);
        BOTW_CHECK_OFFSET(EventPlayUiScreenAction, mScreenId, 0x1c);
        BOTW_CHECK_OFFSET(EventPlayUiScreenAction, mScreen, 0x20);
    }
};
BOTW_CHECK_SIZE(EventPlayUiScreenAction, 0x24);

} // namespace uking::action
