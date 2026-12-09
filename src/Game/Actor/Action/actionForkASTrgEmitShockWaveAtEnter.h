// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgEmitShockWaveAtEnter : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x58];
};
BOTW_CHECK_SIZE(ForkASTrgEmitShockWaveAtEnter, 0x68);

} // namespace uking::action
