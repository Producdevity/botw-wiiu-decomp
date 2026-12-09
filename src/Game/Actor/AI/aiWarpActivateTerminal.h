// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WarpActivateTerminal : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mDoLimitAngle_s{};
    gptr<const be<bool>> mIsAbleToReboot_s{};
    gptr<const be<bool>> mIsCheckLimit_s{};
    gptr<const be<bool>> mIsRejectMsgForRemains_s{};
    gptr<const be<s32>> mRemainsTerminalType_m{};
    gptr<const be<s32>> mRemainsTerminalIndex_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpActivateTerminal, mDoLimitAngle_s, 0x20);
        BOTW_CHECK_OFFSET(WarpActivateTerminal, mIsAbleToReboot_s, 0x24);
        BOTW_CHECK_OFFSET(WarpActivateTerminal, mIsCheckLimit_s, 0x28);
        BOTW_CHECK_OFFSET(WarpActivateTerminal, mIsRejectMsgForRemains_s, 0x2c);
        BOTW_CHECK_OFFSET(WarpActivateTerminal, mRemainsTerminalType_m, 0x30);
        BOTW_CHECK_OFFSET(WarpActivateTerminal, mRemainsTerminalIndex_m, 0x34);
    }
};
BOTW_CHECK_SIZE(WarpActivateTerminal, 0x38);

} // namespace uking::ai
