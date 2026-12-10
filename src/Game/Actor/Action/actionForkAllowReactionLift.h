// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAllowReactionLift : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsAllowReactionLift_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAllowReactionLift, mIsAllowReactionLift_a, 0x10);
    }
};
BOTW_CHECK_SIZE(ForkAllowReactionLift, 0x14);

} // namespace uking::action
