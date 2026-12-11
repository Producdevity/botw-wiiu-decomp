// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LizalfosBreathAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mMinAttackTimeForTired_s{};
    gptr<const be<s32>> mMinTiredTime_s{};
    gptr<const be<f32>> mTiredTimeRate_s{};
    be<f32> mAttackTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LizalfosBreathAttack, mMinAttackTimeForTired_s, 0x20);
        BOTW_CHECK_OFFSET(LizalfosBreathAttack, mMinTiredTime_s, 0x24);
        BOTW_CHECK_OFFSET(LizalfosBreathAttack, mTiredTimeRate_s, 0x28);
        BOTW_CHECK_OFFSET(LizalfosBreathAttack, mAttackTimer, 0x2c);
    }
};
BOTW_CHECK_SIZE(LizalfosBreathAttack, 0x30);

} // namespace uking::ai
