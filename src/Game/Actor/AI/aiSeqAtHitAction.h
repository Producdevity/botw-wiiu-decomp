// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSeqTwoAction.h"

namespace uking::ai {

class SeqAtHitAction : public SeqTwoAction {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mPad2c[0x4]{};
};
BOTW_CHECK_SIZE(SeqAtHitAction, 0x30);

} // namespace uking::ai
