// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiantArmorAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<bool>> mUseRestart_s{};
    sead::SafeString mStartAS_s{};
    sead::SafeString mLoopAS_s{};
    sead::SafeString mEndAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantArmorAction, mUseRestart_s, 0x18);
        BOTW_CHECK_OFFSET(GiantArmorAction, mStartAS_s, 0x1c);
        BOTW_CHECK_OFFSET(GiantArmorAction, mLoopAS_s, 0x24);
        BOTW_CHECK_OFFSET(GiantArmorAction, mEndAS_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(GiantArmorAction, 0x34);

} // namespace uking::action
