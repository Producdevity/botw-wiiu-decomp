// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class InCarryBox : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsInitFromCarryBox_a{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(InCarryBox, mIsInitFromCarryBox_a, 0x10); }
};
BOTW_CHECK_SIZE(InCarryBox, 0x14);

} // namespace uking::action
