// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerEventStartWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u8> mChangeable{};
    BOTW_PAD(0x11, 0x03);
    be<f32> mElapsedTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerEventStartWait, mChangeable, 0x10);
        BOTW_CHECK_OFFSET(PlayerEventStartWait, mElapsedTimer, 0x14);
    }
};
BOTW_CHECK_SIZE(PlayerEventStartWait, 0x18);

} // namespace uking::action
