// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerHell : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<be<bool>> mIsNoDamage_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerHell, mIsNoDamage_d, 0x14); }
};
BOTW_CHECK_SIZE(PlayerHell, 0x18);

} // namespace uking::action
