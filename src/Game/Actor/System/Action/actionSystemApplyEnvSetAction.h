// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SystemApplyEnvSetAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    sead::SafeString mEnvSetName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SystemApplyEnvSetAction, mEnvSetName_d, 0x10); }
};
BOTW_CHECK_SIZE(SystemApplyEnvSetAction, 0x18);

} // namespace uking::action
