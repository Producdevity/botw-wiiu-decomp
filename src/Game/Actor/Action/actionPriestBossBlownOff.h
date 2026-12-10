// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossBlownOff : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isChangeable() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0xc4);
    be<u8> mHasTriggeredEffect{};
    BOTW_PAD(0xd5, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossBlownOff, mHasTriggeredEffect, 0xd4);
    }
};
BOTW_CHECK_SIZE(PriestBossBlownOff, 0xd8);

} // namespace uking::action
