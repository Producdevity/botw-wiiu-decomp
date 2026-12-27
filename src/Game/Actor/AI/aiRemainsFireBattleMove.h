// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RemainsFireBattleMove : public ksys::act::ai::Ai {
  public:
    static RemainsFireBattleMove* construct(RemainsFireBattleMove* self, const InitArg* arg);
    void calc_();
    bool reenter_(ksys::act::ai::ActionBase* other);
    void handlePendingChildChange_();
    bool handleAck_(const ksys::MessageAck& ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x30);
    be<u8> mFlag50{};
    u8 mPad51[3]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RemainsFireBattleMove, mFlag50, 0x50); }
};
BOTW_CHECK_SIZE(RemainsFireBattleMove, 0x54);

} // namespace uking::ai
