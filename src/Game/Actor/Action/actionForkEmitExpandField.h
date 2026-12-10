// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkEmitExpandField : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<s32>> mAttackType_s{};
    gptr<const be<s32>> mCutGrassType_s{};
    gptr<const be<s32>> mAtTarget_s{};
    gptr<const be<f32>> mScale_s{};
    gptr<const be<f32>> mActorPowerScale_s{};
    gptr<const be<bool>> mIsUseAtCollision_s{};
    sead::SafeString mPartsKey_s{};
    sead::SafeString mXLinkKey_s{};
    sead::SafeString mAtDirType_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mAttackPower_s, 0x10);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mAttackIntensity_s, 0x14);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mAttackType_s, 0x18);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mCutGrassType_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mAtTarget_s, 0x20);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mScale_s, 0x24);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mActorPowerScale_s, 0x28);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mIsUseAtCollision_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mPartsKey_s, 0x30);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mXLinkKey_s, 0x38);
        BOTW_CHECK_OFFSET(ForkEmitExpandField, mAtDirType_s, 0x40);
    }
};
BOTW_CHECK_SIZE(ForkEmitExpandField, 0x48);

} // namespace uking::action
