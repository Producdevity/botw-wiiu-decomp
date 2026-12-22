// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormBlownOff : public ksys::act::ai::Action {
  public:
    static SandwormBlownOff* construct(SandwormBlownOff* self, const InitArg* arg);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mLimitDamage_s{};
    gptr<const be<f32>> mSandOffsetSpeed_s{};
    gptr<const be<f32>> mTargetSandOffset_s{};
    gptr<const be<f32>> mTimer_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mDamageASName_s{};
    sead::SafeString mSmallDamageASName_s{};
    sead::SafeString mDamageRigidName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormBlownOff, mLimitDamage_s, 0x10);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mSandOffsetSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mTargetSandOffset_s, 0x18);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mTimer_s, 0x1c);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mDamageASName_s, 0x28);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mSmallDamageASName_s, 0x30);
        BOTW_CHECK_OFFSET(SandwormBlownOff, mDamageRigidName_s, 0x38);
    }
};
BOTW_CHECK_SIZE(SandwormBlownOff, 0x40);

} // namespace uking::action
