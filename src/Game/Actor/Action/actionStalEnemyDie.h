// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StalEnemyDie : public ksys::act::ai::Action {
  public:
    static StalEnemyDie* construct(StalEnemyDie* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mAngReduceRatio_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<bool>> mForceDropWeapon_s{};
    sead::SafeString mPreDieASName_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mPosBaseRagdollName_s{};
    sead::SafeString mEnableConstraintName_s{};
    BOTW_PAD(0x40, 0x14);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalEnemyDie, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(StalEnemyDie, mAngReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(StalEnemyDie, mPosReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(StalEnemyDie, mForceDropWeapon_s, 0x1c);
        BOTW_CHECK_OFFSET(StalEnemyDie, mPreDieASName_s, 0x20);
        BOTW_CHECK_OFFSET(StalEnemyDie, mASName_s, 0x28);
        BOTW_CHECK_OFFSET(StalEnemyDie, mPosBaseRagdollName_s, 0x30);
        BOTW_CHECK_OFFSET(StalEnemyDie, mEnableConstraintName_s, 0x38);
    }
};
BOTW_CHECK_SIZE(StalEnemyDie, 0x54);

} // namespace uking::action
