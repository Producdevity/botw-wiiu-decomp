// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SubAnmSmallDamage : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool isFinished() const;
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4c);
    gptr<const be<s32>> mSubASSlot_s{};
    sead::SafeString mSubAS_s{};
    sead::SafeString mLeaveSubAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SubAnmSmallDamage, mSubASSlot_s, 0x5c);
        BOTW_CHECK_OFFSET(SubAnmSmallDamage, mSubAS_s, 0x60);
        BOTW_CHECK_OFFSET(SubAnmSmallDamage, mLeaveSubAS_s, 0x68);
    }
};
BOTW_CHECK_SIZE(SubAnmSmallDamage, 0x70);

} // namespace uking::action
