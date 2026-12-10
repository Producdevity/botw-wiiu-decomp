// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolemClimbedSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool isFinished() const;

    bool isFailed() const;

  protected:
    gptr<const be<s32>> mClimbTime_s{};
    gptr<be<f32>> mGolemClimbedTime_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemClimbedSelect, mClimbTime_s, 0x20);
        BOTW_CHECK_OFFSET(GolemClimbedSelect, mGolemClimbedTime_a, 0x24);
    }
};
BOTW_CHECK_SIZE(GolemClimbedSelect, 0x28);

} // namespace uking::ai
