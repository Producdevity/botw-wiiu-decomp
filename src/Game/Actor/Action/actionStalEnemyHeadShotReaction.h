// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StalEnemyHeadShotReaction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<bool>> mUseAddVec_s{};
    gptr<const be<bool>> mIsTgOff_s{};
    gptr<const be<bool>> mIsDropWeapon_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mHeadBoneKey_s{};
    gptr<const sead::Vector3f> mAddVec_s{};
    gptr<const sead::Vector3f> mRotVec_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mRotSpd_s, 0x1c);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mUseAddVec_s, 0x20);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mIsTgOff_s, 0x24);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mIsDropWeapon_s, 0x28);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mIsChangeable_s, 0x2c);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mASName_s, 0x30);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mHeadBoneKey_s, 0x38);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mAddVec_s, 0x40);
        BOTW_CHECK_OFFSET(StalEnemyHeadShotReaction, mRotVec_s, 0x44);
    }
};
BOTW_CHECK_SIZE(StalEnemyHeadShotReaction, 0x48);

} // namespace uking::action
