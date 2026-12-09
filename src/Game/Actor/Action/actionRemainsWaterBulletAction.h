// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWaterBulletAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mSignASFrame_s{};
    gptr<const be<f32>> mMaxRotSpd_s{};
    gptr<const be<f32>> mMinRotSpd_s{};
    gptr<const be<f32>> mEndTimer_s{};
    gptr<const be<bool>> mIgnroeWater_s{};
    gptr<const be<bool>> mIgnoreGravity_s{};
    gptr<const be<bool>> mUseParentRevDirRot_s{};
    sead::SafeString mSignASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mSignASFrame_s, 0x10);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mMaxRotSpd_s, 0x14);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mMinRotSpd_s, 0x18);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mEndTimer_s, 0x1c);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mIgnroeWater_s, 0x20);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mIgnoreGravity_s, 0x24);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mUseParentRevDirRot_s, 0x28);
        BOTW_CHECK_OFFSET(RemainsWaterBulletAction, mSignASName_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(RemainsWaterBulletAction, 0x34);

} // namespace uking::action
