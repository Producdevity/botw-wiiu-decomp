// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SeqPunchByASEvent : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<bool>> mIsHammer_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqPunchByASEvent, mAttackIntensity_s, 0x18);
        BOTW_CHECK_OFFSET(SeqPunchByASEvent, mIsHammer_s, 0x1c);
        BOTW_CHECK_OFFSET(SeqPunchByASEvent, mASName_s, 0x20);
    }
};
BOTW_CHECK_SIZE(SeqPunchByASEvent, 0x28);

} // namespace uking::action
