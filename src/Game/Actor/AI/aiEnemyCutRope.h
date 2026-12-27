// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyCutRope : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mCutDist_s{};
    gptr<const be<f32>> mCutAngle_s{};
    gptr<const be<bool>> mCutFlyAttack_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    gptr<ksys::MesTransceiverId> mCommanderID_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyCutRope, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyCutRope, mCutDist_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyCutRope, mCutAngle_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyCutRope, mCutFlyAttack_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyCutRope, mTargetActor_d, 0x30);
        BOTW_CHECK_OFFSET(EnemyCutRope, mCommanderID_d, 0x34);
    }
};
BOTW_CHECK_SIZE(EnemyCutRope, 0x38);

} // namespace uking::ai
