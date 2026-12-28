// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyShieldSearchOrBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mShieldIdx_s{};
    gptr<const be<s32>> mNoShieldEquipWpIdx_s{};
    gptr<const be<f32>> mSearchShieldDist_s{};
    gptr<const be<f32>> mNoShieldSearchDist_s{};
    gptr<const be<f32>> mNoShieldTargetNearDist_s{};
    gptr<const be<f32>> mShieldReachDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mShieldLink[0x0c]{};
    be<u8> mShouldSearchShield{};
    BOTW_PAD(0x49, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mShieldIdx_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mNoShieldEquipWpIdx_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mSearchShieldDist_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mNoShieldSearchDist_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mNoShieldTargetNearDist_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mShieldReachDist_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mTargetPos_d, 0x38);
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mShieldLink, 0x3c);
        BOTW_CHECK_OFFSET(EnemyShieldSearchOrBattle, mShouldSearchShield, 0x48);
    }
};
BOTW_CHECK_SIZE(EnemyShieldSearchOrBattle, 0x4c);

} // namespace uking::ai
