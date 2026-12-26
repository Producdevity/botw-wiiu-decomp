// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSeqTwoAction.h"

namespace uking::ai {

class AssassinBossAttackSeq : public SeqTwoAction {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();
};
BOTW_CHECK_SIZE(AssassinBossAttackSeq, 0x2c);

} // namespace uking::ai
