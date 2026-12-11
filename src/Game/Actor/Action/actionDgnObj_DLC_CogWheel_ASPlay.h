// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DgnObj_DLC_CogWheel_ASPlay : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u8> mIsPlaying{};
    BOTW_PAD(0x11, 0x03);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel_ASPlay, mIsPlaying, 0x10); }
};
BOTW_CHECK_SIZE(DgnObj_DLC_CogWheel_ASPlay, 0x14);

} // namespace uking::action
