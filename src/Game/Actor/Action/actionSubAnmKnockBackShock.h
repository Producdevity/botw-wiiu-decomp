// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SubAnmKnockBackShock : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<s32>> mSubASSlot_s{};
    sead::SafeString mSubAS_s{};
    sead::SafeString mLeaveSubAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SubAnmKnockBackShock, mSubASSlot_s, 0x24);
        BOTW_CHECK_OFFSET(SubAnmKnockBackShock, mSubAS_s, 0x28);
        BOTW_CHECK_OFFSET(SubAnmKnockBackShock, mLeaveSubAS_s, 0x30);
    }
};
BOTW_CHECK_SIZE(SubAnmKnockBackShock, 0x38);

} // namespace uking::action
