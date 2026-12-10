// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PlayASSwitch : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x60]{};
    gptr<const be<bool>> mIsIgnoreSameOnAS_s{};
    gptr<const be<bool>> mIsIgnoreSameOffAS_s{};
    sead::SafeString mOnAS_s{};
    sead::SafeString mOffAS_s{};
    u8 mSwitchState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayASSwitch, mIsIgnoreSameOnAS_s, 0x80);
        BOTW_CHECK_OFFSET(PlayASSwitch, mIsIgnoreSameOffAS_s, 0x84);
        BOTW_CHECK_OFFSET(PlayASSwitch, mOnAS_s, 0x88);
        BOTW_CHECK_OFFSET(PlayASSwitch, mOffAS_s, 0x90);
        BOTW_CHECK_OFFSET(PlayASSwitch, mSwitchState, 0x98);
    }
};
BOTW_CHECK_SIZE(PlayASSwitch, 0x9c);

} // namespace uking::ai
