// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Explode : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mSizeUpTime_s{};
    gptr<const be<s32>> mExplodeTime_s{};
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<bool>> mUseDefaultEffect_s{};
    gptr<const be<bool>> mIsDelete_s{};
    gptr<const be<bool>> mIsDamageGuarantee_s{};
    gptr<const be<bool>> mIsVanish_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Explode, mSizeUpTime_s, 0x10);
        BOTW_CHECK_OFFSET(Explode, mExplodeTime_s, 0x14);
        BOTW_CHECK_OFFSET(Explode, mAttackIntensity_s, 0x18);
        BOTW_CHECK_OFFSET(Explode, mUseDefaultEffect_s, 0x1c);
        BOTW_CHECK_OFFSET(Explode, mIsDelete_s, 0x20);
        BOTW_CHECK_OFFSET(Explode, mIsDamageGuarantee_s, 0x24);
        BOTW_CHECK_OFFSET(Explode, mIsVanish_s, 0x28);
    }
};
BOTW_CHECK_SIZE(Explode, 0x2c);

} // namespace uking::action
