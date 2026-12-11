// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerBackJumpLand : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u8> mIsChangeable{};
    BOTW_PAD(0x11, 3);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerBackJumpLand, mIsChangeable, 0x10); }
};
BOTW_CHECK_SIZE(PlayerBackJumpLand, 0x14);

} // namespace uking::action
