// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmToRagdollDie : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mChangeRagdollFrame_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mPosBaseRagdollRbName_s{};
    sead::SafeString mRagdollControllerName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmToRagdollDie, mChangeRagdollFrame_s, 0x10);
        BOTW_CHECK_OFFSET(AnmToRagdollDie, mASName_s, 0x14);
        BOTW_CHECK_OFFSET(AnmToRagdollDie, mPosBaseRagdollRbName_s, 0x1c);
        BOTW_CHECK_OFFSET(AnmToRagdollDie, mRagdollControllerName_s, 0x24);
    }
};
BOTW_CHECK_SIZE(AnmToRagdollDie, 0x2c);

} // namespace uking::action
