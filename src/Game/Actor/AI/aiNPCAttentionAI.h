// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCAttentionAI : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mDurationTime_s{};
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mTurnAngleDiff_s{};
    gptr<const be<bool>> mIsUseSight_s{};
    u8 mPad_1[0x4]{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCAttentionAI, mDurationTime_s, 0x20);
        BOTW_CHECK_OFFSET(NPCAttentionAI, mTurnAngleDiff_s, 0x28);
        BOTW_CHECK_OFFSET(NPCAttentionAI, mIsUseSight_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCAttentionAI, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(NPCAttentionAI, 0x38);

} // namespace uking::ai
