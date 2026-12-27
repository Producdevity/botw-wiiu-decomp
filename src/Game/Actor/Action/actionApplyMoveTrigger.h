// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ApplyMoveTrigger : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsOnDebugDraw_s{};
    gptr<const be<s32>> mTriggerType_m{};
    gptr<const be<s32>> mForceType_m{};
    gptr<const be<f32>> mApplyForceValue_m{};
    u8 mForceData[0x20]{};
    u8 mFlag40{};
    BOTW_PAD(0x41, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ApplyMoveTrigger, mIsOnDebugDraw_s, 0x10);
        BOTW_CHECK_OFFSET(ApplyMoveTrigger, mTriggerType_m, 0x14);
        BOTW_CHECK_OFFSET(ApplyMoveTrigger, mForceType_m, 0x18);
        BOTW_CHECK_OFFSET(ApplyMoveTrigger, mApplyForceValue_m, 0x1c);
        BOTW_CHECK_OFFSET(ApplyMoveTrigger, mForceData, 0x20);
        BOTW_CHECK_OFFSET(ApplyMoveTrigger, mFlag40, 0x40);
    }
};
BOTW_CHECK_SIZE(ApplyMoveTrigger, 0x44);

} // namespace uking::action
