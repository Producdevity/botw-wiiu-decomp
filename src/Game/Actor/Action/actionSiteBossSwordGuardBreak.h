// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordGuardBreak : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x14];
};
BOTW_CHECK_SIZE(SiteBossSwordGuardBreak, 0x24);

} // namespace uking::action
