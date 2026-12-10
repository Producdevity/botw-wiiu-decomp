// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RandomMoveAction : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsSuccessWhenGoalReached_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RandomMoveAction, mIsSuccessWhenGoalReached_s, 0x10);
    }
};
BOTW_CHECK_SIZE(RandomMoveAction, 0x14);

} // namespace uking::action
