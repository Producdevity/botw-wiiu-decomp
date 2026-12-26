// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerStainWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad10[0x4]{};
    be<s32> mState{};
    u8 mSub18[0x2c]{};
    u8 mSub44[0x30]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerStainWait, mSub44, 0x44);
        BOTW_CHECK_OFFSET(PlayerStainWait, mState, 0x14);
        BOTW_CHECK_OFFSET(PlayerStainWait, mSub18, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerStainWait, 0x74);

} // namespace uking::action
