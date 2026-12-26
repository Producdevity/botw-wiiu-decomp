// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "prim/seadSafeString.h"

namespace uking::action {

class PlayerStainCarryWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x04);
    be<u8> mReceivedReleaseMsg{};
    BOTW_PAD(0x15, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerStainCarryWait, mReceivedReleaseMsg, 0x14);
    }
};
BOTW_CHECK_SIZE(PlayerStainCarryWait, 0x18);

} // namespace uking::action
