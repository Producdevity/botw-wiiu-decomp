// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAnimDriveMove : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mTargetBone_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkAnimDriveMove, mTargetBone_s, 0x10); }
};
BOTW_CHECK_SIZE(ForkAnimDriveMove, 0x18);

} // namespace uking::action
