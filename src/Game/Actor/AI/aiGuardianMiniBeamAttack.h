// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniBeamAttack : public ksys::act::ai::Ai {
  public:
    static GuardianMiniBeamAttack* construct(GuardianMiniBeamAttack* self, const InitArg* arg);

    void loadParams_();

  protected:
    u8 mStatePad[0x140]{};
    sead::SafeString mHeadNodeName_s{};
    gptr<const be<s32>> mAttackInterval_s{};
    gptr<const be<s32>> mEndShaderASFrame_s{};
    sead::SafeString mLoopShaderASName_s{};
    sead::SafeString mEndShaderASName_s{};
    sead::SafeString mPreLaunchEffectName_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mIsFinalBattle_s{};
    gptr<const be<f32>> mInDirAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mHeadNodeName_s, 0x160);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mAttackInterval_s, 0x168);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mEndShaderASFrame_s, 0x16c);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mLoopShaderASName_s, 0x170);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mEndShaderASName_s, 0x178);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mPreLaunchEffectName_s, 0x180);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mIsChangeable_s, 0x188);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mIsFinalBattle_s, 0x18c);
        BOTW_CHECK_OFFSET(GuardianMiniBeamAttack, mInDirAngle_s, 0x190);
    }
};
BOTW_CHECK_SIZE(GuardianMiniBeamAttack, 0x194);

} // namespace uking::ai
