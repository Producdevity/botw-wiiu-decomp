// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTebaApproachPlayer : public ksys::act::ai::Action {
  public:
    static NPCTebaApproachPlayer* construct(NPCTebaApproachPlayer* self, const InitArg* arg);

    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mUpdateTargetFrame_s{};
    gptr<const be<f32>> mPlayerMaxHeight_s{};
    gptr<const be<f32>> mMaxMoveSpeed_s{};
    gptr<const be<f32>> mTurnSpeed_s{};
    gptr<const be<f32>> mTurnRadius_s{};
    gptr<const be<f32>> mReduceMaxSpeedChasePlayer_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTebaApproachPlayer, mUpdateTargetFrame_s, 0x10);
        BOTW_CHECK_OFFSET(NPCTebaApproachPlayer, mPlayerMaxHeight_s, 0x14);
        BOTW_CHECK_OFFSET(NPCTebaApproachPlayer, mMaxMoveSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(NPCTebaApproachPlayer, mTurnSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(NPCTebaApproachPlayer, mTurnRadius_s, 0x20);
        BOTW_CHECK_OFFSET(NPCTebaApproachPlayer, mReduceMaxSpeedChasePlayer_s, 0x24);
    }
};
BOTW_CHECK_SIZE(NPCTebaApproachPlayer, 0x28);

} // namespace uking::action
