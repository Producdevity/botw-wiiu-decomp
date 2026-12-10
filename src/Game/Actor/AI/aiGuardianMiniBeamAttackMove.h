// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniBeamAttackMove : public ksys::act::ai::Ai {
  public:
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mMoveTime_s{};
    gptr<const be<s32>> mAttackInterval_s{};
    gptr<const be<f32>> mBeamSpeed_s{};
    sead::SafeString mBaseNode_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mTargetDistOffset_s{};
    u8 mStatePad[0x18]{};
    be<u32> mBeamHandle{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttackMove, mMoveTime_s, 0x20);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttackMove, mAttackInterval_s, 0x24);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttackMove, mBeamSpeed_s, 0x28);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttackMove, mBaseNode_s, 0x2c);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttackMove, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttackMove, mTargetDistOffset_s, 0x38);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttackMove, mBeamHandle, 0x54);
    }
};
BOTW_CHECK_SIZE(GuardianMiniBeamAttackMove, 0x58);

} // namespace uking::ai
