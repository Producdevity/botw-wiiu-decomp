// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPlayUiOneTimeAnimAction : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mClipIndex_d{};
    sead::SafeString mScreenName_d{};
    sead::SafeString mAnimName_d{};
    be<u32> mScreenId{};
    gptr<void> mScreen{};
    u8 mPad2c[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventPlayUiOneTimeAnimAction, mClipIndex_d, 0x10);
        BOTW_CHECK_OFFSET(EventPlayUiOneTimeAnimAction, mScreenName_d, 0x14);
        BOTW_CHECK_OFFSET(EventPlayUiOneTimeAnimAction, mAnimName_d, 0x1c);
        BOTW_CHECK_OFFSET(EventPlayUiOneTimeAnimAction, mScreenId, 0x24);
        BOTW_CHECK_OFFSET(EventPlayUiOneTimeAnimAction, mScreen, 0x28);
    }
};
BOTW_CHECK_SIZE(EventPlayUiOneTimeAnimAction, 0x30);

} // namespace uking::action
