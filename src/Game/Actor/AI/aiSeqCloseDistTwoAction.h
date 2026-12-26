// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSeqTwoAction.h"

namespace uking::ai {

class SeqCloseDistTwoAction : public SeqTwoAction {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad2c[0x10]{};
};
BOTW_CHECK_SIZE(SeqCloseDistTwoAction, 0x3c);

} // namespace uking::ai
