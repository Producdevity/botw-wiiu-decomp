// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuideBeamAttackEnemyBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<f32>> mFluctuationRange_s{};
    gptr<const be<f32>> mFluctuationSpan_s{};
    gptr<const be<f32>> mTargetOffsetY_s{};
    sead::SafeString mNodeName_s{};
    gptr<const be<bool>> mIsValidGuide_s{};
    gptr<const be<bool>> mIsIgnoreSmallHit_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    sead::SafeString mAimEffectName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuideBeamAttackEnemyBattle, mFluctuationRange_s, 0x60);
        BOTW_CHECK_OFFSET(GuideBeamAttackEnemyBattle, mFluctuationSpan_s, 0x64);
        BOTW_CHECK_OFFSET(GuideBeamAttackEnemyBattle, mTargetOffsetY_s, 0x68);
        BOTW_CHECK_OFFSET(GuideBeamAttackEnemyBattle, mNodeName_s, 0x6c);
        BOTW_CHECK_OFFSET(GuideBeamAttackEnemyBattle, mIsValidGuide_s, 0x74);
        BOTW_CHECK_OFFSET(GuideBeamAttackEnemyBattle, mIsIgnoreSmallHit_s, 0x78);
        BOTW_CHECK_OFFSET(GuideBeamAttackEnemyBattle, mIsChangeable_s, 0x7c);
        BOTW_CHECK_OFFSET(GuideBeamAttackEnemyBattle, mAimEffectName_s, 0x80);
    }
};
BOTW_CHECK_SIZE(GuideBeamAttackEnemyBattle, 0x88);

} // namespace uking::ai
