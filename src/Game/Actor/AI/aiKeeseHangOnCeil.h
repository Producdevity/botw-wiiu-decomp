// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class KeeseHangOnCeil : public ksys::act::ai::Ai {
  public:
    static KeeseHangOnCeil* construct(KeeseHangOnCeil* self, const InitArg* arg);

    void calc_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x44);
    u8 mReceiver64[0x1c]{};
    be<u8> mFlag80{};
    BOTW_PAD(0x81, 0x3b);
    be<f32> mTimerBc{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KeeseHangOnCeil, mReceiver64, 0x64);
        BOTW_CHECK_OFFSET(KeeseHangOnCeil, mFlag80, 0x80);
        BOTW_CHECK_OFFSET(KeeseHangOnCeil, mTimerBc, 0xbc);
    }
};
BOTW_CHECK_SIZE(KeeseHangOnCeil, 0xc0);

} // namespace uking::ai
