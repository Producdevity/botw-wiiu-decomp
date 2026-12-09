// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HideShootArrow : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x64]{};
    sead::SafeString mShootStartASName_s{};
    sead::SafeString mShootASName_s{};
    sead::SafeString mShootEndASName_s{};
    gptr<const be<s32>> mLoopTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HideShootArrow, mShootStartASName_s, 0x74);
        BOTW_CHECK_OFFSET(HideShootArrow, mShootASName_s, 0x7c);
        BOTW_CHECK_OFFSET(HideShootArrow, mShootEndASName_s, 0x84);
        BOTW_CHECK_OFFSET(HideShootArrow, mLoopTime_s, 0x8c);
    }
};
BOTW_CHECK_SIZE(HideShootArrow, 0x90);

} // namespace uking::action
