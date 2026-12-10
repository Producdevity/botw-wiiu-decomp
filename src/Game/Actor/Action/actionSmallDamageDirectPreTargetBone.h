// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SmallDamageDirectPreTargetBone : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<s32>> mPreTargetBone_s{};
    sead::SafeString mASName_s{};
    gptr<const be<bool>> mIsSetHitPosSelecter_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SmallDamageDirectPreTargetBone, mPreTargetBone_s, 0x5c);
        BOTW_CHECK_OFFSET(SmallDamageDirectPreTargetBone, mASName_s, 0x60);
        BOTW_CHECK_OFFSET(SmallDamageDirectPreTargetBone, mIsSetHitPosSelecter_s, 0x68);
    }
};
BOTW_CHECK_SIZE(SmallDamageDirectPreTargetBone, 0x6c);

} // namespace uking::action
