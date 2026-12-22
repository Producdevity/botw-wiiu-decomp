// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerLandDamage : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mWaitTimeMin_s{};
    gptr<const be<f32>> mWaitTimeMax_s{};
    gptr<const be<f32>> mDeadHeight_s{};
    gptr<const be<s32>> mDamageMin_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerLandDamage, mWaitTimeMin_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerLandDamage, mWaitTimeMax_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerLandDamage, mDeadHeight_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerLandDamage, mDamageMin_s, 0x20);
    }
};
BOTW_CHECK_SIZE(PlayerLandDamage, 0x24);

} // namespace uking::action
