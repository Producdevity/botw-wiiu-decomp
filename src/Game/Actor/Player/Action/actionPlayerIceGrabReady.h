// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerIceGrabReady : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ProcLink {
        gptr<void> mPtr{};
        be<u8> mFlag{};
        BOTW_PAD(0x05, 0x03);
    };
    BOTW_CHECK_SIZE(ProcLink, 0x08);

    BOTW_PAD(0x10, 0x04);
    ProcLink mProcLink{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerIceGrabReady, mProcLink, 0x14); }
};
BOTW_CHECK_SIZE(PlayerIceGrabReady, 0x1c);

} // namespace uking::action
