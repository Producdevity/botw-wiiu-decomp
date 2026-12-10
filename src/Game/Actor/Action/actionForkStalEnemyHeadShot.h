// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkStalEnemyHeadShot : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mVisibleCount_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<bool>> mUseAddVec_s{};
    sead::SafeString mHeadBoneKey_s{};
    gptr<const sead::Vector3f> mAddVec_s{};
    gptr<const sead::Vector3f> mRotVec_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkStalEnemyHeadShot, mVisibleCount_s, 0x10);
        BOTW_CHECK_OFFSET(ForkStalEnemyHeadShot, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(ForkStalEnemyHeadShot, mRotSpd_s, 0x18);
        BOTW_CHECK_OFFSET(ForkStalEnemyHeadShot, mUseAddVec_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkStalEnemyHeadShot, mHeadBoneKey_s, 0x20);
        BOTW_CHECK_OFFSET(ForkStalEnemyHeadShot, mAddVec_s, 0x28);
        BOTW_CHECK_OFFSET(ForkStalEnemyHeadShot, mRotVec_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(ForkStalEnemyHeadShot, 0x30);

} // namespace uking::action
