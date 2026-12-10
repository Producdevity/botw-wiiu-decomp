// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossShieldBashAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<f32>> mInitSpeed_s{};
    gptr<const be<f32>> mKeepDist_s{};
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossShieldBashAttack, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossShieldBashAttack, mInitSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossShieldBashAttack, mKeepDist_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossShieldBashAttack, mMoveSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossShieldBashAttack, mTargetPos_d, 0x20);
    }
};
BOTW_CHECK_SIZE(SiteBossShieldBashAttack, 0x24);

} // namespace uking::action
