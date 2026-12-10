// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IgniteToTargetDir : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x3c];
};
BOTW_CHECK_SIZE(IgniteToTargetDir, 0x4c);

} // namespace uking::action
