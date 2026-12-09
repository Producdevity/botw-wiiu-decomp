// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeamMove : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mShieldDamage_s{};
    gptr<const be<f32>> mForceExplodeFrame_s{};
    gptr<be<bool>> mIsReflectThrownBullet_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeamMove, mAtMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(BeamMove, mShieldDamage_s, 0x14);
        BOTW_CHECK_OFFSET(BeamMove, mForceExplodeFrame_s, 0x18);
        BOTW_CHECK_OFFSET(BeamMove, mIsReflectThrownBullet_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(BeamMove, 0x20);

} // namespace uking::action
