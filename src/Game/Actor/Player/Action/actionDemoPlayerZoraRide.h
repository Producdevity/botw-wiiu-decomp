// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class DemoPlayerZoraRide : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mInitialized{};
    BOTW_PAD(0x15, 0x03);
    u8 mHandle[0x3c]{};
    u8 mMatrix[0x30]{};
    be<u32> mField84{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoPlayerZoraRide, mInitialized, 0x14);
        BOTW_CHECK_OFFSET(DemoPlayerZoraRide, mHandle, 0x18);
        BOTW_CHECK_OFFSET(DemoPlayerZoraRide, mMatrix, 0x54);
        BOTW_CHECK_OFFSET(DemoPlayerZoraRide, mField84, 0x84);
    }
};

} // namespace uking::action
